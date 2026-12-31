#include <GraphicsItems/JoinGraphicsItem.h>

#include <Model/ItemTypes.h>

static const QSize DEFAULT_JOIN_SIZE(160, 40);

const char* JoinGraphicsItem::SERIALIZABLE_NAME = ItemTypes::JOIN;

JoinGraphicsItem::JoinGraphicsItem(const QPoint& p_Pos):
    I_RectangleGraphicsItem(p_Pos, DEFAULT_JOIN_SIZE, Qt::black, new RectangleModel())
{
}

JoinGraphicsItem::JoinGraphicsItem(const QJsonObject& p_JsonObject):
    I_RectangleGraphicsItem(p_JsonObject, Qt::black, new RectangleModel())
{
}

QString JoinGraphicsItem::getConnectableType() const
{
    return ConnectableTypes::JOIN;
}

QString JoinGraphicsItem::getSerializableName() const
{
    return SERIALIZABLE_NAME;
}
