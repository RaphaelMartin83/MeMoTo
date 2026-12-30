#include "ContainerModel.h"

QJsonObject ContainerModel::toJson() const
{
    QJsonObject l_Ret = ItemModel::toJson();

    l_Ret.insert("Contained", m_Contained.toJson());

    return l_Ret;
}
void ContainerModel::fromJson(const QJsonObject& p_Json)
{
    ItemModel::fromJson(p_Json);

    m_Contained.fromJson(p_Json["Contained"].toObject());
}
