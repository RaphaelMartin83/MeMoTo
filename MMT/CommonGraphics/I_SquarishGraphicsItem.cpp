#include <QBrush>
#include <QPen>
#include <QTextDocument>
#include <QTextOption>

#include <Engine/HumanReadableColor.h>
#include <Engine/MeMoToThemeDefinition.h>

#include "I_SquarishGraphicsItem.h"


static const unsigned short DEFAULT_HANDLES_DIAMETER = 8U;
static const unsigned short MIN_DIST_BETWEEN_HANDLES = 5U;
static const unsigned short SQUARE_CORNERS_SELECTION_THICKNESS = 30U;
// Smallest size reachable with the mouse: something shall be left between both selection corners
static const int SQUARE_MIN_SIZE = 80;
static const unsigned short SQUARE_TEXT_LABELS_HEIGHT = 15U;
static const QColor DEFAULT_SQUARE_COLOR("blanchedalmond");
static const unsigned short SQUARE_CLEARANCE = static_cast<unsigned short>(GridReferential::getGridDistance(100U));

I_SquarishGraphicsItem::I_SquarishGraphicsItem(const QPoint& p_Pos, const QString& p_Name,
                                              unsigned short p_Width,
                                              unsigned short p_Height,
                                              BoxModel* p_Model):
    I_ContainerGraphicsItem(p_Pos, (nullptr != p_Model) ? p_Model : new BoxModel())
  , m_Model(this->getModelAs<BoxModel>())
  , m_DefaultColor(DEFAULT_SQUARE_COLOR)
  , m_Rect(nullptr)
  , m_Handles()
  , m_SelectedHandlesDirection(eConnectionDirection_None)
  , m_SelectedHandleForConnectionFrom(nullptr)
  , m_SelectedHandleForConnectionTo(nullptr)
{
    m_Model->m_Name = p_Name;
    this->setWidth(p_Width);
    this->setHeight(p_Height);

    m_Rect = new GraphicsRoundedRectItem(QRect(
                                       this->getPos().x() - (m_Model->m_Width/2),
                                       this->getPos().y() - (m_Model->m_Height/2),
                                       m_Model->m_Width,
                                       m_Model->m_Height));
    this->setColor(DEFAULT_SQUARE_COLOR);
    this->addToGroup(m_Rect);

    m_NameGraphicsItem = new QGraphicsTextItem(m_Model->m_Name);
    m_NameGraphicsItem->document()->setDefaultTextOption(QTextOption(Qt::AlignCenter));
    this->addToGroup(m_NameGraphicsItem);

    m_LineUnderTitle = new QGraphicsLineItem();
    this->addToGroup(m_LineUnderTitle);

    m_LeftDoubleArrow = new DoubleArrowGraphicsItem();
    m_LeftDoubleArrow->setColor(Qt::red);
    m_LeftDoubleArrow->setDirection(eArrowDirection_Horizontal);
    m_LeftDoubleArrow->setLength(20U);
    m_LeftDoubleArrow->setWidth(6U);
    m_LeftDoubleArrow->setVisible(false);
    this->addToGroup(m_LeftDoubleArrow);

    m_RightDoubleArrow = new DoubleArrowGraphicsItem();
    m_RightDoubleArrow->setColor(Qt::red);
    m_RightDoubleArrow->setDirection(eArrowDirection_Horizontal);
    m_RightDoubleArrow->setLength(20U);
    m_RightDoubleArrow->setWidth(6U);
    m_RightDoubleArrow->setVisible(false);
    this->addToGroup(m_RightDoubleArrow);

    m_TopDoubleArrow = new DoubleArrowGraphicsItem();
    m_TopDoubleArrow->setColor(Qt::red);
    m_TopDoubleArrow->setDirection(eArrowDirection_Vertical);
    m_TopDoubleArrow->setLength(20U);
    m_TopDoubleArrow->setWidth(6U);
    m_TopDoubleArrow->setVisible(false);
    this->addToGroup(m_TopDoubleArrow);

    m_BotDoubleArrow = new DoubleArrowGraphicsItem();
    m_BotDoubleArrow->setColor(Qt::red);
    m_BotDoubleArrow->setDirection(eArrowDirection_Vertical);
    m_BotDoubleArrow->setLength(20U);
    m_BotDoubleArrow->setWidth(6U);
    m_BotDoubleArrow->setVisible(false);
    this->addToGroup(m_BotDoubleArrow);

    I_SquarishGraphicsItem::refreshDisplay();
}

I_SquarishGraphicsItem::I_SquarishGraphicsItem(const QJsonObject& p_Json, BoxModel* p_Model):
    I_ContainerGraphicsItem(p_Json, (nullptr != p_Model) ? p_Model : new BoxModel())
  , m_Model(this->getModelAs<BoxModel>())
  , m_DefaultColor(DEFAULT_SQUARE_COLOR)
{
    m_Rect = new GraphicsRoundedRectItem(QRect(
                                       this->getPos().x() - (m_Model->m_Width/2),
                                       this->getPos().y() - (m_Model->m_Height/2),
                                       m_Model->m_Width,
                                       m_Model->m_Height));
    this->addToGroup(m_Rect);

    m_NameGraphicsItem = new QGraphicsTextItem(m_Model->m_Name);
    m_NameGraphicsItem->document()->setDefaultTextOption(QTextOption(Qt::AlignCenter));
    this->addToGroup(m_NameGraphicsItem);

    m_LineUnderTitle = new QGraphicsLineItem();
    this->addToGroup(m_LineUnderTitle);

    m_LeftDoubleArrow = new DoubleArrowGraphicsItem();
    m_LeftDoubleArrow->setColor(Qt::red);
    m_LeftDoubleArrow->setDirection(eArrowDirection_Horizontal);
    m_LeftDoubleArrow->setLength(20U);
    m_LeftDoubleArrow->setWidth(6U);
    m_LeftDoubleArrow->setVisible(false);
    this->addToGroup(m_LeftDoubleArrow);

    m_RightDoubleArrow = new DoubleArrowGraphicsItem();
    m_RightDoubleArrow->setColor(Qt::red);
    m_RightDoubleArrow->setDirection(eArrowDirection_Horizontal);
    m_RightDoubleArrow->setLength(20U);
    m_RightDoubleArrow->setWidth(6U);
    m_RightDoubleArrow->setVisible(false);
    this->addToGroup(m_RightDoubleArrow);

    m_TopDoubleArrow = new DoubleArrowGraphicsItem();
    m_TopDoubleArrow->setColor(Qt::red);
    m_TopDoubleArrow->setDirection(eArrowDirection_Vertical);
    m_TopDoubleArrow->setLength(20U);
    m_TopDoubleArrow->setWidth(6U);
    m_TopDoubleArrow->setVisible(false);
    this->addToGroup(m_TopDoubleArrow);

    m_BotDoubleArrow = new DoubleArrowGraphicsItem();
    m_BotDoubleArrow->setColor(Qt::red);
    m_BotDoubleArrow->setDirection(eArrowDirection_Vertical);
    m_BotDoubleArrow->setLength(20U);
    m_BotDoubleArrow->setWidth(6U);
    m_BotDoubleArrow->setVisible(false);
    this->addToGroup(m_BotDoubleArrow);

    this->displayModelColor();

    I_SquarishGraphicsItem::refreshDisplay();
}

I_SquarishGraphicsItem::~I_SquarishGraphicsItem()
{
    this->removeFromGroup(m_Rect);
    delete m_Rect;

    this->removeFromGroup(m_NameGraphicsItem);
    delete m_NameGraphicsItem;

    this->removeFromGroup(m_LineUnderTitle);
    delete m_LineUnderTitle;

    deleteHandles();
}

void I_SquarishGraphicsItem::refreshDisplay()
{
    m_Rect->setRect(QRect(
                       this->getPos().x() - (m_Model->m_Width/2),
                        this->getPos().y() - (m_Model->m_Height/2),
                       m_Model->m_Width,
                       m_Model->m_Height));
    QPoint l_NameGraphicsItemPos(this->getPos().x() - (m_Model->m_Width/2),
                                 this->getPos().y() - (m_Model->m_Height/2));
    m_NameGraphicsItem->setPos(l_NameGraphicsItemPos);
    m_NameGraphicsItem->setTextWidth(m_Model->m_Width);
    m_NameGraphicsItem->setPlainText(m_Model->m_Name);
    m_NameGraphicsItem->setDefaultTextColor(TEXT_GRAPHICS_COLOR);
    m_LineUnderTitle->setLine(QLine(this->getPos().x() - (m_Model->m_Width/2),
                                    this->getPos().y() - (m_Model->m_Height/2) + SQUARE_TEXT_LABELS_HEIGHT*2,
                                    this->getPos().x() + (m_Model->m_Width/2),
                                    this->getPos().y() - (m_Model->m_Height/2) + SQUARE_TEXT_LABELS_HEIGHT*2));

    m_LeftDoubleArrow->setPosition(QPoint(this->getPos().x() - (m_Model->m_Width/2),
                                          this->getPos().y()));
    m_RightDoubleArrow->setPosition(QPoint(this->getPos().x() + (m_Model->m_Width/2),
                                           this->getPos().y()));
    m_TopDoubleArrow->setPosition(QPoint(this->getPos().x(), this->getPos().y() - (m_Model->m_Height/2)));
    m_BotDoubleArrow->setPosition(QPoint(this->getPos().x(), this->getPos().y() + (m_Model->m_Height/2)));

    this->deleteHandles();
    this->setupHandles();
    this->setZValue(getDepthFromPlan(this->getPlan()));

    if( true == m_isFullySelected )
    {
        this->selectAllHandles();
    }
    else
    {
        this->selectHandlesOnSide(m_SelectedHandlesDirection);
    }
}


void I_SquarishGraphicsItem::setWidth(unsigned short p_Width)
{
    m_Model->m_Width = p_Width;
}
void I_SquarishGraphicsItem::setHeight(unsigned short p_Height)
{
    m_Model->m_Height = p_Height;
}
unsigned short I_SquarishGraphicsItem::getWidth() const
{
    return m_Model->m_Width;
}
unsigned short I_SquarishGraphicsItem::getHeight() const
{
    return m_Model->m_Height;
}

void I_SquarishGraphicsItem::setName(const QString& p_Name)
{
    m_Model->m_Name = p_Name;
    m_NameGraphicsItem->setPlainText(m_Model->m_Name);
}
const QString& I_SquarishGraphicsItem::getName() const
{
    return m_Model->m_Name;
}
void I_SquarishGraphicsItem::setColor(QColor p_Color)
{
    // The forms give the color back when it has not been changed. It is kept as it was written, or not chosen.
    if( p_Color != this->getColor() )
    {
        m_Rect->setBrush(p_Color);
        m_Model->m_Color = this->getColorName();
    }
}
void I_SquarishGraphicsItem::displayModelColor()
{
    if( m_isFrame )
    {
        return;
    }

    const QColor l_Color(m_Model->m_Color);
    m_Rect->setBrush(l_Color.isValid() ? l_Color : m_DefaultColor);
    if( !l_Color.isValid() )
    {
        m_Model->m_Color.clear();
    }
}
void I_SquarishGraphicsItem::setDefaultColor(const QColor& p_Color)
{
    m_DefaultColor = p_Color;
    this->displayModelColor();
}
void I_SquarishGraphicsItem::displayAsFrame()
{
    m_isFrame = true;
    m_Model->m_Color.clear();
    m_Rect->setBrush(Qt::NoBrush);
    m_Rect->setPen(QPen(Qt::DashLine));
    m_NameGraphicsItem->setVisible(false);
    m_LineUnderTitle->setVisible(false);
}
QColor I_SquarishGraphicsItem::getColor() const
{
    return m_Rect->brush().color();
}
QString I_SquarishGraphicsItem::getColorName() const
{
    const QString l_Name = HumanReadableColor(this->getColor()).getHumanReadableColor();
    // Otherwise it would be lost once saved
    return l_Name.isEmpty() ? this->getColor().name() : l_Name;
}

void I_SquarishGraphicsItem::setupHandles()
{
    QPoint l_HandleCoordinates;

    // Top left handle
    l_HandleCoordinates.setX(this->getPos().x() - (m_Model->m_Width/2));
    l_HandleCoordinates.setY(this->getPos().y() - (m_Model->m_Height/2));
    m_Handles.append(new HandleGraphicsItem(l_HandleCoordinates, eConnectionDirection_TopLeft));
    this->addToGroup(m_Handles.last());

    // Top right
    l_HandleCoordinates.setX(this->getPos().x() + (m_Model->m_Width/2));
    l_HandleCoordinates.setY(this->getPos().y() - (m_Model->m_Height/2));
    m_Handles.append(new HandleGraphicsItem(l_HandleCoordinates, eConnectionDirection_TopRight));
    this->addToGroup(m_Handles.last());

    // Bot left
    l_HandleCoordinates.setX(this->getPos().x() - (m_Model->m_Width/2));
    l_HandleCoordinates.setY(this->getPos().y() + (m_Model->m_Height/2));
    m_Handles.append(new HandleGraphicsItem(l_HandleCoordinates, eConnectionDirection_BotLeft));
    this->addToGroup(m_Handles.last());

    // Bot right
    l_HandleCoordinates.setX(this->getPos().x() + (m_Model->m_Width/2));
    l_HandleCoordinates.setY(this->getPos().y() + (m_Model->m_Height/2));
    m_Handles.append(new HandleGraphicsItem(l_HandleCoordinates, eConnectionDirection_BotRight));
    this->addToGroup(m_Handles.last());

    // Set handles along state width
    for( unsigned short i_wHandles = MIN_DIST_BETWEEN_HANDLES;
         i_wHandles < m_Model->m_Width; i_wHandles+= MIN_DIST_BETWEEN_HANDLES )
    {
        // Top intermediate handles
        l_HandleCoordinates.setX(this->getPos().x() - (m_Model->m_Width/2) + i_wHandles);
        l_HandleCoordinates.setY(this->getPos().y() - (m_Model->m_Height/2));
        m_Handles.append(new HandleGraphicsItem(l_HandleCoordinates, eConnectionDirection_Top));
        this->addToGroup(m_Handles.last());
    }

    for( unsigned short i_wHandles = MIN_DIST_BETWEEN_HANDLES;
         i_wHandles < m_Model->m_Width; i_wHandles+= MIN_DIST_BETWEEN_HANDLES )
    {
        // Bot intermediate handles
        l_HandleCoordinates.setX(this->getPos().x() - (m_Model->m_Width/2) + i_wHandles);
        l_HandleCoordinates.setY(this->getPos().y() + (m_Model->m_Height/2));
        m_Handles.append(new HandleGraphicsItem(l_HandleCoordinates, eConnectionDirection_Bottom));
        this->addToGroup(m_Handles.last());
    }

    // Set handles along state height
    for( unsigned short i_hHandles = MIN_DIST_BETWEEN_HANDLES;
         i_hHandles < m_Model->m_Height; i_hHandles+=MIN_DIST_BETWEEN_HANDLES )
    {
        // Left intermediate handles
        l_HandleCoordinates.setX(this->getPos().x() - (m_Model->m_Width/2));
        l_HandleCoordinates.setY(this->getPos().y() - (m_Model->m_Height/2) + i_hHandles);
        m_Handles.append(new HandleGraphicsItem(l_HandleCoordinates, eConnectionDirection_Left));
        this->addToGroup(m_Handles.last());
    }

    for( unsigned short i_hHandles = MIN_DIST_BETWEEN_HANDLES;
         i_hHandles < m_Model->m_Height; i_hHandles+=MIN_DIST_BETWEEN_HANDLES )
    {
        // Right intermediate handles
        l_HandleCoordinates.setX(this->getPos().x() + (m_Model->m_Width/2));
        l_HandleCoordinates.setY(this->getPos().y() - (m_Model->m_Height/2) + i_hHandles);
        m_Handles.append(new HandleGraphicsItem(l_HandleCoordinates, eConnectionDirection_Right));
        this->addToGroup(m_Handles.last());
    }
}

void I_SquarishGraphicsItem::deleteHandles()
{
    for(unsigned int i_handles = 0U; i_handles < m_Handles.count(); i_handles++ )
    {
        this->removeFromGroup(m_Handles[i_handles]);
        delete m_Handles[i_handles];
    }
    m_Handles.clear();
}

QList<I_ConnectionHandle*> I_SquarishGraphicsItem::getConnectableHandles() const
{
    return QList<I_ConnectionHandle*>(m_Handles.begin(), m_Handles.end());
}
QRect I_SquarishGraphicsItem::getCollisionRectangle() const
{
    return QRect(this->getPos().x() - (m_Model->m_Width/2),
                 this->getPos().y() - (m_Model->m_Height/2),
                 m_Model->m_Width, m_Model->m_Height);
}
QString I_SquarishGraphicsItem::getConnectableName() const
{
    return m_Model->m_Name;
}

void I_SquarishGraphicsItem::select()
{
    this->selectAllHandles();
    m_isFullySelected = true;
}
void I_SquarishGraphicsItem::select(QPoint p_Pos)
{
    bool l_found = false;
    m_isFullySelected = false;

    // I'm a container
    if(this->selectChild(p_Pos))
    {
        return;
    }

    QPoint l_Pos = this->getPos();
    l_Pos.setX(l_Pos.x() - (m_Model->m_Width/2));
    l_Pos.setY(l_Pos.y() - (m_Model->m_Height/2));

    // Virtual selection corners
    if( (p_Pos.x() > l_Pos.x()) &&
            (p_Pos.x() < (l_Pos.x() + SQUARE_CORNERS_SELECTION_THICKNESS)) &&
            (p_Pos.y() > (l_Pos.y() + SQUARE_CORNERS_SELECTION_THICKNESS)) &&
            (p_Pos.y() < (l_Pos.y() + m_Model->m_Height - SQUARE_CORNERS_SELECTION_THICKNESS)) )
    {
        // Left
        m_SelectedHandlesDirection = eConnectionDirection_Left;
        m_LeftDoubleArrow->setVisible(true);
        l_found = true;
    }
    else if( (p_Pos.x() > (l_Pos.x() + m_Model->m_Width - SQUARE_CORNERS_SELECTION_THICKNESS)) &&
             (p_Pos.x() < (l_Pos.x() + m_Model->m_Width)) &&
             (p_Pos.y() > (l_Pos.y() + SQUARE_CORNERS_SELECTION_THICKNESS)) &&
             (p_Pos.y() < (l_Pos.y() + m_Model->m_Height - SQUARE_CORNERS_SELECTION_THICKNESS)) )
    {
        // Right
        m_SelectedHandlesDirection = eConnectionDirection_Right;
        m_RightDoubleArrow->setVisible(true);
        l_found = true;
    }
    else if( (p_Pos.x() > (l_Pos.x() + SQUARE_CORNERS_SELECTION_THICKNESS)) &&
              (p_Pos.x() < (l_Pos.x() + m_Model->m_Width - SQUARE_CORNERS_SELECTION_THICKNESS)) &&
              (p_Pos.y() > l_Pos.y()) &&
              (p_Pos.y() < (l_Pos.y() + SQUARE_CORNERS_SELECTION_THICKNESS)) )
    {
        // Top
        m_SelectedHandlesDirection = eConnectionDirection_Top;
        m_TopDoubleArrow->setVisible(true);
        l_found = true;
    }
    else if( (p_Pos.x() > (l_Pos.x() + SQUARE_CORNERS_SELECTION_THICKNESS)) &&
              (p_Pos.x() < (l_Pos.x() + m_Model->m_Width - SQUARE_CORNERS_SELECTION_THICKNESS)) &&
              (p_Pos.y() > (l_Pos.y() + m_Model->m_Height - SQUARE_CORNERS_SELECTION_THICKNESS)) &&
              (p_Pos.y() < (l_Pos.y() + m_Model->m_Height)) )
    {
        // Bottom
        m_SelectedHandlesDirection = eConnectionDirection_Bottom;
        m_BotDoubleArrow->setVisible(true);
        l_found = true;
    }
    else if( (p_Pos.x() > l_Pos.x()) &&
             (p_Pos.x() < (l_Pos.x() + SQUARE_CORNERS_SELECTION_THICKNESS)) &&
             (p_Pos.y() > l_Pos.y()) &&
             (p_Pos.y() < (l_Pos.y() + SQUARE_CORNERS_SELECTION_THICKNESS)) )
    {
        // Top Left
        m_SelectedHandlesDirection = eConnectionDirection_TopLeft;
        m_TopDoubleArrow->setVisible(true);
        m_LeftDoubleArrow->setVisible(true);
        l_found = true;
    }
    else if( (p_Pos.x() > (l_Pos.x() + m_Model->m_Width - SQUARE_CORNERS_SELECTION_THICKNESS)) &&
             (p_Pos.x() < (l_Pos.x() + m_Model->m_Width)) &&
             (p_Pos.y() > l_Pos.y()) &&
             (p_Pos.y() < (l_Pos.y() + SQUARE_CORNERS_SELECTION_THICKNESS)) )
    {
        // Top Right
        m_SelectedHandlesDirection = eConnectionDirection_TopRight;
        m_TopDoubleArrow->setVisible(true);
        m_RightDoubleArrow->setVisible(true);
        l_found = true;
    }
    else if( (p_Pos.x() > l_Pos.x()) &&
             (p_Pos.x() < (l_Pos.x() + SQUARE_CORNERS_SELECTION_THICKNESS)) &&
              (p_Pos.y() > (l_Pos.y() + m_Model->m_Height - SQUARE_CORNERS_SELECTION_THICKNESS)) &&
              (p_Pos.y() < (l_Pos.y() + m_Model->m_Height)) )
    {
        // Bot Left
        m_SelectedHandlesDirection = eConnectionDirection_BotLeft;
        m_BotDoubleArrow->setVisible(true);
        m_LeftDoubleArrow->setVisible(true);
        l_found = true;
    }
    else if( (p_Pos.x() > (l_Pos.x() + m_Model->m_Width - SQUARE_CORNERS_SELECTION_THICKNESS)) &&
             (p_Pos.x() < (l_Pos.x() + m_Model->m_Width)) &&
              (p_Pos.y() > (l_Pos.y() + m_Model->m_Height - SQUARE_CORNERS_SELECTION_THICKNESS)) &&
              (p_Pos.y() < (l_Pos.y() + m_Model->m_Height)) )
    {
        // Bottom Right
        m_SelectedHandlesDirection = eConnectionDirection_BotRight;
        m_BotDoubleArrow->setVisible(true);
        m_RightDoubleArrow->setVisible(true);
        l_found = true;
    }
    else
    {
        m_SelectedHandlesDirection = eConnectionDirection_None;
    }

    if( false == l_found && this->m_Rect->contains(p_Pos) )
    {
        this->selectAllHandles();
        m_isFullySelected = true;
    }
}

void I_SquarishGraphicsItem::selectAllHandles()
{
    m_LeftDoubleArrow->setVisible(true);
    m_RightDoubleArrow->setVisible(true);
    m_TopDoubleArrow->setVisible(true);
    m_BotDoubleArrow->setVisible(true);

    m_isFullySelected = true;
}

void I_SquarishGraphicsItem::selectHandlesOnSide(eConnectDirection p_Direction)
{
    switch(m_SelectedHandlesDirection)
    {
    case eConnectionDirection_Left:
    {
        m_SelectedHandlesDirection = eConnectionDirection_Left;
        m_LeftDoubleArrow->setVisible(true);
        break;
    }
    case eConnectionDirection_Right:
    {
        m_SelectedHandlesDirection = eConnectionDirection_Right;
        m_RightDoubleArrow->setVisible(true);
        break;
    }
    case eConnectionDirection_Top:
    {
        m_SelectedHandlesDirection = eConnectionDirection_Top;
        m_TopDoubleArrow->setVisible(true);
        break;
    }
    case eConnectionDirection_Bottom:
    {
        m_SelectedHandlesDirection = eConnectionDirection_Bottom;
        m_BotDoubleArrow->setVisible(true);
        break;
    }
    case eConnectionDirection_TopLeft:
    {
        m_SelectedHandlesDirection = eConnectionDirection_TopLeft;
        m_TopDoubleArrow->setVisible(true);
        m_LeftDoubleArrow->setVisible(true);
        break;
    }
    case eConnectionDirection_TopRight:
    {
        m_SelectedHandlesDirection = eConnectionDirection_TopRight;
        m_TopDoubleArrow->setVisible(true);
        m_RightDoubleArrow->setVisible(true);
        break;
    }
    case eConnectionDirection_BotLeft:
    {
        m_SelectedHandlesDirection = eConnectionDirection_BotLeft;
        m_BotDoubleArrow->setVisible(true);
        m_LeftDoubleArrow->setVisible(true);
        break;
    }
    case eConnectionDirection_BotRight:
    {
        m_SelectedHandlesDirection = eConnectionDirection_BotRight;
        m_BotDoubleArrow->setVisible(true);
        m_RightDoubleArrow->setVisible(true);
        break;
    }
    default:
    {
        break;
    }
    }
}

bool I_SquarishGraphicsItem::isSelected() const
{
    return (isFullySelected() || (eConnectionDirection_None != m_SelectedHandlesDirection));
}
bool I_SquarishGraphicsItem::isFullySelected() const
{
    return m_isFullySelected;
}

QPoint I_SquarishGraphicsItem::getFocusPosition() const
{
    return this->getPos();
}

void I_SquarishGraphicsItem::unselect()
{
    this->unselectChild();

    m_LeftDoubleArrow->setVisible(false);
    m_RightDoubleArrow->setVisible(false);
    m_TopDoubleArrow->setVisible(false);
    m_BotDoubleArrow->setVisible(false);

    m_isFullySelected = false;
    m_SelectedHandlesDirection = eConnectionDirection_None;
}

void I_SquarishGraphicsItem::move(QPoint p_Pos)
{
    QPoint l_Pos = GridReferential::getPointOnGrid(p_Pos);

    if( true == m_isFullySelected )
    {
        this->translateTo(l_Pos);
    }
    else
    {
        this->moveChild(l_Pos);
        this->resizeTo(l_Pos);
    }
}

bool I_SquarishGraphicsItem::isItYou(QPoint p_Pos) const
{
    bool l_isItMe = false;

    // First, check each handle perimeter
    for(unsigned short i_handles=0U;
        (i_handles < m_Handles.count()) && (false == l_isItMe);
        i_handles++ )
    {
        l_isItMe = m_Handles[i_handles]->isItYou(p_Pos);
    }

    l_isItMe = m_Rect->contains(p_Pos);

    return l_isItMe;
}

void I_SquarishGraphicsItem::translateTo(const QPoint& p_Pos)
{
    this->setPos(p_Pos);
}

void I_SquarishGraphicsItem::resizeTo(const QPoint& p_Pos)
{
    QPoint l_TopLeftPos;
    l_TopLeftPos.setX(this->getPos().x() - (m_Model->m_Width/2));
    l_TopLeftPos.setY(this->getPos().y() - (m_Model->m_Height/2));
    QPoint l_BotRightPos;
    l_BotRightPos.setX(this->getPos().x() + (m_Model->m_Width/2));
    l_BotRightPos.setY(this->getPos().y() + (m_Model->m_Height/2));

    // Depending on the direction of the selected handle, resize in different directions
    // A side cannot go beyond the opposite one
    switch(m_SelectedHandlesDirection)
    {
    case eConnectionDirection_Left:
    {
        // Modifies size and position
        l_TopLeftPos.setX(qMin(p_Pos.x(), l_BotRightPos.x() - SQUARE_MIN_SIZE));
        break;
    }
    case eConnectionDirection_Right:
    {
        l_BotRightPos.setX(qMax(p_Pos.x(), l_TopLeftPos.x() + SQUARE_MIN_SIZE));
        break;
    }
    case eConnectionDirection_Top:
    {
        l_TopLeftPos.setY(qMin(p_Pos.y(), l_BotRightPos.y() - SQUARE_MIN_SIZE));
        break;
    }
    case eConnectionDirection_Bottom:
    {
        l_BotRightPos.setY(qMax(p_Pos.y(), l_TopLeftPos.y() + SQUARE_MIN_SIZE));
        break;
    }
    case eConnectionDirection_TopLeft:
    {
        l_TopLeftPos.setX(qMin(p_Pos.x(), l_BotRightPos.x() - SQUARE_MIN_SIZE));
        l_TopLeftPos.setY(qMin(p_Pos.y(), l_BotRightPos.y() - SQUARE_MIN_SIZE));
        break;
    }
    case eConnectionDirection_TopRight:
    {
        l_TopLeftPos.setY(qMin(p_Pos.y(), l_BotRightPos.y() - SQUARE_MIN_SIZE));
        l_BotRightPos.setX(qMax(p_Pos.x(), l_TopLeftPos.x() + SQUARE_MIN_SIZE));
        break;
    }
    case eConnectionDirection_BotLeft:
    {
        l_BotRightPos.setY(qMax(p_Pos.y(), l_TopLeftPos.y() + SQUARE_MIN_SIZE));
        l_TopLeftPos.setX(qMin(p_Pos.x(), l_BotRightPos.x() - SQUARE_MIN_SIZE));
        break;
    }
    case eConnectionDirection_BotRight:
    {
        l_BotRightPos.setX(qMax(p_Pos.x(), l_TopLeftPos.x() + SQUARE_MIN_SIZE));
        l_BotRightPos.setY(qMax(p_Pos.y(), l_TopLeftPos.y() + SQUARE_MIN_SIZE));
        break;
    }
    default:
    {
        break;
    }
    }
    this->setWidth(l_BotRightPos.x() - l_TopLeftPos.x());
    this->setHeight(l_BotRightPos.y() - l_TopLeftPos.y());

    QPoint l_Pos((l_BotRightPos.x() + l_TopLeftPos.x()) / 2,
                 (l_BotRightPos.y() + l_TopLeftPos.y()) / 2);
    this->setPos(l_Pos, true);
    this->refreshDisplay();
}

void I_SquarishGraphicsItem::resizeToContain(QRect p_Rect)
{
    const QRect l_Before = this->getCollisionRectangle();
    // Only grows, and only on the sides which need it
    const QRect l_After = l_Before.united(p_Rect.adjusted(-SQUARE_CLEARANCE, -SQUARE_CLEARANCE,
                                                          SQUARE_CLEARANCE, SQUARE_CLEARANCE));

    if( l_After != l_Before )
    {
        this->setWidth(l_After.width());
        this->setHeight(l_After.height());
        // The content is already at the right place
        this->setPosWithoutChildren(QPoint(l_After.left() + (m_Model->m_Width/2), l_After.top() + (m_Model->m_Height/2)));
    }

    this->refreshDisplay();
}

void I_SquarishGraphicsItem::resizeToFitContent()
{
    QRect l_Content;

    QList<I_Selectable*> l_Selectables = this->getAllSelectables();
    for( unsigned int i_sel = 0U; i_sel < l_Selectables.count(); i_sel++ )
    {
        l_Content = l_Content.united(l_Selectables[i_sel]->getCollisionRectangle());
    }

    if( !l_Content.isNull() )
    {
        this->resizeToContain(l_Content);
    }
}

void I_SquarishGraphicsItem::fromJson(const QJsonObject& p_Json)
{
    I_ContainerGraphicsItem::fromJson(p_Json);

    m_NameGraphicsItem->setPlainText(m_Model->m_Name);
    this->displayModelColor();
}

void I_SquarishGraphicsItem::setPlan(unsigned short p_Plan)
{
    I_GraphicsItem::setPlan(p_Plan);

    this->setZValue(DEFAULT_Z_DEPTH - p_Plan + 1U);
}
