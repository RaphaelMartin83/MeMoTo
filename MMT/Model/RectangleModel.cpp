#include "RectangleModel.h"

QJsonObject RectangleModel::toJson() const
{
    QJsonObject l_Ret = ItemModel::toJson();

    l_Ret.insert("Width", m_Width);
    l_Ret.insert("Height", m_Height);

    return l_Ret;
}
void RectangleModel::fromJson(const QJsonObject& p_Json)
{
    ItemModel::fromJson(p_Json);

    m_Width = p_Json["Width"].toInt();
    m_Height = p_Json["Height"].toInt();
}
