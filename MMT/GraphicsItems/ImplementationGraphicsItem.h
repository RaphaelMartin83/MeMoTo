#ifndef IMPLEMENTATIONGRAPHICSITEM_H
#define IMPLEMENTATIONGRAPHICSITEM_H

#include <GraphicsItems/I_RelationGraphicsItem.h>

class ImplementationGraphicsItem:
        public I_RelationGraphicsItem
{
public:
    ImplementationGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container);
    ImplementationGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container,
            const QList<QPoint>& p_ForcedPath);
    ImplementationGraphicsItem(const QJsonObject& p_JsonObject,
            I_ConnectableContainer* p_Container);

    // I_Serializable
    QString getSerializableName() const;

    // I_Configurable
    void openConfiguration();
    void applyConfiguration();

    static const char* SERIALIZABLE_NAME;
};

#endif // IMPLEMENTATIONGRAPHICSITEM_H
