#include <GraphicsItems/InitialStateGraphicsItem.h>

#include <Model/ItemTypes.h>

const char* InitialStateGraphicsItem::SERIALIZABLE_NAME = ItemTypes::INITIAL_STATE;

InitialStateGraphicsItem::InitialStateGraphicsItem(const QPoint& p_Pos):
    I_CircleStateGraphicsItem(p_Pos, Qt::blue, new CircleStateModel())
{
}

InitialStateGraphicsItem::InitialStateGraphicsItem(const QJsonObject& p_JsonObject):
    I_CircleStateGraphicsItem(p_JsonObject, Qt::blue, new CircleStateModel())
{
}

QString InitialStateGraphicsItem::getConnectableType() const
{
    return ConnectableTypes::INITIAL_STATE;
}

QString InitialStateGraphicsItem::getSerializableName() const
{
    return SERIALIZABLE_NAME;
}
