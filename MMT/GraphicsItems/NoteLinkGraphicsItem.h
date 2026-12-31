#ifndef NOTELINKGRAPHICSITEM_H
#define NOTELINKGRAPHICSITEM_H

#include <GraphicsItems/I_ConfigurableConnectorGraphicsItem.h>

// Between a note and what it is about, whatever the direction
class NoteLinkGraphicsItem:
        public I_ConfigurableConnectorGraphicsItem
{
public:
    NoteLinkGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container);
    NoteLinkGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container,
            const QList<QPoint>& p_ForcedPath);
    NoteLinkGraphicsItem(const QJsonObject& p_JsonObject,
            I_ConnectableContainer* p_Container);

    // I_Selectable
    QStringList getSearchFields() const;
    QString getDataFromField(const QString& p_FieldName) const;

    // I_Serializable
    void fromJson(const QJsonObject& p_Json);
    QString getSerializableName() const;

    // I_Configurable
    void openConfiguration();
    void applyConfiguration();

    static const char* SERIALIZABLE_NAME;

protected:
    void refreshDisplay();
};

#endif // NOTELINKGRAPHICSITEM_H
