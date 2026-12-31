#ifndef JOINGRAPHICSITEM_H
#define JOINGRAPHICSITEM_H

#include <GraphicsItems/I_RectangleGraphicsItem.h>

// Waits for several transitions before going on
class JoinGraphicsItem:
        public I_RectangleGraphicsItem
{
public:
    JoinGraphicsItem(const QPoint& p_Pos);
    JoinGraphicsItem(const QJsonObject& p_JsonObject);

    // I_Connectable interface
    QString getConnectableType() const;

    // I_Serializable
    QString getSerializableName() const;

    static const char* SERIALIZABLE_NAME;
};

#endif // JOINGRAPHICSITEM_H
