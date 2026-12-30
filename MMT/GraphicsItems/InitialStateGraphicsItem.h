#ifndef INITIALSTATEGRAPHICSITEM_H
#define INITIALSTATEGRAPHICSITEM_H

#include <GraphicsItems/I_CircleStateGraphicsItem.h>

class InitialStateGraphicsItem:
        public I_CircleStateGraphicsItem
{
public:
    InitialStateGraphicsItem(const QPoint& p_Pos);
    InitialStateGraphicsItem(const QJsonObject& p_JsonObject);

    // I_Connectable interface
    QString getConnectableType() const;

    // I_Serializable
    QString getSerializableName() const;

    static const char* SERIALIZABLE_NAME;
};

#endif // INITIALSTATEGRAPHICSITEM_H
