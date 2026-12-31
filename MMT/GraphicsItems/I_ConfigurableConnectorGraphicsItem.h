#ifndef I_CONFIGURABLECONNECTORGRAPHICSITEM_H
#define I_CONFIGURABLECONNECTORGRAPHICSITEM_H

#include <CommonGraphics/GraphicConnector.h>

#include <Engine/I_Configurable.h>

// A connector which opens its configuration when it is selected
class I_ConfigurableConnectorGraphicsItem:
        public GraphicConnector,
        public I_Configurable
{
public:
    I_ConfigurableConnectorGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container,
            ConnectorModel* p_Model);
    I_ConfigurableConnectorGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container,
            const QList<QPoint>& p_ForcedPath,
            ConnectorModel* p_Model);
    I_ConfigurableConnectorGraphicsItem(const QJsonObject& p_JsonObject,
            I_ConnectableContainer* p_Container,
            ConnectorModel* p_Model);

    void reroute();

    // I_Selectable
    void select();
    void select(QPoint p_Pos);
    void unselect();
    QString getSelectableType() const;

protected:
    // To be called at the end of applyConfiguration
    void configurationApplied();
};

#endif // I_CONFIGURABLECONNECTORGRAPHICSITEM_H
