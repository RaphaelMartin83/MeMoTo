#ifndef MERMAIDSTYLE_H
#define MERMAIDSTYLE_H

#include <QJsonObject>
#include <QString>
#include <QStringList>

// The styles are properties separated by commas, for instance "fill:#ff9966,stroke:black"
class MermaidStyle
{
public:
    // As it is written, empty if there is none
    static QString getFill(const QString& p_Style);
    static QString withoutFill(const QString& p_Style);
    // Both of them, the properties of p_Next win
    static QString merge(const QString& p_Style, const QString& p_Next);

    // The color of a background for MeMoTo: a name or a RGB value. Empty if it is not that simple.
    static QString toColor(const QString& p_Fill);
    // The color an item gets from its CSS classes. Empty if there is none.
    // p_isDefaultUsed: whether the items without color take the one of the class named "default"
    static QString getInheritedColor(const QStringList& p_Classes, const QJsonObject& p_Styles, bool p_isDefaultUsed);

private:
    static QStringList split(const QString& p_Style);
    static QString getName(const QString& p_Property);
};

#endif // MERMAIDSTYLE_H
