#include <CommonGraphics/ConfigWidget.h>
#include <ConfigurationContexts/AssociationConfiguration.h>
#include <GraphicsItems/AssociationGraphicsItem.h>

#include <Model/ItemTypes.h>

const char* AssociationGraphicsItem::SERIALIZABLE_NAME = ItemTypes::ASSOCIATION;

AssociationGraphicsItem::AssociationGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container):
    I_RelationGraphicsItem(p_ConnectFrom, p_ConnectTo, p_fromPoint, p_toPoint, p_Container, new AssociationModel(), RelationStyle::ofType(ItemTypes::ASSOCIATION))
{
}

AssociationGraphicsItem::AssociationGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container,
            const QList<QPoint>& p_ForcedPath):
    I_RelationGraphicsItem(p_ConnectFrom, p_ConnectTo, p_fromPoint, p_toPoint, p_Container, p_ForcedPath, new AssociationModel(), RelationStyle::ofType(ItemTypes::ASSOCIATION))
{
}

AssociationGraphicsItem::AssociationGraphicsItem(
            const QJsonObject& p_JsonObject,
            I_ConnectableContainer* p_Container):
    I_RelationGraphicsItem(p_JsonObject, p_Container, new AssociationModel(), RelationStyle::ofType(ItemTypes::ASSOCIATION))
{
    this->setStyle(this->getRelationStyle());
}

AssociationModel* AssociationGraphicsItem::getAssociation() const
{
    return this->getModelAs<AssociationModel>();
}

void AssociationGraphicsItem::setRelationStyle(const RelationStyle& p_Style)
{
    this->getAssociation()->m_Style = p_Style;
    this->setStyle(p_Style);
}
const RelationStyle& AssociationGraphicsItem::getRelationStyle() const
{
    return this->getAssociation()->m_Style;
}

// I_Serializable
void AssociationGraphicsItem::fromJson(const QJsonObject& p_Json)
{
    I_RelationGraphicsItem::fromJson(p_Json);

    this->setStyle(this->getRelationStyle());
}
QString AssociationGraphicsItem::getSerializableName() const
{
    return SERIALIZABLE_NAME;
}

// I_Configurable
void AssociationGraphicsItem::openConfiguration()
{
    AssociationConfiguration& l_Config = this->getConfig<AssociationConfiguration>();
    this->fillConfiguration(l_Config);
    l_Config.setStyle(this->getRelationStyle());

    ConfigWidget::open(&l_Config);
}
void AssociationGraphicsItem::applyConfiguration()
{
    const AssociationConfiguration& l_Config = this->getConfig<AssociationConfiguration>();
    this->readConfiguration(l_Config);
    this->setRelationStyle(l_Config.getStyle());

    this->configurationApplied();
}
