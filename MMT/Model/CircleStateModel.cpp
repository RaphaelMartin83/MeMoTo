#include "CircleStateModel.h"

QJsonObject CircleStateModel::toJson() const
{
    QJsonObject l_Ret = ItemModel::toJson();

    l_Ret.insert("Diameter", m_Diameter);

    return l_Ret;
}
void CircleStateModel::fromJson(const QJsonObject& p_Json)
{
    ItemModel::fromJson(p_Json);

    m_Diameter = p_Json["Diameter"].toInt();
}
