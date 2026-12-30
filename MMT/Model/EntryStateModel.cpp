#include "EntryStateModel.h"

QJsonObject EntryStateModel::toJson() const
{
    QJsonObject l_Ret = CircleStateModel::toJson();

    l_Ret.insert("Name", m_Name);

    return l_Ret;
}
void EntryStateModel::fromJson(const QJsonObject& p_Json)
{
    CircleStateModel::fromJson(p_Json);

    m_Name = p_Json["Name"].toString();
}
