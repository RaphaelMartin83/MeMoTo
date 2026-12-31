#include <QJsonArray>

#include "StateModel.h"

QJsonObject StateModel::toJson() const
{
    QJsonObject l_Ret = BoxModel::toJson();

    l_Ret.insert("EntryAction", m_EntryAction);
    l_Ret.insert("ExitAction", m_ExitAction);
    l_Ret.insert("Stereotype", m_Stereotype);
    if( !m_Description.isEmpty() )
    {
        l_Ret.insert("Description", QJsonArray::fromStringList(m_Description));
    }

    return l_Ret;
}
void StateModel::fromJson(const QJsonObject& p_Json)
{
    BoxModel::fromJson(p_Json);

    m_EntryAction = p_Json["EntryAction"].toString();
    m_ExitAction = p_Json["ExitAction"].toString();
    m_Stereotype = p_Json["Stereotype"].toString();

    m_Description.clear();
    for( const QJsonValue& i_line: p_Json["Description"].toArray() )
    {
        m_Description.append(i_line.toString());
    }
}
