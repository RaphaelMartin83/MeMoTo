#include <CommonGraphics/ConfigWidget.h>
#include <ConfigurationContexts/RouteConfiguration.h>
#include <GraphicsItems/ImplementationGraphicsItem.h>

#include <Model/ItemTypes.h>

const char* ImplementationGraphicsItem::SERIALIZABLE_NAME = ItemTypes::IMPLEMENTATION;

ImplementationGraphicsItem::ImplementationGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container):
    I_ArrowGraphicsItem(p_ConnectFrom, p_ConnectTo, p_fromPoint, p_toPoint, p_Container, new ConnectorModel(), Qt::DashLine)
{
}

ImplementationGraphicsItem::ImplementationGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container,
            const QList<QPoint>& p_ForcedPath):
    I_ArrowGraphicsItem(p_ConnectFrom, p_ConnectTo, p_fromPoint, p_toPoint, p_Container, p_ForcedPath, new ConnectorModel(), Qt::DashLine)
{
}

ImplementationGraphicsItem::ImplementationGraphicsItem(
            const QJsonObject& p_JsonObject,
            I_ConnectableContainer* p_Container):
    I_ArrowGraphicsItem(p_JsonObject, p_Container, new ConnectorModel(), Qt::DashLine)
{
}

QString ImplementationGraphicsItem::getSerializableName() const
{
    return SERIALIZABLE_NAME;
}

// I_Configurable
void ImplementationGraphicsItem::openConfiguration()
{
    RouteConfiguration& l_Config = this->getConfig<RouteConfiguration>();
    l_Config.registerDiagram(this->getDiagramContainer());
    l_Config.setListener(this->getSelectableType(), this->getID());

    l_Config.setAutoRoute(!this->getPathIsForced());

    ConfigWidget::open(&l_Config);
}
void ImplementationGraphicsItem::applyConfiguration()
{
    this->setPathIsForced(!this->getConfig<RouteConfiguration>().getAutoRoute());

    this->configurationApplied();
}
