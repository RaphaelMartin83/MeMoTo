#ifndef FORKGRAPHICSITEM_H
#define FORKGRAPHICSITEM_H

#include <GraphicsItems/I_RectangleGraphicsItem.h>

// Where a transition is split into several ones, which are taken together
class ForkGraphicsItem:
        public I_RectangleGraphicsItem
{
public:
    ForkGraphicsItem(const QPoint& p_Pos);
    ForkGraphicsItem(const QJsonObject& p_JsonObject);

    // I_Connectable interface
    QString getConnectableType() const;

    // I_Serializable
    QString getSerializableName() const;

    static const char* SERIALIZABLE_NAME;
};

#endif // FORKGRAPHICSITEM_H
