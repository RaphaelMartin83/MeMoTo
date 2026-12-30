#include <GraphicsItems/CompositionGraphicsItem.h>

const char* CompositionGraphicsItem::SERIALIZABLE_NAME = "Compositions";

CompositionGraphicsItem::CompositionGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container):
    I_OwnershipGraphicsItem(p_ConnectFrom, p_ConnectTo, p_fromPoint, p_toPoint, p_Container, Qt::black)
{
}

CompositionGraphicsItem::CompositionGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container,
            const QList<QPoint>& p_ForcedPath):
    I_OwnershipGraphicsItem(p_ConnectFrom, p_ConnectTo, p_fromPoint, p_toPoint, p_Container, p_ForcedPath, Qt::black)
{
}

CompositionGraphicsItem::CompositionGraphicsItem(
            const QJsonObject& p_JsonObject,
            I_ConnectableContainer* p_Container):
    I_OwnershipGraphicsItem(p_JsonObject, p_Container, Qt::black)
{
}

QString CompositionGraphicsItem::getSerializableName() const
{
    return SERIALIZABLE_NAME;
}
