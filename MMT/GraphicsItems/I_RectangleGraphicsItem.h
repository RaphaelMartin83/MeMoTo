#ifndef I_RECTANGLEGRAPHICSITEM_H
#define I_RECTANGLEGRAPHICSITEM_H

#include <QGraphicsPathItem>
#include <QMap>
#include <QPoint>
#include <QSize>

#include <CommonGraphics/DoubleArrowGraphicsItem.h>

#include <GraphicsItems/I_ShapeGraphicsItem.h>

#include <Model/RectangleModel.h>

// A rectangle without any content, which can be connected anywhere on its sides
class I_RectangleGraphicsItem:
        public I_ShapeGraphicsItem
{
public:
    I_RectangleGraphicsItem(const QPoint& p_Pos, const QSize& p_Size, const QColor& p_Color, RectangleModel* p_Model);
    I_RectangleGraphicsItem(const QJsonObject& p_JsonObject, const QColor& p_Color, RectangleModel* p_Model);

    // Rounded so that the sides stay on the grid
    void setSize(const QSize& p_Size);
    QSize getSize() const;

    // I_Selectable interface
    bool isItYou(QPoint p_Pos) const;

    // I_Connectable interface
    virtual QRect getCollisionRectangle() const;

protected:
    // The smallest size it can be given
    virtual QSize getMinimumSize() const;
    virtual QPainterPath getOutline(const QRect& p_Area) const;

    // I_ShapeGraphicsItem
    void updateShape();
    void setupHandles();
    // A corner is on two sides
    eConnectDirection findSide(const QPoint& p_Pos) const;
    void resizeTo(eConnectDirection p_Side, QPoint p_Pos);
    // There are too many connections to show them all: there is an arrow on each side instead, like on the states
    void displaySelection();

private:
    void createArrows();
    QPoint getMiddleOf(eConnectDirection p_Side) const;

    // Belongs to I_GraphicsItem
    RectangleModel* m_Model;
    // Belongs to I_ShapeGraphicsItem
    QGraphicsPathItem* m_Rectangle;
    // Belong to the group
    QMap<eConnectDirection, DoubleArrowGraphicsItem*> m_Arrows;
};

#endif // I_RECTANGLEGRAPHICSITEM_H
