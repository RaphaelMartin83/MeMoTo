#ifndef I_OWNERSHIPGRAPHICSITEM_H
#define I_OWNERSHIPGRAPHICSITEM_H

#include <GraphicsItems/I_RelationGraphicsItem.h>

#include <Model/OwnershipModel.h>

// A relation whose origin owns its destination: its text is made of the names of the attributes
class I_OwnershipGraphicsItem:
        public I_RelationGraphicsItem
{
public:
    I_OwnershipGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container,
            OwnershipModel* p_Model,
            const RelationStyle& p_Style);
    I_OwnershipGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container,
            const QList<QPoint>& p_ForcedPath,
            OwnershipModel* p_Model,
            const RelationStyle& p_Style);
    I_OwnershipGraphicsItem(const QJsonObject& p_JsonObject,
            I_ConnectableContainer* p_Container,
            OwnershipModel* p_Model,
            const RelationStyle& p_Style);

    void setAttributeNames(QList<QString> p_AttributeNames);
    const QList<QString>& getAttributesNames() const;

    // I_Selectable
    QStringList getSearchFields() const;
    QString getDataFromField(const QString& p_FieldName) const;

    // I_Configurable
    void openConfiguration();
    void applyConfiguration();

private:
    // Belongs to I_GraphicsItem
    OwnershipModel* m_Model;
};

#endif // I_OWNERSHIPGRAPHICSITEM_H
