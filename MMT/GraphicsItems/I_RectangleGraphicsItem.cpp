#include <QBrush>
#include <QPainterPath>

#include <Engine/GridReferential.h>

#include <GraphicsItems/I_RectangleGraphicsItem.h>

static const int DISTANCE_BETWEEN_HANDLES = 5;
static const unsigned short ARROW_LENGTH = 20U;
static const unsigned short ARROW_WIDTH = 6U;

// Twice the span of the grid, as the position is in the middle
static int roundUp(int p_length)
{
    const int l_multiple = 2*GridReferential::getGridDistance(1, GridReferential::eFindDirectUp);
    return ((p_length + l_multiple - 1) / l_multiple) * l_multiple;
}

I_RectangleGraphicsItem::I_RectangleGraphicsItem(const QPoint& p_Pos, const QSize& p_Size, const QColor& p_Color, RectangleModel* p_Model):
    I_ShapeGraphicsItem(p_Pos, new QGraphicsPathItem(), p_Model)
  , m_Model(p_Model)
  , m_Rectangle(static_cast<QGraphicsPathItem*>(this->getShape()))
{
    m_Model->m_Width = p_Size.width();
    m_Model->m_Height = p_Size.height();
    m_Rectangle->setBrush(p_Color);
    this->createArrows();

    I_RectangleGraphicsItem::refreshDisplay();
}

I_RectangleGraphicsItem::I_RectangleGraphicsItem(const QJsonObject& p_JsonObject, const QColor& p_Color, RectangleModel* p_Model):
    I_ShapeGraphicsItem(p_JsonObject, new QGraphicsPathItem(), p_Model)
  , m_Model(p_Model)
  , m_Rectangle(static_cast<QGraphicsPathItem*>(this->getShape()))
{
    m_Rectangle->setBrush(p_Color);
    this->createArrows();

    I_RectangleGraphicsItem::refreshDisplay();
}

void I_RectangleGraphicsItem::setSize(const QSize& p_Size)
{
    const QSize l_Size = p_Size.expandedTo(this->getMinimumSize());
    m_Model->m_Width = roundUp(l_Size.width());
    m_Model->m_Height = roundUp(l_Size.height());

    this->refreshDisplay();
}
QSize I_RectangleGraphicsItem::getSize() const
{
    return QSize(m_Model->m_Width, m_Model->m_Height);
}
QSize I_RectangleGraphicsItem::getMinimumSize() const
{
    return QSize(1, 1);
}

QPainterPath I_RectangleGraphicsItem::getOutline(const QRect& p_Area) const
{
    QPainterPath l_Ret;
    l_Ret.addRect(p_Area);
    return l_Ret;
}
void I_RectangleGraphicsItem::updateShape()
{
    m_Rectangle->setPath(this->getOutline(this->getCollisionRectangle()));

    for( auto i_arrow = m_Arrows.cbegin(); i_arrow != m_Arrows.cend(); i_arrow++ )
    {
        i_arrow.value()->setPosition(this->getMiddleOf(i_arrow.key()));
    }
}

void I_RectangleGraphicsItem::createArrows()
{
    for( eConnectDirection i_side: {eConnectionDirection_Left, eConnectionDirection_Right,
                                    eConnectionDirection_Top, eConnectionDirection_Bottom} )
    {
        const bool l_isHorizontal = (eConnectionDirection_Left == i_side) || (eConnectionDirection_Right == i_side);
        DoubleArrowGraphicsItem* l_Arrow = new DoubleArrowGraphicsItem(
            l_isHorizontal ? eArrowDirection_Horizontal : eArrowDirection_Vertical,
            ARROW_LENGTH, ARROW_WIDTH, this->getMiddleOf(i_side), Qt::red);
        // Above the text of the notes
        l_Arrow->setZValue(1);
        l_Arrow->setVisible(false);
        this->addToGroup(l_Arrow);
        m_Arrows.insert(i_side, l_Arrow);
    }
}
QPoint I_RectangleGraphicsItem::getMiddleOf(eConnectDirection p_Side) const
{
    switch( p_Side )
    {
    case eConnectionDirection_Left:
        return this->getPos() - QPoint(m_Model->m_Width/2, 0);
    case eConnectionDirection_Right:
        return this->getPos() + QPoint(m_Model->m_Width/2, 0);
    case eConnectionDirection_Top:
        return this->getPos() - QPoint(0, m_Model->m_Height/2);
    case eConnectionDirection_Bottom:
        return this->getPos() + QPoint(0, m_Model->m_Height/2);
    default:
        return this->getPos();
    }
}
void I_RectangleGraphicsItem::displaySelection()
{
    for( auto i_arrow = m_Arrows.cbegin(); i_arrow != m_Arrows.cend(); i_arrow++ )
    {
        i_arrow.value()->setVisible(this->isSideSelected(i_arrow.key()));
    }
}

void I_RectangleGraphicsItem::setupHandles()
{
    const QPoint l_TopLeft = this->getPos() - QPoint(m_Model->m_Width/2, m_Model->m_Height/2);

    // From left to right and from top to bottom, side by side: the files tell the number of the handle
    for( eConnectDirection i_side: {eConnectionDirection_Top, eConnectionDirection_Bottom} )
    {
        const int l_y = (eConnectionDirection_Top == i_side) ? 0 : m_Model->m_Height;
        for( int i_x = DISTANCE_BETWEEN_HANDLES; i_x < m_Model->m_Width; i_x += DISTANCE_BETWEEN_HANDLES )
        {
            this->addHandle(l_TopLeft + QPoint(i_x, l_y), i_side);
        }
    }
    for( eConnectDirection i_side: {eConnectionDirection_Left, eConnectionDirection_Right} )
    {
        const int l_x = (eConnectionDirection_Left == i_side) ? 0 : m_Model->m_Width;
        for( int i_y = DISTANCE_BETWEEN_HANDLES; i_y < m_Model->m_Height; i_y += DISTANCE_BETWEEN_HANDLES )
        {
            this->addHandle(l_TopLeft + QPoint(l_x, i_y), i_side);
        }
    }
}

void I_RectangleGraphicsItem::resizeTo(eConnectDirection p_Side, QPoint p_Pos)
{
    // The middle does not move
    const QPoint l_Distance = GridReferential::getPointOnGrid(p_Pos) - this->getPos();
    QSize l_Size = this->getSize();
    switch( p_Side )
    {
    case eConnectionDirection_Left:
        l_Size.setWidth(-2*l_Distance.x());
        break;
    case eConnectionDirection_Right:
        l_Size.setWidth(2*l_Distance.x());
        break;
    case eConnectionDirection_Top:
        l_Size.setHeight(-2*l_Distance.y());
        break;
    case eConnectionDirection_Bottom:
        l_Size.setHeight(2*l_Distance.y());
        break;
    default:
        // Nothing to resize
        return;
    }

    this->setSize(l_Size);
}

QRect I_RectangleGraphicsItem::getCollisionRectangle() const
{
    return QRect(this->getPos() - QPoint(m_Model->m_Width/2, m_Model->m_Height/2), this->getSize());
}
