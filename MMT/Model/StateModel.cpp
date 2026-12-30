#include "StateModel.h"

QJsonObject StateModel::toJson() const
{
    QJsonObject l_Ret = BoxModel::toJson();

    l_Ret.insert("EntryAction", m_EntryAction);
    l_Ret.insert("ExitAction", m_ExitAction);
    l_Ret.insert("Stereotype", m_Stereotype);

    return l_Ret;
}
void StateModel::fromJson(const QJsonObject& p_Json)
{
    BoxModel::fromJson(p_Json);

    m_EntryAction = p_Json["EntryAction"].toString();
    m_ExitAction = p_Json["ExitAction"].toString();
    m_Stereotype = p_Json["Stereotype"].toString();
}
