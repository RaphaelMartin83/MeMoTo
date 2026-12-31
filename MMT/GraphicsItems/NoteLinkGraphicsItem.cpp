#include <QPen>

#include <CommonGraphics/ConfigWidget.h>
#include <ConfigurationContexts/RouteConfiguration.h>
#include <GraphicsItems/NoteLinkGraphicsItem.h>

#include <Model/ItemTypes.h>

const char* NoteLinkGraphicsItem::SERIALIZABLE_NAME = ItemTypes::NOTE_LINK;

NoteLinkGraphicsItem::NoteLinkGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container):
    I_ConfigurableConnectorGraphicsItem(p_ConnectFrom, p_ConnectTo, p_fromPoint, p_toPoint, p_Container, new ConnectorModel())
{
    NoteLinkGraphicsItem::refreshDisplay();
}

NoteLinkGraphicsItem::NoteLinkGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container,
            const QList<QPoint>& p_ForcedPath):
    I_ConfigurableConnectorGraphicsItem(p_ConnectFrom, p_ConnectTo, p_fromPoint, p_toPoint, p_Container, p_ForcedPath, new ConnectorModel())
{
    NoteLinkGraphicsItem::refreshDisplay();
}

NoteLinkGraphicsItem::NoteLinkGraphicsItem(
            const QJsonObject& p_JsonObject,
            I_ConnectableContainer* p_Container):
    I_ConfigurableConnectorGraphicsItem(p_JsonObject, p_Container, new ConnectorModel())
{
    NoteLinkGraphicsItem::refreshDisplay();
}

void NoteLinkGraphicsItem::refreshDisplay()
{
    this->clear();

    GraphicConnector::refreshDisplay();

    this->setLinesPen(QPen(Qt::darkGray, 2, Qt::DotLine));
}

// I_Selectable
QStringList NoteLinkGraphicsItem::getSearchFields() const
{
    return QStringList("ID");
}
QString NoteLinkGraphicsItem::getDataFromField(const QString& p_FieldName) const
{
    return ("ID" == p_FieldName) ? this->getID().toString() : "";
}

// I_Serializable
void NoteLinkGraphicsItem::fromJson(const QJsonObject& p_Json)
{
    GraphicConnector::fromJson(p_Json);

    this->refreshDisplay();
}
QString NoteLinkGraphicsItem::getSerializableName() const
{
    return SERIALIZABLE_NAME;
}

// I_Configurable
void NoteLinkGraphicsItem::openConfiguration()
{
    RouteConfiguration& l_Config = this->getConfig<RouteConfiguration>();
    l_Config.registerDiagram(this->getDiagramContainer());
    l_Config.setListener(this->getSelectableType(), this->getID());
    l_Config.setAutoRoute(!this->getPathIsForced());

    ConfigWidget::open(&l_Config);
}
void NoteLinkGraphicsItem::applyConfiguration()
{
    this->setPathIsForced(!this->getConfig<RouteConfiguration>().getAutoRoute());

    this->configurationApplied();
}
