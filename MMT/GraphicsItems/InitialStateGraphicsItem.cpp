#include <GraphicsItems/InitialStateGraphicsItem.h>

const char* InitialStateGraphicsItem::SERIALIZABLE_NAME = "InitialStates";

InitialStateGraphicsItem::InitialStateGraphicsItem(const QPoint& p_Pos):
    I_CircleStateGraphicsItem(p_Pos, Qt::blue)
{
}

InitialStateGraphicsItem::InitialStateGraphicsItem(const QJsonObject& p_JsonObject):
    I_CircleStateGraphicsItem(p_JsonObject, Qt::blue)
{
}

QString InitialStateGraphicsItem::getConnectableType() const
{
    return "InitialState";
}

QString InitialStateGraphicsItem::getSerializableName() const
{
    return SERIALIZABLE_NAME;
}
