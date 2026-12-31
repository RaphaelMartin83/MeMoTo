#include <QBrush>

#include <Engine/GridReferential.h>

#include <GraphicsItems/I_CircleStateGraphicsItem.h>

static const unsigned int DEFAULT_CIRCLE_DIAMETER = static_cast<unsigned int>(GridReferential::getGridDistance(80));

I_CircleStateGraphicsItem::I_CircleStateGraphicsItem(const QPoint& p_Pos, Qt::GlobalColor p_Color, CircleStateModel* p_Model):
    I_ShapeGraphicsItem(p_Pos, new QGraphicsEllipseItem(), p_Model)
  , m_Model(p_Model)
  , m_Circle(static_cast<QGraphicsEllipseItem*>(this->getShape()))
{
    this->setDiameter(DEFAULT_CIRCLE_DIAMETER);
    m_Circle->setBrush(p_Color);

    I_CircleStateGraphicsItem::refreshDisplay();
}

I_CircleStateGraphicsItem::I_CircleStateGraphicsItem(const QJsonObject& p_JsonObject, Qt::GlobalColor p_Color, CircleStateModel* p_Model):
    I_ShapeGraphicsItem(p_JsonObject, new QGraphicsEllipseItem(), p_Model)
  , m_Model(p_Model)
  , m_Circle(static_cast<QGraphicsEllipseItem*>(this->getShape()))
{
    this->setDiameter(m_Model->m_Diameter);
    m_Circle->setBrush(p_Color);

    I_CircleStateGraphicsItem::refreshDisplay();
}

void I_CircleStateGraphicsItem::setDiameter(unsigned short p_Diameter)
{
    m_Model->m_Diameter = GridReferential::getGridDistance(p_Diameter);
}

void I_CircleStateGraphicsItem::updateShape()
{
    m_Circle->setRect(this->getCollisionRectangle());
}

void I_CircleStateGraphicsItem::setupHandles()
{
    const int l_radius = m_Model->m_Diameter/2;

    this->addHandle(this->getPos() - QPoint(0, l_radius), eConnectionDirection_Top);
    this->addHandle(this->getPos() - QPoint(l_radius, 0), eConnectionDirection_Left);
    this->addHandle(this->getPos() + QPoint(0, l_radius), eConnectionDirection_Bottom);
    this->addHandle(this->getPos() + QPoint(l_radius, 0), eConnectionDirection_Right);
}

void I_CircleStateGraphicsItem::resizeTo(eConnectDirection p_Side, QPoint p_Pos)
{
    const QPoint l_Distance = p_Pos - this->getPos();
    int l_radius = m_Model->m_Diameter/2;
    switch( p_Side )
    {
    case eConnectionDirection_Left:
        l_radius = -l_Distance.x();
        break;
    case eConnectionDirection_Right:
        l_radius = l_Distance.x();
        break;
    case eConnectionDirection_Top:
        l_radius = -l_Distance.y();
        break;
    case eConnectionDirection_Bottom:
        l_radius = l_Distance.y();
        break;
    default:
        // Nothing to resize
        break;
    }
    this->setDiameter(qMax(static_cast<int>(DEFAULT_CIRCLE_DIAMETER), 2*l_radius));

    this->refreshDisplay();
}

QRect I_CircleStateGraphicsItem::getCollisionRectangle() const
{
    return QRect(this->getPos().x() - m_Model->m_Diameter/2, this->getPos().y() - m_Model->m_Diameter/2, m_Model->m_Diameter, m_Model->m_Diameter);
}

void I_CircleStateGraphicsItem::fromJson(const QJsonObject& p_Json)
{
    I_Connectable::fromJson(p_Json);

    this->setDiameter(m_Model->m_Diameter);

    this->refreshDisplay();
}
