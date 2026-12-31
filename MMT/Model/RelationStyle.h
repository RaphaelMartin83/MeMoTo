#ifndef RELATIONSTYLE_H
#define RELATIONSTYLE_H

#include <QString>

// What is drawn at an end of a relation between classes
typedef enum
{
    eRelationTip_None,
    eRelationTip_Arrow,
    eRelationTip_Triangle,
    eRelationTip_FilledDiamond,
    eRelationTip_EmptyDiamond,
    eRelationTip_Circle,
    eRelationTip_Max
}eRelationTip;

// How a relation between classes is drawn
struct RelationStyle
{
    // The style of the types which only have one. For the other ones, the style of a new association.
    static RelationStyle ofType(const QString& p_Type);

    // As written in the files
    static QString tipToString(eRelationTip p_Tip);
    static eRelationTip tipFromString(const QString& p_Text);

    bool operator==(const RelationStyle& p_Other) const;

    eRelationTip m_FromTip = eRelationTip_None;
    eRelationTip m_ToTip = eRelationTip_Arrow;
    bool m_isDashed = false;
};

#endif // RELATIONSTYLE_H
