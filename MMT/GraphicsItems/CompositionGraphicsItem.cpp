#include <GraphicsItems/CompositionGraphicsItem.h>

#include <Model/ItemTypes.h>

const char* CompositionGraphicsItem::SERIALIZABLE_NAME = ItemTypes::COMPOSITION;

CompositionGraphicsItem::CompositionGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container):
    I_OwnershipGraphicsItem(p_ConnectFrom, p_ConnectTo, p_fromPoint, p_toPoint, p_Container, new OwnershipModel(), RelationStyle::ofType(ItemTypes::COMPOSITION))
{
}

CompositionGraphicsItem::CompositionGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container,
            const QList<QPoint>& p_ForcedPath):
    I_OwnershipGraphicsItem(p_ConnectFrom, p_ConnectTo, p_fromPoint, p_toPoint, p_Container, p_ForcedPath, new OwnershipModel(), RelationStyle::ofType(ItemTypes::COMPOSITION))
{
}

CompositionGraphicsItem::CompositionGraphicsItem(
            const QJsonObject& p_JsonObject,
            I_ConnectableContainer* p_Container):
    I_OwnershipGraphicsItem(p_JsonObject, p_Container, new OwnershipModel(), RelationStyle::ofType(ItemTypes::COMPOSITION))
{
}

QString CompositionGraphicsItem::getSerializableName() const
{
    return SERIALIZABLE_NAME;
}
