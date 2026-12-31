#ifndef I_CONNECTOR_H
#define I_CONNECTOR_H

#include "I_Connectable.h"
#include "I_Selectable.h"

#include <Model/ConnectorModel.h>

class I_Connector: public I_Selectable
{
public:
    I_Connector(ConnectorModel* p_Model = nullptr):
        I_Selectable(QPoint(), false, (nullptr != p_Model) ? p_Model : new ConnectorModel())
    {

    }
    I_Connector(const QJsonObject& p_Json, ConnectorModel* p_Model = nullptr):
        I_Selectable(p_Json, (nullptr != p_Model) ? p_Model : new ConnectorModel())
    {

    }
    virtual bool needReroute() const = 0;
    virtual void reroute() = 0;
    virtual const I_Connectable* const getConnectFrom() const = 0;
    virtual void setConnectFrom(const I_Connectable* p_ConnectFrom) = 0;
    virtual const I_Connectable* const getConnectTo() const = 0;
    virtual void setConnectTo(const I_Connectable* p_ConnectTo) = 0;
};

#endif // I_CONNECTOR_H
