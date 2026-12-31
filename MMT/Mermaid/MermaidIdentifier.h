#ifndef MERMAIDIDENTIFIER_H
#define MERMAIDIDENTIFIER_H

#include <QString>

// The names mermaid gives to the items to refer to them
class MermaidIdentifier
{
public:
    // As close as possible to the real name. p_DefaultName is the type of the item, used when its name can't be.
    static QString fromName(const QString& p_Name, const QString& p_DefaultName);
    // Whether it can be written anywhere without quotes
    static bool isValid(const QString& p_Identifier);
};

#endif // MERMAIDIDENTIFIER_H
