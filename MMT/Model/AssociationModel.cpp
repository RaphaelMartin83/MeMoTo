#include "AssociationModel.h"

QJsonObject AssociationModel::toJson() const
{
    QJsonObject l_Ret = RelationModel::toJson();

    l_Ret.insert("ConnectFromTip", RelationStyle::tipToString(m_Style.m_FromTip));
    l_Ret.insert("ConnectToTip", RelationStyle::tipToString(m_Style.m_ToTip));
    l_Ret.insert("Dashed", m_Style.m_isDashed);

    return l_Ret;
}
void AssociationModel::fromJson(const QJsonObject& p_Json)
{
    RelationModel::fromJson(p_Json);

    m_Style.m_FromTip = RelationStyle::tipFromString(p_Json["ConnectFromTip"].toString());
    m_Style.m_ToTip = RelationStyle::tipFromString(p_Json["ConnectToTip"].toString());
    m_Style.m_isDashed = p_Json["Dashed"].toBool();
}
