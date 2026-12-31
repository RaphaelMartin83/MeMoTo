#ifndef I_RELATIONGRAPHICSITEM_H
#define I_RELATIONGRAPHICSITEM_H

#include <GraphicsItems/I_ConfigurableConnectorGraphicsItem.h>

#include <Model/RelationModel.h>
#include <Model/RelationStyle.h>

class RelationConfiguration;

// A relation between classes: has a tip and a cardinality on each end, and a text
class I_RelationGraphicsItem:
        public I_ConfigurableConnectorGraphicsItem
{
public:
    I_RelationGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container,
            RelationModel* p_Model,
            const RelationStyle& p_Style);
    I_RelationGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container,
            const QList<QPoint>& p_ForcedPath,
            RelationModel* p_Model,
            const RelationStyle& p_Style);
    I_RelationGraphicsItem(const QJsonObject& p_JsonObject,
            I_ConnectableContainer* p_Container,
            RelationModel* p_Model,
            const RelationStyle& p_Style);

    void setText(const QString& p_Text);
    QString getText() const;
    void setCardinalities(const QString& p_From, const QString& p_To);
    const QString& getFromCardinality() const;
    const QString& getToCardinality() const;

    // I_Selectable
    QStringList getSearchFields() const;
    QString getDataFromField(const QString& p_FieldName) const;

    // I_Serializable
    void fromJson(const QJsonObject& p_Json);

protected:
    void setStyle(const RelationStyle& p_Style);

    // What is common to the forms of all the relations
    void fillConfiguration(RelationConfiguration& p_rConfig);
    void readConfiguration(const RelationConfiguration& p_Config);

    void refreshDisplay();
    void clear();

private:
    // p_angle: the direction of the line, from its end
    void addTip(eRelationTip p_Tip, const QPointF& p_End, qreal p_angle);
    void addText(const QString& p_Text, const QPoint& p_End, eConnectDirection p_Direction, bool p_isCardinality);

    // Belongs to I_GraphicsItem
    RelationModel* m_Model;

    RelationStyle m_Style;
    // The tips and the texts
    QList<QGraphicsItem*> m_Decorations;
};

#endif // I_RELATIONGRAPHICSITEM_H
