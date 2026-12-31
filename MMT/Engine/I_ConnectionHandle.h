#ifndef I_CONNECTIONHANDLE_H
#define I_CONNECTIONHANDLE_H

#include <QPoint>

#include <Model/ConnectionDefinitions.h>

// A point of a connectable where connectors can be plugged
class I_ConnectionHandle
{
public:
    virtual ~I_ConnectionHandle() {}

    virtual const eConnectDirection& getHandlePosition() const = 0;
    virtual QPoint getHandleCoordinates() const = 0;
    virtual void selectForConnection() = 0;
    virtual void unselect() = 0;
};

#endif // I_CONNECTIONHANDLE_H
