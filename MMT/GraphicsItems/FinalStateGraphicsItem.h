#ifndef FINALSTATEGRAPHICSITEM_H
#define FINALSTATEGRAPHICSITEM_H

#include <GraphicsItems/I_CircleStateGraphicsItem.h>

// A ring around a disc
class FinalStateGraphicsItem:
        public I_CircleStateGraphicsItem
{
public:
    FinalStateGraphicsItem(const QPoint& p_Pos);
    FinalStateGraphicsItem(const QJsonObject& p_JsonObject);

    // I_Connectable interface
    QString getConnectableType() const;

    // I_Serializable
    QString getSerializableName() const;

    static const char* SERIALIZABLE_NAME;

protected:
    // I_ShapeGraphicsItem
    void updateShape();

private:
    QGraphicsEllipseItem* m_Disc;
};

#endif // FINALSTATEGRAPHICSITEM_H
