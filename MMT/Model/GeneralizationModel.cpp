#include "GeneralizationModel.h"

QJsonObject GeneralizationModel::toJson() const
{
    QJsonObject l_Ret = RelationModel::toJson();

    this->routeTypeToJson(l_Ret);

    return l_Ret;
}
void GeneralizationModel::fromJson(const QJsonObject& p_Json)
{
    RelationModel::fromJson(p_Json);

    m_isCurved = ("Curved" == p_Json["RouteType"].toString());
}
