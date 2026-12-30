#ifndef COMPOSITIONGRAPHICSITEM_H
#define COMPOSITIONGRAPHICSITEM_H

#include <GraphicsItems/I_OwnershipGraphicsItem.h>

class CompositionGraphicsItem:
        public I_OwnershipGraphicsItem
{
public:
    CompositionGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container);
    CompositionGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container,
            const QList<QPoint>& p_ForcedPath);
    CompositionGraphicsItem(const QJsonObject& p_JsonObject,
            I_ConnectableContainer* p_Container);

    // I_Serializable
    QString getSerializableName() const;

    static const char* SERIALIZABLE_NAME;
};

#endif // COMPOSITIONGRAPHICSITEM_H
