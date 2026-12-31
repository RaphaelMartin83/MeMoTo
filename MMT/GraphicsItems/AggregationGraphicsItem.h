#ifndef AGGREGATIONGRAPHICSITEM_H
#define AGGREGATIONGRAPHICSITEM_H

#include <GraphicsItems/I_OwnershipGraphicsItem.h>

class AggregationGraphicsItem:
        public I_OwnershipGraphicsItem
{
public:
    AggregationGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container);
    AggregationGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container,
            const QList<QPoint>& p_ForcedPath);
    AggregationGraphicsItem(const QJsonObject& p_JsonObject,
            I_ConnectableContainer* p_Container);

    // I_Serializable
    QString getSerializableName() const;

    static const char* SERIALIZABLE_NAME;
};

#endif // AGGREGATIONGRAPHICSITEM_H
