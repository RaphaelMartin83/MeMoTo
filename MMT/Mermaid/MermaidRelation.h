#ifndef MERMAIDRELATION_H
#define MERMAIDRELATION_H

#include <QString>

#include <Model/RelationStyle.h>

// How mermaid writes the relations between classes: a tip, two characters for the line, and another tip
class MermaidRelation
{
public:
    static QString toMermaid(const RelationStyle& p_Style);
    // p_Left and p_Right are the tips, which may be empty
    static RelationStyle fromMermaid(const QString& p_Left, const QString& p_Line, const QString& p_Right);
    // Regular expression for something like "<|--", which captures the three parts
    static QString getExpression();
};

#endif // MERMAIDRELATION_H
