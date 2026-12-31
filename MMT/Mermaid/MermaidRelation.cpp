#include <QMap>

#include "MermaidRelation.h"

static const char* s_Solid = "--";
static const char* s_Dashed = "..";

static const QMap<eRelationTip, QString> s_LeftTips{
    {eRelationTip_Arrow, "<"}, {eRelationTip_Triangle, "<|"}, {eRelationTip_FilledDiamond, "*"},
    {eRelationTip_EmptyDiamond, "o"}, {eRelationTip_Circle, "()"}};
static const QMap<eRelationTip, QString> s_RightTips{
    {eRelationTip_Arrow, ">"}, {eRelationTip_Triangle, "|>"}, {eRelationTip_FilledDiamond, "*"},
    {eRelationTip_EmptyDiamond, "o"}, {eRelationTip_Circle, "()"}};

QString MermaidRelation::toMermaid(const RelationStyle& p_Style)
{
    return s_LeftTips.value(p_Style.m_FromTip) + (p_Style.m_isDashed ? s_Dashed : s_Solid) + s_RightTips.value(p_Style.m_ToTip);
}
RelationStyle MermaidRelation::fromMermaid(const QString& p_Left, const QString& p_Line, const QString& p_Right)
{
    RelationStyle l_Ret;
    l_Ret.m_FromTip = s_LeftTips.key(p_Left, eRelationTip_None);
    l_Ret.m_ToTip = s_RightTips.key(p_Right, eRelationTip_None);
    l_Ret.m_isDashed = (s_Dashed == p_Line);
    return l_Ret;
}
QString MermaidRelation::getExpression()
{
    // An o may be the beginning of the next name
    return "(<\\||<|\\*|o|\\(\\))?(--|\\.\\.)(\\|>|>|\\*|o(?=[\\s\"])|\\(\\))?";
}
