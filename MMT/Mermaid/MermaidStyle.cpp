#include <QRegularExpression>

#include "MermaidStyle.h"

static const char* s_Fill = "fill";

QStringList MermaidStyle::split(const QString& p_Style)
{
    // Not the commas of rgb(1, 2, 3), nor the escaped ones
    static const QRegularExpression s_Comma("(?<!\\\\),(?![^(]*\\))");

    QStringList l_Ret;
    for( const QString& i_property: p_Style.split(s_Comma, Qt::SkipEmptyParts) )
    {
        QString l_Property = i_property.trimmed();
        if( l_Property.endsWith(';') )
        {
            l_Property.chop(1);
        }
        if( !l_Property.isEmpty() )
        {
            l_Ret.append(l_Property);
        }
    }
    return l_Ret;
}
QString MermaidStyle::getName(const QString& p_Property)
{
    return p_Property.section(':', 0, 0).trimmed();
}

QString MermaidStyle::getFill(const QString& p_Style)
{
    QString l_Ret;
    for( const QString& i_property: MermaidStyle::split(p_Style) )
    {
        if( s_Fill == MermaidStyle::getName(i_property) )
        {
            l_Ret = i_property.section(':', 1).trimmed();
        }
    }
    return l_Ret;
}
QString MermaidStyle::withoutFill(const QString& p_Style)
{
    QStringList l_Ret;
    for( const QString& i_property: MermaidStyle::split(p_Style) )
    {
        if( s_Fill != MermaidStyle::getName(i_property) )
        {
            l_Ret.append(i_property);
        }
    }
    return l_Ret.join(',');
}
QString MermaidStyle::merge(const QString& p_Style, const QString& p_Next)
{
    const QStringList l_Next = MermaidStyle::split(p_Next);
    QStringList l_Names;
    for( const QString& i_property: l_Next )
    {
        l_Names.append(MermaidStyle::getName(i_property));
    }

    QStringList l_Ret;
    for( const QString& i_property: MermaidStyle::split(p_Style) )
    {
        if( !l_Names.contains(MermaidStyle::getName(i_property)) )
        {
            l_Ret.append(i_property);
        }
    }
    return (l_Ret + l_Next).join(',');
}

QString MermaidStyle::toColor(const QString& p_Fill)
{
    static const QRegularExpression s_Important("\\s*!\\s*important$");
    static const QRegularExpression s_Color("^(#(?:[0-9A-Fa-f]{6}|[0-9A-Fa-f]{3})|[A-Za-z]+)$");
    static const QStringList s_NotColors{"none", "transparent", "inherit", "initial", "unset", "currentcolor"};

    QString l_Fill = p_Fill;
    const QString l_Ret = s_Color.match(l_Fill.remove(s_Important)).captured(1);
    return s_NotColors.contains(l_Ret.toLower()) ? "" : l_Ret;
}

QString MermaidStyle::getInheritedColor(const QStringList& p_Classes, const QJsonObject& p_Styles, bool p_isDefaultUsed)
{
    QString l_Ret;
    for( const QString& i_class: (p_isDefaultUsed ? QStringList("default") : QStringList()) + p_Classes )
    {
        const QString l_Color = MermaidStyle::toColor(MermaidStyle::getFill(p_Styles[i_class].toString()));
        if( !l_Color.isEmpty() )
        {
            l_Ret = l_Color;
        }
    }
    return l_Ret;
}
