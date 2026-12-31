#include <QJsonArray>
#include <QRegularExpression>

#include <Model/BoxModel.h>
#include <Model/ConnectorModel.h>
#include <Model/DiagramModel.h>
#include <Model/ItemTypes.h>
#include <Model/NoteModel.h>

#include "DiagramLayout.h"
#include "I_MermaidImporter.h"
#include "MermaidData.h"
#include "MermaidIdentifier.h"
#include "MermaidStyle.h"

static void append(QJsonObject& p_rObject, const QString& p_Key, const QString& p_Value)
{
    QJsonArray l_Array = p_rObject[p_Key].toArray();
    l_Array.append(p_Value);
    p_rObject.insert(p_Key, l_Array);
}

bool I_MermaidImporter::fromMermaid(const QString& p_Text, DiagramModel& p_rModel, QStringList& p_rRemarks)
{
    m_Remarks.clear();
    m_Mermaid = QJsonObject();
    m_PendingComments.clear();
    m_Styles.clear();
    m_CssClasses.clear();
    m_Actions.clear();
    m_Comments.clear();
    m_Directions.clear();
    m_Built.clear();
    this->clear();

    bool l_isHeaderRead = false;
    for( const Line& i_line: this->cutLines(p_Text) )
    {
        m_CurrentLine = i_line;
        if( i_line.m_isComment )
        {
            m_PendingComments.append(i_line.m_Text);
            continue;
        }
        if( !l_isHeaderRead )
        {
            if( !this->getHeaders().contains(i_line.m_Text) )
            {
                return false;
            }
            l_isHeaderRead = true;
        }
        else if( !this->readLine(i_line.m_Text) && !this->readOption(i_line.m_Text) &&
                 !this->readStyle(i_line.m_Text) && !this->readAction(i_line.m_Text) )
        {
            this->addRemark("ignored");
        }
        // They were not about an item
        this->keepComments();
    }
    if( !l_isHeaderRead )
    {
        return false;
    }
    this->keepComments();

    p_rModel = DiagramModel();
    p_rModel.m_Mermaid = m_Mermaid;
    this->build(p_rModel);
    for( const QStringList& i_identifiers: {m_Styles.keys(), m_CssClasses.keys(), m_Actions.keys()} )
    {
        for( const QString& i_identifier: i_identifiers )
        {
            if( !m_Built.contains(i_identifier) )
            {
                m_Remarks.append("There is nothing named " + i_identifier + ": its style and its links are ignored");
                m_Built.insert(i_identifier);
            }
        }
    }
    DiagramLayout().arrange(p_rModel);
    p_rRemarks = m_Remarks;

    return true;
}

void I_MermaidImporter::addRemark(const QString& p_Remark)
{
    m_Remarks.append("Line " + QString::number(m_CurrentLine.m_number) + " " + p_Remark + ": " + m_CurrentLine.m_Text);
}

void I_MermaidImporter::takeComments(const QString& p_Key)
{
    if( !m_PendingComments.isEmpty() )
    {
        m_Comments[p_Key] += m_PendingComments;
        m_PendingComments.clear();
    }
}
void I_MermaidImporter::keepComments()
{
    for( const QString& i_comment: m_PendingComments )
    {
        append(m_Mermaid, MermaidDiagramData::COMMENTS, i_comment);
    }
    m_PendingComments.clear();
}

bool I_MermaidImporter::readOption(const QString& p_Line)
{
    static const QRegularExpression s_Option("^(?:(direction)\\s+(?:TB|TD|BT|RL|LR)|(hide)\\s+empty\\s+description|(scale)\\s+\\d+.*|"
                                             "(accTitle|accDescr)\\s*:.*)$");

    const QRegularExpressionMatch l_Match = s_Option.match(p_Line);
    if( !l_Match.hasMatch() )
    {
        return false;
    }

    const QString l_Keyword = l_Match.captured(l_Match.lastCapturedIndex());
    const QString l_Block = this->getOpenedBlock();
    if( ("direction" == l_Keyword) && !l_Block.isEmpty() )
    {
        m_Directions.insert(l_Block, p_Line);
        return true;
    }

    QJsonObject l_Options = m_Mermaid.value(MermaidDiagramData::OPTIONS).toObject();
    l_Options.insert(l_Keyword, p_Line);
    m_Mermaid.insert(MermaidDiagramData::OPTIONS, l_Options);
    return true;
}
bool I_MermaidImporter::readAction(const QString& p_Line)
{
    static const QRegularExpression s_Action("^(click|link|callback)\\s+(`[^`]+`|[^\\s\"]+)\\s+(.+)$");

    const QRegularExpressionMatch l_Match = s_Action.match(p_Line);
    if( l_Match.hasMatch() )
    {
        m_Actions[l_Match.captured(2).remove('`').section('~', 0, 0)].append(l_Match.captured(1) + " " + l_Match.captured(3));
    }
    return l_Match.hasMatch();
}
bool I_MermaidImporter::readStyle(const QString& p_Line)
{
    static const QRegularExpression s_Style("^(style|classDef)\\s+(\\S+(?:\\s*,\\s*[^\\s:,]+(?=[\\s,]))*)\\s+(.+)$");
    static const QRegularExpression s_CssClass("^cssClass\\s+\"([^\"]*)\"\\s+(\\S+)$");

    const QRegularExpressionMatch l_CssClass = s_CssClass.match(p_Line);
    if( l_CssClass.hasMatch() )
    {
        this->addCssClass(l_CssClass.captured(1), l_CssClass.captured(2));
        return true;
    }

    const QRegularExpressionMatch l_Style = s_Style.match(p_Line);
    if( !l_Style.hasMatch() )
    {
        return false;
    }

    QJsonObject l_CssClasses = m_Mermaid.value(MermaidDiagramData::CSS_CLASSES).toObject();
    for( const QString& i_name: l_Style.captured(2).split(',', Qt::SkipEmptyParts) )
    {
        const QString l_Name = i_name.trimmed();
        if( "style" == l_Style.captured(1) )
        {
            m_Styles.insert(l_Name, MermaidStyle::merge(m_Styles.value(l_Name), l_Style.captured(3)));
        }
        else
        {
            l_CssClasses.insert(l_Name, MermaidStyle::merge(l_CssClasses[l_Name].toString(), l_Style.captured(3)));
        }
    }
    if( !l_CssClasses.isEmpty() )
    {
        m_Mermaid.insert(MermaidDiagramData::CSS_CLASSES, l_CssClasses);
    }
    return true;
}
void I_MermaidImporter::addCssClass(const QString& p_Identifiers, const QString& p_CssClass)
{
    for( const QString& i_identifier: p_Identifiers.split(',', Qt::SkipEmptyParts) )
    {
        QStringList& l_rClasses = m_CssClasses[i_identifier.trimmed()];
        if( !l_rClasses.contains(p_CssClass) )
        {
            l_rClasses.append(p_CssClass);
        }
    }
}

void I_MermaidImporter::fillComments(const QString& p_Key, ItemModel& p_rItem)
{
    if( m_Comments.contains(p_Key) )
    {
        p_rItem.m_Mermaid.insert(MermaidItemData::COMMENTS, QJsonArray::fromStringList(m_Comments[p_Key]));
    }
}
void I_MermaidImporter::fillItem(const QString& p_Identifier, const QString& p_Expected, ItemModel& p_rItem)
{
    m_Built.insert(p_Identifier);
    this->fillComments(p_Identifier, p_rItem);

    // The other ones are only made of what is between quotes
    if( (p_Identifier != p_Expected) && MermaidIdentifier::isValid(p_Identifier) )
    {
        p_rItem.m_Mermaid.insert(MermaidItemData::IDENTIFIER, p_Identifier);
    }
    if( m_Styles.contains(p_Identifier) )
    {
        const QString l_Fill = MermaidStyle::getFill(m_Styles[p_Identifier]);
        // Even if it is empty: nothing has to be added when it is written back
        p_rItem.m_Mermaid.insert(MermaidItemData::STYLE, MermaidStyle::withoutFill(m_Styles[p_Identifier]));
        if( l_Fill != MermaidStyle::toColor(l_Fill) )
        {
            p_rItem.m_Mermaid.insert(MermaidItemData::FILL, l_Fill);
        }
    }
    if( m_CssClasses.contains(p_Identifier) )
    {
        p_rItem.m_Mermaid.insert(MermaidItemData::CSS_CLASSES, QJsonArray::fromStringList(m_CssClasses[p_Identifier]));
    }
    if( m_Actions.contains(p_Identifier) )
    {
        p_rItem.m_Mermaid.insert(MermaidItemData::ACTIONS, QJsonArray::fromStringList(m_Actions[p_Identifier]));
    }
    if( m_Directions.contains(p_Identifier) )
    {
        p_rItem.m_Mermaid.insert(MermaidItemData::DIRECTION, m_Directions[p_Identifier]);
    }
}
void I_MermaidImporter::fillItem(const QString& p_Identifier, const QString& p_Expected, BoxModel& p_rItem)
{
    this->fillItem(p_Identifier, p_Expected, static_cast<ItemModel&>(p_rItem));

    p_rItem.m_Color = MermaidStyle::toColor(MermaidStyle::getFill(m_Styles.value(p_Identifier)));
    if( p_rItem.m_Color.isEmpty() && !p_rItem.m_Mermaid.contains(MermaidItemData::FILL) )
    {
        p_rItem.m_Color = MermaidStyle::getInheritedColor(m_CssClasses.value(p_Identifier),
                                                          m_Mermaid.value(MermaidDiagramData::CSS_CLASSES).toObject(),
                                                          this->isDefaultCssClassUsed());
    }
}

void I_MermaidImporter::addNote(const QString& p_Text, const ItemModel* p_Target, const QString& p_TargetType,
                                DiagramModel& p_rContainer, DiagramModel& p_rDiagram, ItemModel*& p_rNote)
{
    const std::shared_ptr<NoteModel> l_Note = std::make_shared<NoteModel>();
    l_Note->m_Text = I_MermaidImporter::unescape(p_Text);
    p_rContainer.add(ItemTypes::NOTE, l_Note);
    p_rNote = l_Note.get();

    if( nullptr != p_Target )
    {
        const std::shared_ptr<ConnectorModel> l_Link = std::make_shared<ConnectorModel>();
        l_Link->m_From.m_ItemType = ConnectableTypes::NOTE;
        l_Link->m_From.m_ItemID = l_Note->m_ID;
        l_Link->m_To.m_ItemType = p_TargetType;
        l_Link->m_To.m_ItemID = p_Target->m_ID;
        p_rDiagram.add(ItemTypes::NOTE_LINK, l_Link);
    }
}

QString I_MermaidImporter::unescape(const QString& p_Text)
{
    static const QRegularExpression s_LineBreak("\\s*(<br\\s*/?>|\\\\n)\\s*", QRegularExpression::CaseInsensitiveOption);
    static const QRegularExpression s_Entity("[#&]#?(\\w+);");
    static const QMap<QString, QChar> s_Names{{"amp", '&'}, {"apos", '\''}, {"colon", ':'}, {"gt", '>'}, {"lt", '<'},
                                              {"nbsp", ' '}, {"num", '#'}, {"quot", '"'}, {"semi", ';'}};

    QString l_Text = p_Text;
    l_Text.replace(s_LineBreak, "\n");

    // Only once, as what is decoded may look like another entity
    QString l_Ret;
    qsizetype l_copied = 0;
    QRegularExpressionMatchIterator l_Matches = s_Entity.globalMatch(l_Text);
    while( l_Matches.hasNext() )
    {
        const QRegularExpressionMatch l_Match = l_Matches.next();
        bool l_isNumber = false;
        const ushort l_code = l_Match.captured(1).toUShort(&l_isNumber);
        const QChar l_Character = l_isNumber ? QChar(l_code) : s_Names.value(l_Match.captured(1));

        l_Ret += l_Text.mid(l_copied, l_Match.capturedStart() - l_copied);
        l_Ret += l_Character.isNull() ? l_Match.captured() : QString(l_Character);
        l_copied = l_Match.capturedEnd();
    }

    return (l_Ret + l_Text.mid(l_copied)).trimmed();
}

QList<I_MermaidImporter::Line> I_MermaidImporter::cutLines(const QString& p_Text)
{
    // Semicolons end a line, but also the escaped characters
    static const QRegularExpression s_End("(?<![\\w])\\s*;$|^([^#&]*);$");
    static const QRegularExpression s_BlockBegin("^((?:state|class|namespace)\\s(?:[^\"{]|\"[^\"]*\")*\\{)(.+)$");
    static const QRegularExpression s_LongDescription("^accDescr\\s*\\{\\s*(.*)$");

    QList<Line> l_Ret;
    // What takes several lines, and what ends it
    QStringList l_Several;
    QString l_EndOfSeveral;
    const auto endSeveral = [&]()
    {
        if( "---" == l_EndOfSeveral )
        {
            m_Mermaid.insert(MermaidDiagramData::FRONT_MATTER, l_Several.join('\n'));
        }
        else if( "}%%" == l_EndOfSeveral )
        {
            append(m_Mermaid, MermaidDiagramData::DIRECTIVES, l_Several.join('\n'));
        }
        else
        {
            // It means the same on one line
            l_Ret.append({l_Ret.isEmpty() ? 1 : l_Ret.last().m_number, "accDescr: " + l_Several.join(' ').simplified()});
        }
        l_EndOfSeveral.clear();
        l_Several.clear();
    };

    int l_number = 0;
    for( const QString& i_line: p_Text.split('\n') )
    {
        l_number++;
        QString l_Line = i_line.trimmed();

        if( !l_EndOfSeveral.isEmpty() )
        {
            if( !l_Line.endsWith(l_EndOfSeveral) )
            {
                // The front matter needs its indentation
                l_Several.append(QString(i_line).remove('\r'));
            }
            else
            {
                if( "}%%" == l_EndOfSeveral )
                {
                    l_Several.append(l_Line);
                }
                else if( "}" == l_EndOfSeveral )
                {
                    l_Several.append(l_Line.chopped(1));
                }
                endSeveral();
            }
            continue;
        }
        if( ("---" == l_Line) && l_Ret.isEmpty() )
        {
            l_EndOfSeveral = "---";
            continue;
        }
        if( l_Line.startsWith("%%{") )
        {
            l_Several.append(l_Line);
            l_EndOfSeveral = "}%%";
            if( l_Line.endsWith("}%%") )
            {
                endSeveral();
            }
            continue;
        }
        const QRegularExpressionMatch l_Description = s_LongDescription.match(l_Line);
        if( l_Description.hasMatch() )
        {
            QString l_First = l_Description.captured(1);
            l_EndOfSeveral = "}";
            const bool l_isEnded = l_First.endsWith('}');
            l_Several.append(l_isEnded ? l_First.chopped(1) : l_First);
            if( l_isEnded )
            {
                endSeveral();
            }
            continue;
        }
        if( l_Line.isEmpty() || l_Line.startsWith("```") )
        {
            continue;
        }
        if( l_Line.startsWith("%%") )
        {
            l_Ret.append({l_number, l_Line, true});
            continue;
        }

        l_Line = l_Line.replace(s_End, "\\1").trimmed();

        const QRegularExpressionMatch l_Block = s_BlockBegin.match(l_Line);
        if( l_Block.hasMatch() )
        {
            l_Ret.append({l_number, l_Block.captured(1)});
            QString l_Content = l_Block.captured(2).trimmed();
            const bool l_isEnded = l_Content.endsWith('}');
            if( l_isEnded )
            {
                l_Content = l_Content.chopped(1).trimmed();
            }
            if( !l_Content.isEmpty() )
            {
                l_Ret.append({l_number, l_Content});
            }
            if( l_isEnded )
            {
                l_Ret.append({l_number, "}"});
            }
        }
        else
        {
            l_Ret.append({l_number, l_Line});
        }
    }

    return l_Ret;
}
