#include <CommonGraphics/ConfigWidget.h>
#include <ConfigurationContexts/GeneralizationConfiguration.h>
#include <GraphicsItems/GeneralizationGraphicsItem.h>

#include <Model/GeneralizationModel.h>
#include <Model/ItemTypes.h>

const char* GeneralizationGraphicsItem::SERIALIZABLE_NAME = ItemTypes::GENERALIZATION;

GeneralizationGraphicsItem::GeneralizationGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container):
    I_RelationGraphicsItem(p_ConnectFrom, p_ConnectTo, p_fromPoint, p_toPoint, p_Container, new GeneralizationModel(), RelationStyle::ofType(ItemTypes::GENERALIZATION))
{
}

GeneralizationGraphicsItem::GeneralizationGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container,
            const QList<QPoint>& p_ForcedPath):
    I_RelationGraphicsItem(p_ConnectFrom, p_ConnectTo, p_fromPoint, p_toPoint, p_Container, p_ForcedPath, new GeneralizationModel(), RelationStyle::ofType(ItemTypes::GENERALIZATION))
{
}

GeneralizationGraphicsItem::GeneralizationGraphicsItem(
            const QJsonObject& p_JsonObject,
            I_ConnectableContainer* p_Container):
    I_RelationGraphicsItem(p_JsonObject, p_Container, new GeneralizationModel(), RelationStyle::ofType(ItemTypes::GENERALIZATION))
{
    // The path depends on it
    this->setCurved(this->isCurved());
    GeneralizationGraphicsItem::refreshDisplay();
}

// I_Serializable
void GeneralizationGraphicsItem::fromJson(const QJsonObject& p_Json)
{
    GraphicConnector::fromJson(p_Json);

    // The path depends on it
    this->setCurved(this->isCurved());
    this->refreshDisplay();
}
QString GeneralizationGraphicsItem::getSerializableName() const
{
    return SERIALIZABLE_NAME;
}

// I_Configurable
void GeneralizationGraphicsItem::openConfiguration()
{
    GeneralizationConfiguration& l_Config = this->getConfig<GeneralizationConfiguration>();
    this->fillConfiguration(l_Config);
    l_Config.setCurvedInfo(this->isCurved());

    ConfigWidget::open(&l_Config);
}
void GeneralizationGraphicsItem::applyConfiguration()
{
    this->readConfiguration(this->getConfig<GeneralizationConfiguration>());
    this->setCurved(this->getConfig<GeneralizationConfiguration>().getCurvedInfo());

    this->configurationApplied();
}
