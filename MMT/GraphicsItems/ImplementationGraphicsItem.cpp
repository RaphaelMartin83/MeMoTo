#include <CommonGraphics/ConfigWidget.h>
#include <ConfigurationContexts/RelationConfiguration.h>
#include <GraphicsItems/ImplementationGraphicsItem.h>

#include <Model/ItemTypes.h>

const char* ImplementationGraphicsItem::SERIALIZABLE_NAME = ItemTypes::IMPLEMENTATION;

ImplementationGraphicsItem::ImplementationGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container):
    I_RelationGraphicsItem(p_ConnectFrom, p_ConnectTo, p_fromPoint, p_toPoint, p_Container, new RelationModel(), RelationStyle::ofType(ItemTypes::IMPLEMENTATION))
{
}

ImplementationGraphicsItem::ImplementationGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container,
            const QList<QPoint>& p_ForcedPath):
    I_RelationGraphicsItem(p_ConnectFrom, p_ConnectTo, p_fromPoint, p_toPoint, p_Container, p_ForcedPath, new RelationModel(), RelationStyle::ofType(ItemTypes::IMPLEMENTATION))
{
}

ImplementationGraphicsItem::ImplementationGraphicsItem(
            const QJsonObject& p_JsonObject,
            I_ConnectableContainer* p_Container):
    I_RelationGraphicsItem(p_JsonObject, p_Container, new RelationModel(), RelationStyle::ofType(ItemTypes::IMPLEMENTATION))
{
}

QString ImplementationGraphicsItem::getSerializableName() const
{
    return SERIALIZABLE_NAME;
}

// I_Configurable
void ImplementationGraphicsItem::openConfiguration()
{
    RelationConfiguration& l_Config = this->getConfig<RelationConfiguration>();
    this->fillConfiguration(l_Config);

    ConfigWidget::open(&l_Config);
}
void ImplementationGraphicsItem::applyConfiguration()
{
    this->readConfiguration(this->getConfig<RelationConfiguration>());

    this->configurationApplied();
}
