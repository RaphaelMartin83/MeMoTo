#include <QJsonArray>

#include "ConnectorModel.h"

static void endToJson(const QString& p_Name, const ConnectorModel::End& p_End, QJsonObject& p_rJson)
{
    p_rJson.insert(p_Name + "Type", p_End.m_ItemType);
    p_rJson.insert(p_Name + "ID", p_End.m_ItemID.toString());
    p_rJson.insert(p_Name + "Direction", p_End.m_Direction);
    p_rJson.insert(p_Name + "Number", p_End.m_HandleNumber);
}
static ConnectorModel::End endFromJson(const QString& p_Name, const QJsonObject& p_Json)
{
    ConnectorModel::End l_Ret;

    l_Ret.m_ItemType = p_Json[p_Name + "Type"].toString();
    l_Ret.m_ItemID = QUuid::fromString(p_Json[p_Name + "ID"].toString());
    l_Ret.m_Direction = static_cast<eConnectDirection>(p_Json[p_Name + "Direction"].toInt());
    l_Ret.m_HandleNumber = p_Json[p_Name + "Number"].toInt();

    return l_Ret;
}

QJsonObject ConnectorModel::toJson() const
{
    QJsonObject l_Ret = ItemModel::toJson();

    endToJson("ConnectFrom", m_From, l_Ret);
    endToJson("ConnectTo", m_To, l_Ret);

    if( true == m_isPathForced )
    {
        QJsonArray l_Path;
        for( const QPoint& i_point: m_ForcedPath )
        {
            l_Path.append(QJsonArray{i_point.x(), i_point.y()});
        }
        l_Ret.insert("ForcedPath", l_Path);
    }

    return l_Ret;
}
void ConnectorModel::fromJson(const QJsonObject& p_Json)
{
    ItemModel::fromJson(p_Json);

    m_From = endFromJson("ConnectFrom", p_Json);
    m_To = endFromJson("ConnectTo", p_Json);

    m_ForcedPath.clear();
    for( const QJsonValue& i_point: p_Json["ForcedPath"].toArray() )
    {
        const QJsonArray l_Point = i_point.toArray();
        m_ForcedPath.append(QPoint(l_Point[0].toInt(), l_Point[1].toInt()));
    }
    m_isPathForced = !m_ForcedPath.isEmpty();
}

void ConnectorModel::routeTypeToJson(QJsonObject& p_rJson) const
{
    p_rJson.insert("RouteType", m_isCurved?"Curved":"Square");
}
