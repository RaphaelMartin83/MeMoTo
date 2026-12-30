#include <GraphicsItems/AggregationGraphicsItem.h>

#include <Model/ItemTypes.h>

const char* AggregationGraphicsItem::SERIALIZABLE_NAME = ItemTypes::AGGREGATION;

AggregationGraphicsItem::AggregationGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container):
    I_OwnershipGraphicsItem(p_ConnectFrom, p_ConnectTo, p_fromPoint, p_toPoint, p_Container, new OwnershipModel(), Qt::white)
{
}

AggregationGraphicsItem::AggregationGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container,
            const QList<QPoint>& p_ForcedPath):
    I_OwnershipGraphicsItem(p_ConnectFrom, p_ConnectTo, p_fromPoint, p_toPoint, p_Container, p_ForcedPath, new OwnershipModel(), Qt::white)
{
}

AggregationGraphicsItem::AggregationGraphicsItem(
            const QJsonObject& p_JsonObject,
            I_ConnectableContainer* p_Container):
    I_OwnershipGraphicsItem(p_JsonObject, p_Container, new OwnershipModel(), Qt::white)
{
}

QString AggregationGraphicsItem::getSerializableName() const
{
    return SERIALIZABLE_NAME;
}
