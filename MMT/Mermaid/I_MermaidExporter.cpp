#include <QRegularExpression>

#include "I_MermaidExporter.h"

static const unsigned int INDENTATION = 4U;

QString I_MermaidExporter::toMermaid(const DiagramModel& p_Model)
{
    m_Text.clear();
    m_depth = 0U;
    m_Styles.clear();
    m_Identifiers.clear();
    m_UsedIdentifiers.clear();

    this->beginBlock(this->getHeader());
    this->write(p_Model);
    for( const QString& i_style: m_Styles )
    {
        this->addLine(i_style);
    }

    return m_Text;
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
void I_MermaidExporter::addStyle(const QString& p_Identifier, const QString& p_Color)
{
    static const QRegularExpression s_Color("^([A-Za-z]+|#[0-9A-Fa-f]{6})$");
    if( s_Color.match(p_Color).hasMatch() )
    {
        // The text is black in MeMoTo, whereas mermaid may have a dark theme
        m_Styles.append("style " + p_Identifier + " fill:" + p_Color + ",color:black");
    }
}

QString I_MermaidExporter::createIdentifier(const QUuid& p_ID, const QString& p_Name, const QString& p_DefaultName)
{
    static const QRegularExpression s_Forbidden("[^A-Za-z0-9_]+");
    // Mermaid may take the beginning of these names for one of its keywords
    static const QRegularExpression s_Keyword("^([0-9]|acctitle|accdescr|call|choice|class|click|css|default|direction|end|"
                                              "fork|hide|href|join|link|namespace|note|root|scale|state|style|title|"
                                              "(as|bt|lr|rl|tb|td|o|x)$)",
                                              QRegularExpression::CaseInsensitiveOption);
    // Names mermaid gives to the items it adds
    static const QRegularExpression s_Reserved("_(start|end)$");

    QString l_Base = p_Name;
    l_Base.replace(s_Forbidden, "_");
    if( l_Base.count('_') == l_Base.size() )
    {
        l_Base = p_DefaultName + "_1";
    }
    else if( s_Keyword.match(l_Base).hasMatch() )
    {
        l_Base = p_DefaultName + "_" + l_Base;
    }
    if( s_Reserved.match(l_Base).hasMatch() )
    {
        l_Base += "_";
    }

    QString l_Ret = l_Base;
    for( unsigned int i_number = 2U; m_UsedIdentifiers.contains(l_Ret); i_number++ )
    {
        l_Ret = l_Base + "_" + QString::number(i_number);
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
