#include "TransitionModel.h"

QJsonObject TransitionModel::toJson() const
{
    QJsonObject l_Ret = ConnectorModel::toJson();

    l_Ret.insert("Event", m_Event);
    l_Ret.insert("Guard", m_Guard);
    l_Ret.insert("Action", m_Action);
    l_Ret.insert("Stereotype", m_Stereotype);
    this->routeTypeToJson(l_Ret);

    return l_Ret;
}
void TransitionModel::fromJson(const QJsonObject& p_Json)
{
    ConnectorModel::fromJson(p_Json);

    // What is missing is left as it is
    m_Event = p_Json["Event"].toString(m_Event);
    m_Guard = p_Json["Guard"].toString(m_Guard);
    m_Action = p_Json["Action"].toString(m_Action);
    m_Stereotype = p_Json["Stereotype"].toString(m_Stereotype);
    if( p_Json.contains("RouteType") )
    {
        m_isCurved = ("Curved" == p_Json["RouteType"].toString());
    }
}
