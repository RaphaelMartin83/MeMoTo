#include <QPainter>
#include <QPen>

#include "GraphicsRoundedRectItem.h"

GraphicsRoundedRectItem::GraphicsRoundedRectItem(QRect p_Rect):
    QGraphicsRectItem(p_Rect)
{

}

QPainterPath GraphicsRoundedRectItem::shape() const
{
    QPainterPath l_Ret;

    l_Ret.moveTo(this->rect().topLeft());
    l_Ret.addRoundedRect(this->rect(), 10, 10, Qt::AbsoluteSize);

    return l_Ret;
}

void GraphicsRoundedRectItem::paint(QPainter* painter,
                                    const QStyleOptionGraphicsItem* option,
                                    QWidget* widget)
{
    Q_UNUSED(option);
    Q_UNUSED(widget);

    QPen l_Pen(Qt::black);
    l_Pen.setWidth(1.0);
    l_Pen.setStyle(this->pen().style());

    painter->setRenderHint(QPainter::Antialiasing);
    painter->setPen(l_Pen);
    painter->setBrush(this->brush());
    painter->drawPath(this->shape());
}
