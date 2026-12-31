#include <QMap>

#include "ItemTypes.h"
#include "RelationStyle.h"

static const QMap<eRelationTip, QString>& getTipNames()
{
    static const QMap<eRelationTip, QString> s_Names{
        {eRelationTip_None, "None"},
        {eRelationTip_Arrow, "Arrow"},
        {eRelationTip_Triangle, "Triangle"},
        {eRelationTip_FilledDiamond, "FilledDiamond"},
        {eRelationTip_EmptyDiamond, "EmptyDiamond"},
        {eRelationTip_Circle, "Circle"}};
    return s_Names;
}

RelationStyle RelationStyle::ofType(const QString& p_Type)
{
    static const QMap<QString, RelationStyle> s_Styles{
        {ItemTypes::GENERALIZATION, {eRelationTip_None, eRelationTip_Triangle, false}},
        {ItemTypes::IMPLEMENTATION, {eRelationTip_None, eRelationTip_Triangle, true}},
        {ItemTypes::AGGREGATION, {eRelationTip_EmptyDiamond, eRelationTip_None, false}},
        {ItemTypes::COMPOSITION, {eRelationTip_FilledDiamond, eRelationTip_None, false}}};

    return s_Styles.value(p_Type);
}

QString RelationStyle::tipToString(eRelationTip p_Tip)
{
    return getTipNames().value(p_Tip);
}
eRelationTip RelationStyle::tipFromString(const QString& p_Text)
{
    return getTipNames().key(p_Text, eRelationTip_None);
}

bool RelationStyle::operator==(const RelationStyle& p_Other) const
{
    return (m_FromTip == p_Other.m_FromTip) && (m_ToTip == p_Other.m_ToTip) && (m_isDashed == p_Other.m_isDashed);
}
