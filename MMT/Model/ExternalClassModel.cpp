#include "ExternalClassModel.h"

QJsonObject ExternalClassModel::toJson() const
{
    QJsonObject l_Ret = ClassModel::toJson();

    // They belong to the other file, and are read again from it
    l_Ret.remove("Methods");
    l_Ret.remove("Attributes");

    l_Ret.insert("Root", m_Root);
    l_Ret.insert("Path", m_Path);

    return l_Ret;
}
void ExternalClassModel::fromJson(const QJsonObject& p_Json)
{
    ClassModel::fromJson(p_Json);

    m_Root = p_Json["Root"].toString();
    m_Path = p_Json["Path"].toString();
}
