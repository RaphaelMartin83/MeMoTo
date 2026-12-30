#ifndef GENERALIZATIONGRAPHICSITEM_H
#define GENERALIZATIONGRAPHICSITEM_H

#include <GraphicsItems/I_ArrowGraphicsItem.h>

class GeneralizationGraphicsItem:
        public I_ArrowGraphicsItem
{
public:
    GeneralizationGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container);
    GeneralizationGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container,
            const QList<QPoint>& p_ForcedPath);
    GeneralizationGraphicsItem(const QJsonObject& p_JsonObject,
            I_ConnectableContainer* p_Container);

    // I_Serializable
    QJsonObject toJson() const;
    void fromJson(const QJsonObject& p_Json);
    QString getSerializableName() const;

    // I_Configurable
    void openConfiguration();
    void applyConfiguration();

    static const char* SERIALIZABLE_NAME;
};

#endif // GENERALIZATIONGRAPHICSITEM_H
