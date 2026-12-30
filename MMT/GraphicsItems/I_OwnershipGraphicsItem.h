#ifndef I_OWNERSHIPGRAPHICSITEM_H
#define I_OWNERSHIPGRAPHICSITEM_H

#include <QGraphicsTextItem>

#include <GraphicsItems/I_ConfigurableConnectorGraphicsItem.h>

#include <Model/OwnershipModel.h>

// A connector whose origin owns its destination: has a tip on the owner, and the names of the attributes
class I_OwnershipGraphicsItem:
        public I_ConfigurableConnectorGraphicsItem
{
public:
    I_OwnershipGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container,
            OwnershipModel* p_Model,
            Qt::GlobalColor p_TipColor);
    I_OwnershipGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container,
            const QList<QPoint>& p_ForcedPath,
            OwnershipModel* p_Model,
            Qt::GlobalColor p_TipColor);
    I_OwnershipGraphicsItem(const QJsonObject& p_JsonObject,
            I_ConnectableContainer* p_Container,
            OwnershipModel* p_Model,
            Qt::GlobalColor p_TipColor);

    void setAttributeNames(QList<QString> p_AttributeNames);
    const QList<QString>& getAttributesNames() const;

    // I_Selectable
    QStringList getSearchFields() const;
    QString getDataFromField(const QString& p_FieldName) const;

    // I_Configurable
    void openConfiguration();
    void applyConfiguration();

    // I_Serializable
    void fromJson(const QJsonObject& p_Json);

private:
    void setupTip();
    void setupLabel();
    void refreshDisplay();

    void clear();

    // Belongs to I_GraphicsItem
    OwnershipModel* m_Model;

    Qt::GlobalColor m_TipColor;
    QGraphicsTextItem* m_Text;
    QPoint m_LabelPosition;

    QGraphicsPolygonItem* m_Tip;
};

#endif // I_OWNERSHIPGRAPHICSITEM_H
