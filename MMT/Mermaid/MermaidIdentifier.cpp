#include <QRegularExpression>

#include "MermaidIdentifier.h"

QString MermaidIdentifier::fromName(const QString& p_Name, const QString& p_DefaultName)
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

    return l_Base;
}
bool MermaidIdentifier::isValid(const QString& p_Identifier)
{
    // Mermaid only takes dashes and dots at some places
    static const QRegularExpression s_Valid("^\\w+$", QRegularExpression::UseUnicodePropertiesOption);

    return s_Valid.match(p_Identifier).hasMatch();
}
