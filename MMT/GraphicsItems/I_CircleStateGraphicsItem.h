#ifndef I_CIRCLESTATEGRAPHICSITEM_H
#define I_CIRCLESTATEGRAPHICSITEM_H

#include <QGraphicsEllipseItem>
#include <QPoint>

#include <GraphicsItems/I_ShapeGraphicsItem.h>

#include <Model/CircleStateModel.h>

// A state which is only a circle, without any content
class I_CircleStateGraphicsItem:
        public I_ShapeGraphicsItem
{
public:
    I_CircleStateGraphicsItem(const QPoint& p_Pos, Qt::GlobalColor p_Color, CircleStateModel* p_Model);
    I_CircleStateGraphicsItem(const QJsonObject& p_JsonObject, Qt::GlobalColor p_Color, CircleStateModel* p_Model);

    void setDiameter(unsigned short p_Diameter);

    // I_Connectable interface
    virtual QRect getCollisionRectangle() const;

    // I_Serializable
    void fromJson(const QJsonObject& p_Json);

protected:
    // I_ShapeGraphicsItem
    void updateShape();
    void setupHandles();
    void resizeTo(eConnectDirection p_Side, QPoint p_Pos);

private:
    // Belongs to I_GraphicsItem
    CircleStateModel* m_Model;
    // Belongs to I_ShapeGraphicsItem
    QGraphicsEllipseItem* m_Circle;
};

#endif // I_CIRCLESTATEGRAPHICSITEM_H
