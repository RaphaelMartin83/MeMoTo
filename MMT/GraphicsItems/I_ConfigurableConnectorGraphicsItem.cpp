#include <Engine/I_DiagramContainer.h>

#include <GraphicsItems/I_ConfigurableConnectorGraphicsItem.h>

I_ConfigurableConnectorGraphicsItem::I_ConfigurableConnectorGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container,
            ConnectorModel* p_Model):
    GraphicConnector(p_ConnectFrom, p_ConnectTo, p_fromPoint, p_toPoint, p_Container, p_Model)
{
}

I_ConfigurableConnectorGraphicsItem::I_ConfigurableConnectorGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container,
            const QList<QPoint>& p_ForcedPath,
            ConnectorModel* p_Model):
    GraphicConnector(p_ConnectFrom, p_ConnectTo, p_fromPoint, p_toPoint, p_Container, p_ForcedPath, p_Model)
{
}

I_ConfigurableConnectorGraphicsItem::I_ConfigurableConnectorGraphicsItem(
            const QJsonObject& p_JsonObject,
            I_ConnectableContainer* p_Container,
            ConnectorModel* p_Model):
    GraphicConnector(p_JsonObject, p_Container, p_Model)
{
}

void I_ConfigurableConnectorGraphicsItem::reroute()
{
    GraphicConnector::reroute();

    this->refreshDisplay();
}

// I_Selectable
void I_ConfigurableConnectorGraphicsItem::select()
{
    GraphicConnector::select();

    if( true == this->isFullySelected() )
    {
        this->openConfiguration();
    }
}
void I_ConfigurableConnectorGraphicsItem::select(QPoint p_Pos)
{
    GraphicConnector::select(p_Pos);

    if( true == this->isFullySelected() )
    {
        this->openConfiguration();
    }
}
void I_ConfigurableConnectorGraphicsItem::unselect()
{
    GraphicConnector::unselect();

    this->closeConfiguration();
}
QString I_ConfigurableConnectorGraphicsItem::getSelectableType() const
{
    return this->getSerializableName();
}

void I_ConfigurableConnectorGraphicsItem::configurationApplied()
{
    if( false == this->getPathIsForced() )
    {
        this->route(this->getPath().first(),
                    this->getPath().last());
    }

    this->getDiagramContainer()->changed(this);

    this->closeConfiguration();
}
