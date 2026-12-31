#include <QBrush>

#include <GraphicsItems/FinalStateGraphicsItem.h>

#include <Model/ItemTypes.h>

const char* FinalStateGraphicsItem::SERIALIZABLE_NAME = ItemTypes::FINAL_STATE;

FinalStateGraphicsItem::FinalStateGraphicsItem(const QPoint& p_Pos):
    I_CircleStateGraphicsItem(p_Pos, Qt::white, new CircleStateModel())
  , m_Disc(new QGraphicsEllipseItem())
{
    m_Disc->setBrush(Qt::blue);
    this->addToGroup(m_Disc);

    FinalStateGraphicsItem::refreshDisplay();
}

FinalStateGraphicsItem::FinalStateGraphicsItem(const QJsonObject& p_JsonObject):
    I_CircleStateGraphicsItem(p_JsonObject, Qt::white, new CircleStateModel())
  , m_Disc(new QGraphicsEllipseItem())
{
    m_Disc->setBrush(Qt::blue);
    this->addToGroup(m_Disc);

    FinalStateGraphicsItem::refreshDisplay();
}

void FinalStateGraphicsItem::updateShape()
{
    I_CircleStateGraphicsItem::updateShape();

    const QRect l_Ring = this->getCollisionRectangle();
    const int l_border = l_Ring.width()/5;
    m_Disc->setRect(l_Ring.adjusted(l_border, l_border, -l_border, -l_border));
}

QString FinalStateGraphicsItem::getConnectableType() const
{
    return ConnectableTypes::FINAL_STATE;
}

QString FinalStateGraphicsItem::getSerializableName() const
{
    return SERIALIZABLE_NAME;
}
