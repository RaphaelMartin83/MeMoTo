#ifndef ASSOCIATIONGRAPHICSITEM_H
#define ASSOCIATIONGRAPHICSITEM_H

#include <GraphicsItems/I_RelationGraphicsItem.h>

#include <Model/AssociationModel.h>

// The relation whose tips and line can be chosen
class AssociationGraphicsItem:
        public I_RelationGraphicsItem
{
public:
    AssociationGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container);
    AssociationGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container,
            const QList<QPoint>& p_ForcedPath);
    AssociationGraphicsItem(const QJsonObject& p_JsonObject,
            I_ConnectableContainer* p_Container);

    void setRelationStyle(const RelationStyle& p_Style);
    const RelationStyle& getRelationStyle() const;

    // I_Serializable
    void fromJson(const QJsonObject& p_Json);
    QString getSerializableName() const;

    // I_Configurable
    void openConfiguration();
    void applyConfiguration();

    static const char* SERIALIZABLE_NAME;

private:
    AssociationModel* getAssociation() const;
};

#endif // ASSOCIATIONGRAPHICSITEM_H
