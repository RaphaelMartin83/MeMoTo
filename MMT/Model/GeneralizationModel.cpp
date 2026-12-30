#include "GeneralizationModel.h"

QJsonObject GeneralizationModel::toJson() const
{
    QJsonObject l_Ret = ConnectorModel::toJson();

    this->routeTypeToJson(l_Ret);

    return l_Ret;
}
void GeneralizationModel::fromJson(const QJsonObject& p_Json)
{
    ConnectorModel::fromJson(p_Json);

    m_isCurved = ("Curved" == p_Json["RouteType"].toString());
}
