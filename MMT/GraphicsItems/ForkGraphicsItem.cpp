#include <GraphicsItems/ForkGraphicsItem.h>

#include <Model/ItemTypes.h>

static const QSize DEFAULT_FORK_SIZE(160, 40);

const char* ForkGraphicsItem::SERIALIZABLE_NAME = ItemTypes::FORK;

ForkGraphicsItem::ForkGraphicsItem(const QPoint& p_Pos):
    I_RectangleGraphicsItem(p_Pos, DEFAULT_FORK_SIZE, Qt::black, new RectangleModel())
{
}

ForkGraphicsItem::ForkGraphicsItem(const QJsonObject& p_JsonObject):
    I_RectangleGraphicsItem(p_JsonObject, Qt::black, new RectangleModel())
{
}

QString ForkGraphicsItem::getConnectableType() const
{
    return ConnectableTypes::FORK;
}

QString ForkGraphicsItem::getSerializableName() const
{
    return SERIALIZABLE_NAME;
}
