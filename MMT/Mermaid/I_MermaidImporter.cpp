#include <QRegularExpression>

#include <Model/DiagramModel.h>

#include "DiagramLayout.h"
#include "I_MermaidImporter.h"

bool I_MermaidImporter::fromMermaid(const QString& p_Text, DiagramModel& p_rModel, QStringList& p_rRemarks)
{
    QList<Line> l_Lines = I_MermaidImporter::cutLines(p_Text);
    if( l_Lines.isEmpty() || !this->getHeaders().contains(l_Lines.takeFirst().m_Text) )
    {
        return false;
    }

    m_Remarks.clear();
    m_Colors.clear();
    m_CssColors.clear();
    m_CssClasses.clear();
    this->clear();

    for( const Line& i_line: l_Lines )
    {
        m_CurrentLine = i_line;
        if( !this->readLine(i_line.m_Text) && !this->readStyle(i_line.m_Text) )
        {
            this->addRemark("ignored");
        }
    }

    p_rModel = DiagramModel();
    this->build(p_rModel);
    DiagramLayout().arrange(p_rModel);
    p_rRemarks = m_Remarks;

    return true;
}

void I_MermaidImporter::addRemark(const QString& p_Remark)
{
    m_Remarks.append("Line " + QString::number(m_CurrentLine.m_number) + " " + p_Remark + ": " + m_CurrentLine.m_Text);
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

    QMap<QString, QString>& l_rColors = ("style" == l_Style.captured(1)) ? m_Colors : m_CssColors;
    const QString l_Color = I_MermaidImporter::readColor(l_Style.captured(3));
    for( const QString& i_name: l_Style.captured(2).split(',') )
    {
        // A style without background is not worth a remark: it does not change the content
        if( !l_Color.isEmpty() )
        {
            l_rColors.insert(i_name.trimmed(), l_Color);
        }
    }
    return true;
}
void I_MermaidImporter::addCssClass(const QString& p_Identifiers, const QString& p_CssClass)
{
    for( const QString& i_identifier: p_Identifiers.split(',') )
    {
        m_CssClasses.insert(i_identifier.trimmed(), p_CssClass);
    }
}
QString I_MermaidImporter::getColor(const QString& p_Identifier) const
{
    return m_Colors.value(p_Identifier, m_CssColors.value(m_CssClasses.value(p_Identifier)));
}
QString I_MermaidImporter::readColor(const QString& p_Style)
{
    static const QRegularExpression s_Fill("(?:^|,)\\s*fill\\s*:\\s*(#(?:[0-9A-Fa-f]{6}|[0-9A-Fa-f]{3})|[A-Za-z]+)\\s*(?:[,;!]|$)");

    const QString l_Ret = s_Fill.match(p_Style).captured(1);

    return ("none" == l_Ret) ? "" : l_Ret;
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

    QList<Line> l_Ret;
    QString l_EndOfSkipped;
    int l_number = 0;
    for( const QString& i_line: p_Text.split('\n') )
    {
        l_number++;
        QString l_Line = i_line.trimmed();

        if( !l_EndOfSkipped.isEmpty() )
        {
            if( l_Line.endsWith(l_EndOfSkipped) )
            {
                l_EndOfSkipped.clear();
            }
            continue;
        }
        if( ("---" == l_Line) && l_Ret.isEmpty() )
        {
            // Title and options
            l_EndOfSkipped = "---";
            continue;
        }
        if( l_Line.startsWith("%%{") && !l_Line.endsWith("}%%") )
        {
            l_EndOfSkipped = "}%%";
            continue;
        }
        if( l_Line.isEmpty() || l_Line.startsWith("%%") || l_Line.startsWith("```") )
        {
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
