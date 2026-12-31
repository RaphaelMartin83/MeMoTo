#include <GraphicsItems/I_ShapeGraphicsItem.h>

I_ShapeGraphicsItem::I_ShapeGraphicsItem(const QPoint& p_Pos, QAbstractGraphicsShapeItem* p_Shape, ItemModel* p_Model):
    I_Connectable(p_Pos, p_Model)
  , m_isFullySelected(false)
  , m_SelectedHandlesDirection(eConnectionDirection_None)
  , m_Shape(p_Shape)
  , m_Handles()
{
    this->addToGroup(m_Shape);
}

I_ShapeGraphicsItem::I_ShapeGraphicsItem(const QJsonObject& p_JsonObject, QAbstractGraphicsShapeItem* p_Shape, ItemModel* p_Model):
    I_Connectable(p_JsonObject, p_Model)
  , m_isFullySelected(false)
  , m_SelectedHandlesDirection(eConnectionDirection_None)
  , m_Shape(p_Shape)
  , m_Handles()
{
    this->addToGroup(m_Shape);
}

I_ShapeGraphicsItem::~I_ShapeGraphicsItem()
{
    this->removeFromGroup(m_Shape);
    delete m_Shape;

    deleteHandles();
}

void I_ShapeGraphicsItem::refreshDisplay()
{
    this->updateShape();

    this->deleteHandles();
    this->setupHandles();
    this->setZValue(getDepthFromPlan(this->getPlan()));

    this->displaySelection();
}

QAbstractGraphicsShapeItem* I_ShapeGraphicsItem::getShape() const
{
    return m_Shape;
}
void I_ShapeGraphicsItem::addHandle(const QPoint& p_Position, eConnectDirection p_Side)
{
    m_Handles.append(new HandleGraphicsItem(p_Position, p_Side));
    this->addToGroup(m_Handles.last());
}

void I_ShapeGraphicsItem::fromJson(const QJsonObject& p_Json)
{
    I_Connectable::fromJson(p_Json);

    this->refreshDisplay();
}

void I_ShapeGraphicsItem::select()
{
    m_isFullySelected = true;
    m_SelectedHandlesDirection = eConnectionDirection_None;

    this->displaySelection();
}

void I_ShapeGraphicsItem::select(QPoint p_Pos)
{
    m_SelectedHandlesDirection = this->findSide(p_Pos);
    m_isFullySelected = (eConnectionDirection_None == m_SelectedHandlesDirection) && this->isItYou(p_Pos);

    this->displaySelection();
}
eConnectDirection I_ShapeGraphicsItem::findSide(const QPoint& p_Pos) const
{
    eConnectDirection l_Ret = eConnectionDirection_None;
    for( const HandleGraphicsItem* i_handle: m_Handles )
    {
        if( i_handle->isItYou(p_Pos) )
        {
            l_Ret = i_handle->getHandlePosition();
        }
    }
    return l_Ret;
}

void I_ShapeGraphicsItem::unselect()
{
    m_isFullySelected = false;
    m_SelectedHandlesDirection = eConnectionDirection_None;

    this->displaySelection();
}

void I_ShapeGraphicsItem::move(QPoint p_Pos)
{
    if( true == m_isFullySelected )
    {
        this->translateTo(p_Pos);
    }
    else
    {
        this->resizeTo(m_SelectedHandlesDirection, p_Pos);
    }
}

void I_ShapeGraphicsItem::translateTo(QPoint p_Pos)
{
    this->setPos(p_Pos);

    this->refreshDisplay();
}

bool I_ShapeGraphicsItem::isSideSelected(eConnectDirection p_Side) const
{
    return m_isFullySelected || (p_Side == m_SelectedHandlesDirection);
}
void I_ShapeGraphicsItem::displaySelection()
{
    for( HandleGraphicsItem* i_handle: m_Handles )
    {
        if( this->isSideSelected(i_handle->getHandlePosition()) )
        {
            i_handle->select();
        }
        else
        {
            i_handle->unselect();
        }
    }
}

void I_ShapeGraphicsItem::deleteHandles()
{
    for(unsigned int i_handles = 0U; i_handles < m_Handles.count(); i_handles++ )
    {
        this->removeFromGroup(m_Handles[i_handles]);
        delete m_Handles[i_handles];
    }
    m_Handles.clear();
}

QList<I_ConnectionHandle*> I_ShapeGraphicsItem::getConnectableHandles() const
{
    return QList<I_ConnectionHandle*>(m_Handles.begin(), m_Handles.end());
}

QString I_ShapeGraphicsItem::getConnectableName() const
{
    return this->getConnectableType() + this->getID().toString();
}

bool I_ShapeGraphicsItem::isItYou(QPoint p_Pos) const
{
    return m_Shape->contains(p_Pos);
}

bool I_ShapeGraphicsItem::isSelected() const
{
    return (isFullySelected() || (eConnectionDirection_None != m_SelectedHandlesDirection));
}

bool I_ShapeGraphicsItem::isFullySelected() const
{
    return m_isFullySelected;
}

QPoint I_ShapeGraphicsItem::getFocusPosition() const
{
    return this->getPos();
}

QString I_ShapeGraphicsItem::getSelectableType() const
{
    return this->getSerializableName();
}

QStringList I_ShapeGraphicsItem::getSearchFields() const
{
    return QStringList("ID");
}

QString I_ShapeGraphicsItem::getDataFromField(const QString& p_FieldName) const
{
    QString l_Ret;

    if( "ID" == p_FieldName )
    {
        return this->getID().toString();
    }

    return l_Ret;
}
