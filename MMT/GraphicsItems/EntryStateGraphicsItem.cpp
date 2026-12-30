#include <GraphicsItems/EntryStateGraphicsItem.h>

const char* EntryStateGraphicsItem::SERIALIZABLE_NAME = "EntryStates";

EntryStateGraphicsItem::EntryStateGraphicsItem(const QPoint& p_Pos):
    I_CircleStateGraphicsItem(p_Pos, Qt::green)
{
}

EntryStateGraphicsItem::EntryStateGraphicsItem(const QJsonObject& p_JsonObject):
    I_CircleStateGraphicsItem(p_JsonObject, Qt::green)
{
}

QString EntryStateGraphicsItem::getConnectableType() const
{
    return "EntryState";
}

QJsonObject EntryStateGraphicsItem::toJson() const
{
    QJsonObject l_MyJson = I_CircleStateGraphicsItem::toJson();

    l_MyJson.insert("Name", m_Name);

    return l_MyJson;
}
void EntryStateGraphicsItem::fromJson(const QJsonObject& p_Json)
{
    m_Name = p_Json.find("Name")->toString();

    I_CircleStateGraphicsItem::fromJson(p_Json);
}
QString EntryStateGraphicsItem::getSerializableName() const
{
    return SERIALIZABLE_NAME;
}
