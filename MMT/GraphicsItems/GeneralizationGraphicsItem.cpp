#include <CommonGraphics/ConfigWidget.h>
#include <ConfigurationContexts/GeneralizationConfiguration.h>
#include <GraphicsItems/GeneralizationGraphicsItem.h>

const char* GeneralizationGraphicsItem::SERIALIZABLE_NAME = "Generalizations";

GeneralizationGraphicsItem::GeneralizationGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container):
    I_ArrowGraphicsItem(p_ConnectFrom, p_ConnectTo, p_fromPoint, p_toPoint, p_Container)
{
}

GeneralizationGraphicsItem::GeneralizationGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container,
            const QList<QPoint>& p_ForcedPath):
    I_ArrowGraphicsItem(p_ConnectFrom, p_ConnectTo, p_fromPoint, p_toPoint, p_Container, p_ForcedPath)
{
}

GeneralizationGraphicsItem::GeneralizationGraphicsItem(
            const QJsonObject& p_JsonObject,
            I_ConnectableContainer* p_Container):
    I_ArrowGraphicsItem(p_JsonObject, p_Container)
{
    this->setCurved(p_JsonObject["RouteType"].toString() == "Curved");
    GeneralizationGraphicsItem::refreshDisplay();
}

// I_Serializable
QJsonObject GeneralizationGraphicsItem::toJson() const
{
    QJsonObject l_MyJson = GraphicConnector::toJson();

    l_MyJson.insert("RouteType", this->isCurved()?"Curved":"Square");

    return l_MyJson;
}
void GeneralizationGraphicsItem::fromJson(const QJsonObject& p_Json)
{
    GraphicConnector::fromJson(p_Json);

    this->setCurved(p_Json["RouteType"].toString() == "Curved");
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
    l_Config.registerDiagram(this->getDiagramContainer());
    l_Config.setListener(this->getSelectableType(), this->getID());

    l_Config.setAutoRoute(!this->getPathIsForced());
    l_Config.setCurvedInfo(this->isCurved());

    ConfigWidget::open(&l_Config);
}
void GeneralizationGraphicsItem::applyConfiguration()
{
    this->setPathIsForced(!this->getConfig<GeneralizationConfiguration>().getAutoRoute());
    this->setCurved(this->getConfig<GeneralizationConfiguration>().getCurvedInfo());

    this->configurationApplied();
}
