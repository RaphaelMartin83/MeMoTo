#include <QBrush>
#include <QPainterPath>

#include <Engine/GridReferential.h>

#include <GraphicsItems/I_RectangleGraphicsItem.h>

static const int DISTANCE_BETWEEN_HANDLES = 5;
static const unsigned short ARROW_LENGTH = 20U;
static const unsigned short ARROW_WIDTH = 6U;
// Where the sides can be selected, as on the classes
static const int SIDE_SELECTION_THICKNESS = 30;
static const QSize MIN_RECTANGLE_SIZE(40, 40);

static bool isOnLeft(eConnectDirection p_Side)
{
    return (eConnectionDirection_Left == p_Side) || (eConnectionDirection_TopLeft == p_Side) || (eConnectionDirection_BotLeft == p_Side);
}
static bool isOnRight(eConnectDirection p_Side)
{
    return (eConnectionDirection_Right == p_Side) || (eConnectionDirection_TopRight == p_Side) || (eConnectionDirection_BotRight == p_Side);
}
static bool isOnTop(eConnectDirection p_Side)
{
    return (eConnectionDirection_Top == p_Side) || (eConnectionDirection_TopLeft == p_Side) || (eConnectionDirection_TopRight == p_Side);
}
static bool isOnBottom(eConnectDirection p_Side)
{
    return (eConnectionDirection_Bottom == p_Side) || (eConnectionDirection_BotLeft == p_Side) || (eConnectionDirection_BotRight == p_Side);
}
// The middle has to remain, to move the item
static int getSideThickness(int p_length)
{
    return qMin(SIDE_SELECTION_THICKNESS, p_length/3);
}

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
    // The middle may be between two points of the grid once a side has been moved
    this->setPosWithoutChildren(GridReferential::getPointOnGrid(this->getPos()));

    this->refreshDisplay();
}
QSize I_RectangleGraphicsItem::getSize() const
{
    return QSize(m_Model->m_Width, m_Model->m_Height);
}
QSize I_RectangleGraphicsItem::getMinimumSize() const
{
    return MIN_RECTANGLE_SIZE;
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
        bool l_isVisible = this->isSideSelected(i_arrow.key());
        for( eConnectDirection i_corner: {eConnectionDirection_TopLeft, eConnectionDirection_TopRight,
                                          eConnectionDirection_BotLeft, eConnectionDirection_BotRight} )
        {
            const bool l_isNextTo = (isOnLeft(i_arrow.key()) && isOnLeft(i_corner)) || (isOnRight(i_arrow.key()) && isOnRight(i_corner)) ||
                                    (isOnTop(i_arrow.key()) && isOnTop(i_corner)) || (isOnBottom(i_arrow.key()) && isOnBottom(i_corner));
            l_isVisible = l_isVisible || (l_isNextTo && this->isSideSelected(i_corner));
        }
        i_arrow.value()->setVisible(l_isVisible);
    }
}

bool I_RectangleGraphicsItem::isItYou(QPoint p_Pos) const
{
    // Even where the outline is cut, otherwise some corners could not be selected
    return this->getCollisionRectangle().contains(p_Pos);
}
eConnectDirection I_RectangleGraphicsItem::findSide(const QPoint& p_Pos) const
{
    if( !this->isItYou(p_Pos) )
    {
        return eConnectionDirection_None;
    }

    const QPoint l_Distance = p_Pos - this->getCollisionRectangle().topLeft();
    const int l_thicknessX = getSideThickness(m_Model->m_Width);
    const int l_thicknessY = getSideThickness(m_Model->m_Height);
    const bool l_isLeft = l_Distance.x() < l_thicknessX;
    const bool l_isRight = l_Distance.x() > m_Model->m_Width - l_thicknessX;
    if( l_Distance.y() < l_thicknessY )
    {
        return l_isLeft ? eConnectionDirection_TopLeft : (l_isRight ? eConnectionDirection_TopRight : eConnectionDirection_Top);
    }
    if( l_Distance.y() > m_Model->m_Height - l_thicknessY )
    {
        return l_isLeft ? eConnectionDirection_BotLeft : (l_isRight ? eConnectionDirection_BotRight : eConnectionDirection_Bottom);
    }
    return l_isLeft ? eConnectionDirection_Left : (l_isRight ? eConnectionDirection_Right : eConnectionDirection_None);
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
    const QPoint l_Pos = GridReferential::getPointOnGrid(p_Pos);
    const QSize l_Min = this->getMinimumSize();
    QPoint l_TopLeft = this->getCollisionRectangle().topLeft();
    QPoint l_BotRight = l_TopLeft + QPoint(m_Model->m_Width, m_Model->m_Height);

    // The opposite side does not move, and can't be reached
    if( isOnLeft(p_Side) )
    {
        l_TopLeft.setX(qMin(l_Pos.x(), l_BotRight.x() - l_Min.width()));
    }
    else if( isOnRight(p_Side) )
    {
        l_BotRight.setX(qMax(l_Pos.x(), l_TopLeft.x() + l_Min.width()));
    }
    if( isOnTop(p_Side) )
    {
        l_TopLeft.setY(qMin(l_Pos.y(), l_BotRight.y() - l_Min.height()));
    }
    else if( isOnBottom(p_Side) )
    {
        l_BotRight.setY(qMax(l_Pos.y(), l_TopLeft.y() + l_Min.height()));
    }

    m_Model->m_Width = l_BotRight.x() - l_TopLeft.x();
    m_Model->m_Height = l_BotRight.y() - l_TopLeft.y();
    this->setPosWithoutChildren(l_TopLeft + QPoint(m_Model->m_Width/2, m_Model->m_Height/2));

    this->refreshDisplay();
}

QRect I_RectangleGraphicsItem::getCollisionRectangle() const
{
    return QRect(this->getPos() - QPoint(m_Model->m_Width/2, m_Model->m_Height/2), this->getSize());
}
