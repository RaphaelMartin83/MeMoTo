#include "BoxModel.h"

QJsonObject BoxModel::toJson() const
{
    QJsonObject l_Ret = ContainerModel::toJson();

    l_Ret.insert("Name", m_Name);
    l_Ret.insert("Width", m_Width);
    l_Ret.insert("Height", m_Height);
    l_Ret.insert("Color", m_Color);

    return l_Ret;
}
void BoxModel::fromJson(const QJsonObject& p_Json)
{
    ContainerModel::fromJson(p_Json);

    m_Name = p_Json["Name"].toString();
    m_Width = p_Json["Width"].toInt();
    m_Height = p_Json["Height"].toInt();
    m_Color = p_Json["Color"].toString();
}
