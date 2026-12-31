#include <QRegularExpression>

#include "I_MermaidExporter.h"
#include "I_MermaidImporter.h"
#include "MermaidMember.h"

static const char* s_Abstract = "abstract ";
static const char* s_Static = "static ";

// Not used by any text: stands for the delimiter of the templates while the other characters are escaped
static const QChar s_Delimiter(0xE000);

static QString escape(const QString& p_Text)
{
    return I_MermaidExporter::escape(MermaidMember::templateToMermaid(p_Text, s_Delimiter)).replace(s_Delimiter, '~');
}

QString MermaidMember::toMermaid(const QString& p_Member, bool p_isMethod)
{
    QString l_Member = p_Member.simplified();
    if( l_Member.isEmpty() )
    {
        return "";
    }

    // Mermaid understands the visibilities
    QString l_Visibility;
    if( QString("+-#~").contains(l_Member[0]) )
    {
        l_Visibility = l_Member[0];
        l_Member = l_Member.mid(1).trimmed();
    }

    // There can only be one of them
    QString l_Classifier;
    if( l_Member.startsWith(s_Static) )
    {
        l_Classifier = '$';
        l_Member.remove(0, QString(s_Static).size());
    }
    else if( l_Member.startsWith(s_Abstract) )
    {
        l_Classifier = '*';
        l_Member.remove(0, QString(s_Abstract).size());
    }

    // What has parenthesis is a method for mermaid
    if( !p_isMethod )
    {
        QString l_Attribute = escape(l_Member);
        return l_Visibility + l_Attribute.replace('(', "#40;").replace(')', "#41;") + l_Classifier;
    }
    const qsizetype l_end = l_Member.lastIndexOf(')');
    if( (-1 == l_end) || !l_Member.left(l_end).contains('(') )
    {
        return l_Visibility + escape(l_Member) + "()" + l_Classifier;
    }

    // Mermaid adds the colon before the returned type by itself
    QString l_Returned = l_Member.mid(l_end + 1).trimmed();
    if( l_Returned.startsWith(':') )
    {
        l_Returned = l_Returned.mid(1).trimmed();
    }
    l_Member.truncate(l_end + 1);

    return (l_Visibility + escape(l_Member) + " " + escape(l_Returned)).trimmed() + l_Classifier;
}

QString MermaidMember::fromMermaid(const QString& p_Text, bool& p_rIsMethod)
{
    static const QRegularExpression s_Method("^([^()]*\\(.*\\))([*$]?)\\s*(.*?)([*$]?)$");
    static const QRegularExpression s_NotReturned("^(const|=|override|final|noexcept|volatile|&|:)");

    // It would be taken for a template
    QString l_Member = p_Text.trimmed();
    QString l_Visibility;
    if( !l_Member.isEmpty() && QString("+-#~").contains(l_Member[0]) && !l_Member.contains(QRegularExpression("^#\\w+;")) )
    {
        l_Visibility = l_Member[0];
        l_Member = l_Member.mid(1).trimmed();
    }

    QString l_Classifier;
    const QRegularExpressionMatch l_Method = s_Method.match(l_Member);
    p_rIsMethod = l_Method.hasMatch();
    if( p_rIsMethod )
    {
        l_Classifier = l_Method.captured(2) + l_Method.captured(4);
        l_Member = l_Method.captured(1);
        const QString l_Returned = l_Method.captured(3);
        if( !l_Returned.isEmpty() )
        {
            l_Member += (s_NotReturned.match(l_Returned).hasMatch() ? " " : " : ") + l_Returned;
        }
    }
    else if( l_Member.endsWith('$') || l_Member.endsWith('*') )
    {
        l_Classifier = l_Member.last(1);
        l_Member.chop(1);
    }

    l_Member = I_MermaidImporter::unescape(MermaidMember::templateFromMermaid(l_Member)).simplified();
    if( l_Classifier.contains('*') )
    {
        l_Member.prepend(s_Abstract);
    }
    if( l_Classifier.contains('$') )
    {
        l_Member.prepend(s_Static);
    }

    return l_Visibility + l_Member;
}

QString MermaidMember::templateFromMermaid(const QString& p_Text)
{
    QString l_Ret;
    unsigned int l_depth = 0U;
    for( qsizetype i_char = 0; i_char < p_Text.size(); i_char++ )
    {
        const bool l_isFollowed = (i_char + 1 < p_Text.size()) &&
                                  (p_Text[i_char + 1].isLetterOrNumber() || ('_' == p_Text[i_char + 1]));
        if( '~' != p_Text[i_char] )
        {
            l_Ret += p_Text[i_char];
        }
        else if( l_isFollowed && p_Text.mid(i_char + 1).contains('~') )
        {
            l_Ret += '<';
            l_depth++;
        }
        else if( 0U != l_depth )
        {
            l_Ret += '>';
            l_depth--;
        }
        else
        {
            l_Ret += '~';
        }
    }
    return l_Ret;
}
QString MermaidMember::templateToMermaid(const QString& p_Text, QChar p_Delimiter)
{
    // What is between < and > may have templates too
    static const QRegularExpression s_Template("(?<=\\w)(<\\w(?:[\\w\\s:,.*&]++|(?1))*+>)", QRegularExpression::UseUnicodePropertiesOption);

    QString l_Ret;
    qsizetype l_copied = 0;
    QRegularExpressionMatchIterator l_Matches = s_Template.globalMatch(p_Text);
    while( l_Matches.hasNext() )
    {
        const QRegularExpressionMatch l_Match = l_Matches.next();
        QString l_Template = l_Match.captured();
        l_Ret += p_Text.mid(l_copied, l_Match.capturedStart() - l_copied);
        l_Ret += l_Template.replace('<', '~').replace('>', '~');
        l_copied = l_Match.capturedEnd();
    }
    l_Ret += p_Text.mid(l_copied);

    if( p_Text.contains('~') || (p_Text != MermaidMember::templateFromMermaid(l_Ret)) )
    {
        return p_Text;
    }
    return l_Ret.replace('~', p_Delimiter);
}
QString MermaidMember::withoutTemplate(const QString& p_ClassName)
{
    static const QRegularExpression s_Class("^\\w+~.*~$", QRegularExpression::UseUnicodePropertiesOption);

    const QString l_Mermaid = MermaidMember::templateToMermaid(p_ClassName);
    return s_Class.match(l_Mermaid).hasMatch() ? l_Mermaid.section('~', 0, 0) : p_ClassName;
}
