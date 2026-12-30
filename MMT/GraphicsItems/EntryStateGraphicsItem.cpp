#include <GraphicsItems/EntryStateGraphicsItem.h>

#include <Model/EntryStateModel.h>
#include <Model/ItemTypes.h>

const char* EntryStateGraphicsItem::SERIALIZABLE_NAME = ItemTypes::ENTRY_STATE;

EntryStateGraphicsItem::EntryStateGraphicsItem(const QPoint& p_Pos):
    I_CircleStateGraphicsItem(p_Pos, Qt::green, new EntryStateModel())
{
}

EntryStateGraphicsItem::EntryStateGraphicsItem(const QJsonObject& p_JsonObject):
    I_CircleStateGraphicsItem(p_JsonObject, Qt::green, new EntryStateModel())
{
}

QString EntryStateGraphicsItem::getConnectableType() const
{
    return ConnectableTypes::ENTRY_STATE;
}

QString EntryStateGraphicsItem::getSerializableName() const
{
    return SERIALIZABLE_NAME;
}
