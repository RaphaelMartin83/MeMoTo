#include "ChoiceModel.h"

QJsonObject ChoiceModel::toJson() const
{
    QJsonObject l_Ret = ItemModel::toJson();

    l_Ret.insert("Name", m_Name);
    l_Ret.insert("Width", m_Width);
    l_Ret.insert("Height", m_Height);

    return l_Ret;
}
void ChoiceModel::fromJson(const QJsonObject& p_Json)
{
    ItemModel::fromJson(p_Json);

    m_Name = p_Json["Name"].toString();
    m_Width = p_Json["Width"].toInt();
    m_Height = p_Json["Height"].toInt();
}
