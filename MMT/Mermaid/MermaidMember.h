#ifndef MERMAIDMEMBER_H
#define MERMAIDMEMBER_H

#include <QString>

// The attributes and the methods of the classes, and the templates.
//
// Mermaid writes "abstract" and "static" with a character at the end, and List<int> as List~int~
class MermaidMember
{
public:
    static QString toMermaid(const QString& p_Member, bool p_isMethod);
    static QString fromMermaid(const QString& p_Text, bool& p_rIsMethod);

    // List for List<int>, which is how mermaid refers to this class. Other names are not changed.
    static QString withoutTemplate(const QString& p_ClassName);
    static QString templateFromMermaid(const QString& p_Text);
    // Only changes the templates which will be read the same way
    static QString templateToMermaid(const QString& p_Text, QChar p_Delimiter = '~');
};

#endif // MERMAIDMEMBER_H
