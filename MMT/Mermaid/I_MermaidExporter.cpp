#include <QJsonArray>
#include <QRegularExpression>

#include <Model/ConnectorModel.h>
#include <Model/ContainerModel.h>
#include <Model/ItemTypes.h>

#include "I_MermaidExporter.h"
#include "MermaidData.h"
#include "MermaidIdentifier.h"
#include "MermaidStyle.h"

static const unsigned int INDENTATION = 4U;

static QStringList toStringList(const QJsonValue& p_Array)
{
    QStringList l_Ret;
    for( const QJsonValue& i_value: p_Array.toArray() )
    {
        l_Ret.append(i_value.toString());
    }
    return l_Ret;
}

QString I_MermaidExporter::toMermaid(const DiagramModel& p_Model)
{
    m_Text.clear();
    m_depth = 0U;
    m_CssStyles = p_Model.m_Mermaid[MermaidDiagramData::CSS_CLASSES].toObject();
    m_Styles.clear();
    m_Actions.clear();
    m_CssClasses.clear();
    m_CssClassUsers.clear();
    m_Identifiers.clear();
    m_UsedIdentifiers.clear();
    m_KeptIdentifiers.clear();
    m_Notes.clear();
    m_NoteTargets.clear();
    this->readKeptIdentifiers(p_Model);
    this->readNoteLinks(p_Model);

    const QString l_FrontMatter = p_Model.m_Mermaid[MermaidDiagramData::FRONT_MATTER].toString();
    if( !l_FrontMatter.isEmpty() )
    {
        m_Text += "---\n" + l_FrontMatter + "\n---\n";
    }
    for( const QString& i_directive: toStringList(p_Model.m_Mermaid[MermaidDiagramData::DIRECTIVES]) )
    {
        this->addLine(i_directive);
    }

    this->beginBlock(this->getHeader());
    for( const QJsonValue& i_option: p_Model.m_Mermaid[MermaidDiagramData::OPTIONS].toObject() )
    {
        this->addLine(i_option.toString());
    }
    for( const QString& i_comment: toStringList(p_Model.m_Mermaid[MermaidDiagramData::COMMENTS]) )
    {
        this->addLine(i_comment);
    }

    this->write(p_Model);

    for( const QString& i_class: m_CssStyles.keys() )
    {
        this->addLine("classDef " + i_class + " " + m_CssStyles[i_class].toString());
    }
    for( const QString& i_class: m_CssClasses )
    {
        this->addLine(this->getCssClassLine(m_CssClassUsers[i_class], i_class));
    }
    for( const QString& i_line: m_Styles + m_Actions )
    {
        this->addLine(i_line);
    }

    return m_Text;
}

void I_MermaidExporter::readKeptIdentifiers(const DiagramModel& p_Model)
{
    for( const QString& i_type: p_Model.getTypes() )
    {
        for( const DiagramModel::Item& i_item: p_Model.getItems(i_type) )
        {
            const QString l_Identifier = i_item->m_Mermaid[MermaidItemData::IDENTIFIER].toString();
            // An item which has been copied has the same identifier
            if( MermaidIdentifier::isValid(l_Identifier) && !m_KeptIdentifiers.values().contains(l_Identifier) )
            {
                m_KeptIdentifiers.insert(i_item->m_ID, l_Identifier);
            }

            const ContainerModel* l_Container = dynamic_cast<const ContainerModel*>(i_item.get());
            if( nullptr != l_Container )
            {
                this->readKeptIdentifiers(l_Container->m_Contained);
            }
            if( ItemTypes::NOTE == i_type )
            {
                m_Notes.insert(i_item->m_ID);
            }
        }
    }
}
void I_MermaidExporter::readNoteLinks(const DiagramModel& p_Model)
{
    for( const DiagramModel::Item& i_item: p_Model.getItems(ItemTypes::NOTE_LINK) )
    {
        const ConnectorModel* l_Link = dynamic_cast<const ConnectorModel*>(i_item.get());
        if( nullptr == l_Link )
        {
            continue;
        }
        // Whatever the direction it has been drawn
        const QUuid l_From = l_Link->m_From.m_ItemID;
        const QUuid l_To = l_Link->m_To.m_ItemID;
        if( m_Notes.contains(l_From) && !m_Notes.contains(l_To) )
        {
            m_NoteTargets[l_From].append(l_To);
        }
        else if( m_Notes.contains(l_To) && !m_Notes.contains(l_From) )
        {
            m_NoteTargets[l_To].append(l_From);
        }
    }
}
QList<QUuid> I_MermaidExporter::getNoteTargets(const QUuid& p_Note) const
{
    return m_NoteTargets.value(p_Note);
}
bool I_MermaidExporter::hasNote(const QUuid& p_Item) const
{
    for( const QList<QUuid>& i_targets: m_NoteTargets )
    {
        if( i_targets.contains(p_Item) )
        {
            return true;
        }
    }
    return false;
}

void I_MermaidExporter::addLine(const QString& p_Line)
{
    m_Text += QString(m_depth * INDENTATION, ' ') + p_Line + '\n';
}
void I_MermaidExporter::beginBlock(const QString& p_Line)
{
    this->addLine(p_Line);
    m_depth++;
}
void I_MermaidExporter::endBlock()
{
    m_depth--;
    this->addLine("}");
}
void I_MermaidExporter::addComments(const ItemModel& p_Item)
{
    for( const QString& i_comment: toStringList(p_Item.m_Mermaid[MermaidItemData::COMMENTS]) )
    {
        this->addLine(i_comment);
    }
}
void I_MermaidExporter::addDirection(const ItemModel& p_Item)
{
    const QString l_Direction = p_Item.m_Mermaid[MermaidItemData::DIRECTION].toString();
    if( !l_Direction.isEmpty() )
    {
        this->addLine(l_Direction);
    }
}

void I_MermaidExporter::addStyle(const QString& p_Identifier, const ItemModel& p_Item, const QString& p_Color)
{
    static const QRegularExpression s_Color("^([A-Za-z]+|#(?:[0-9A-Fa-f]{6}|[0-9A-Fa-f]{3}))$");
    const QStringList l_Classes = toStringList(p_Item.m_Mermaid[MermaidItemData::CSS_CLASSES]);
    const QString l_Inherited = MermaidStyle::getInheritedColor(l_Classes, m_CssStyles, this->isDefaultCssClassUsed());

    // The background as it was written, unless another color has been chosen since
    QString l_Fill = p_Item.m_Mermaid[MermaidItemData::FILL].toString();
    if( MermaidStyle::toColor(l_Fill) != p_Color )
    {
        l_Fill = ((l_Inherited != p_Color) && s_Color.match(p_Color).hasMatch()) ? p_Color : "";
    }

    QStringList l_Properties;
    if( !l_Fill.isEmpty() )
    {
        l_Properties.append("fill:" + l_Fill);
    }
    const QJsonValue l_Kept = p_Item.m_Mermaid[MermaidItemData::STYLE];
    if( !l_Kept.toString().isEmpty() )
    {
        l_Properties.append(l_Kept.toString());
    }
    else if( l_Kept.isUndefined() && !l_Fill.isEmpty() )
    {
        // The text is black in MeMoTo, whereas mermaid may have a dark theme
        l_Properties.append("color:black");
    }
    if( !l_Properties.isEmpty() )
    {
        m_Styles.append("style " + p_Identifier + " " + l_Properties.join(','));
    }

    for( const QString& i_class: l_Classes )
    {
        if( !m_CssClasses.contains(i_class) )
        {
            m_CssClasses.append(i_class);
        }
        m_CssClassUsers[i_class].append(p_Identifier);
    }

    // The identifier comes after the keyword
    for( const QString& i_action: toStringList(p_Item.m_Mermaid[MermaidItemData::ACTIONS]) )
    {
        m_Actions.append(i_action.section(' ', 0, 0) + " " + p_Identifier + " " + i_action.section(' ', 1));
    }
}
QString I_MermaidExporter::getCssClassLine(const QStringList& p_Identifiers, const QString& p_CssClass) const
{
    return "cssClass \"" + p_Identifiers.join(',') + "\" " + p_CssClass;
}

QString I_MermaidExporter::createIdentifier(const QUuid& p_ID, const QString& p_Name, const QString& p_DefaultName)
{
    QString l_Ret = m_KeptIdentifiers.value(p_ID);
    if( l_Ret.isEmpty() )
    {
        const QStringList l_Kept = m_KeptIdentifiers.values();
        const QString l_Base = MermaidIdentifier::fromName(p_Name, p_DefaultName);
        l_Ret = l_Base;
        for( unsigned int i_number = 2U; m_UsedIdentifiers.contains(l_Ret) || l_Kept.contains(l_Ret); i_number++ )
        {
            l_Ret = l_Base + "_" + QString::number(i_number);
        }
    }

    m_UsedIdentifiers.insert(l_Ret);
    m_Identifiers.insert(p_ID, l_Ret);

    return l_Ret;
}
QString I_MermaidExporter::getIdentifier(const QUuid& p_ID) const
{
    return m_Identifiers.value(p_ID);
}

QString I_MermaidExporter::escape(const QString& p_Text)
{
    static const QRegularExpression s_ToEscape(
        "[#;<>\"{}`~\\\\$]"
        // Would be an HTML character
        "|&(?=#?\\w+;)"
        // Comments
        "|%(?=%)|(?<=%)%"
        // Emphasis: only where it can begin, to keep names and pointers readable
        "|(?<![A-Za-z0-9])_|_(?=_)"
        "|\\*(?=[^\\s>),*]|$)|(?<=[\\s)])\\*"
        // Lists
        "|^[-+](?=\\s)|(?<=^\\d)\\.(?=\\s)");

    const QString l_Text = p_Text.simplified();
    QString l_Ret;
    qsizetype l_copied = 0;
    QRegularExpressionMatchIterator l_Matches = s_ToEscape.globalMatch(l_Text);
    while( l_Matches.hasNext() )
    {
        const qsizetype l_position = l_Matches.next().capturedStart();
        l_Ret += l_Text.mid(l_copied, l_position - l_copied);
        l_Ret += "#" + QString::number(l_Text[l_position].unicode()) + ";";
        l_copied = l_position + 1;
    }

    return l_Ret + l_Text.mid(l_copied);
}
QString I_MermaidExporter::quote(const QStringList& p_Lines)
{
    QStringList l_Escaped;
    for( const QString& i_line: p_Lines.join('\n').split('\n') )
    {
        const QString l_Line = I_MermaidExporter::escape(i_line);
        if( !l_Line.isEmpty() )
        {
            l_Escaped.append(l_Line);
        }
    }

    return '"' + l_Escaped.join("<br/>") + '"';
}
