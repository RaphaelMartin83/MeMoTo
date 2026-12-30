#include <QBrush>
#include <QtMath>

#include <CommonGraphics/ConfigWidget.h>
#include <ConfigurationContexts/OwnershipConfiguration.h>
#include <GraphicsItems/I_OwnershipGraphicsItem.h>

static const int OWNERSHIP_START_REDUCTION = 20;
static const int OWNERSHIP_END_REDUCTION = 2;

I_OwnershipGraphicsItem::I_OwnershipGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container,
            OwnershipModel* p_Model,
            Qt::GlobalColor p_TipColor):
    I_ConfigurableConnectorGraphicsItem(p_ConnectFrom, p_ConnectTo, p_fromPoint, p_toPoint, p_Container, p_Model)
  , m_Model(p_Model)
  , m_TipColor(p_TipColor)
  , m_Text(nullptr)
  , m_LabelPosition()
  , m_Tip(nullptr)
{
    this->setStartReduction(OWNERSHIP_START_REDUCTION);
    this->setEndReduction(OWNERSHIP_END_REDUCTION);

    I_OwnershipGraphicsItem::refreshDisplay();
}

I_OwnershipGraphicsItem::I_OwnershipGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container,
            const QList<QPoint>& p_ForcedPath,
            OwnershipModel* p_Model,
            Qt::GlobalColor p_TipColor):
    I_ConfigurableConnectorGraphicsItem(p_ConnectFrom, p_ConnectTo, p_fromPoint, p_toPoint, p_Container, p_ForcedPath, p_Model)
  , m_Model(p_Model)
  , m_TipColor(p_TipColor)
  , m_Text(nullptr)
  , m_LabelPosition()
  , m_Tip(nullptr)
{
    this->setStartReduction(OWNERSHIP_START_REDUCTION);
    this->setEndReduction(OWNERSHIP_END_REDUCTION);

    I_OwnershipGraphicsItem::refreshDisplay();
}

I_OwnershipGraphicsItem::I_OwnershipGraphicsItem(
            const QJsonObject& p_JsonObject,
            I_ConnectableContainer* p_Container,
            OwnershipModel* p_Model,
            Qt::GlobalColor p_TipColor):
    I_ConfigurableConnectorGraphicsItem(p_JsonObject, p_Container, p_Model)
  , m_Model(p_Model)
  , m_TipColor(p_TipColor)
  , m_Text(nullptr)
  , m_LabelPosition()
  , m_Tip(nullptr)
{
    this->setStartReduction(OWNERSHIP_START_REDUCTION);
    this->setEndReduction(OWNERSHIP_END_REDUCTION);

    I_OwnershipGraphicsItem::refreshDisplay();
}

void I_OwnershipGraphicsItem::setAttributeNames(QList<QString> p_AttributeNames)
{
    m_Model->m_AttributeNames = p_AttributeNames;
    this->setupLabel();
}

const QList<QString>& I_OwnershipGraphicsItem::getAttributesNames() const
{
    return m_Model->m_AttributeNames;
}

// I_Selectable
QStringList I_OwnershipGraphicsItem::getSearchFields() const
{
    QStringList l_Ret;

    l_Ret.append("Attributes names");

    return l_Ret;
}
QString I_OwnershipGraphicsItem::getDataFromField(const QString& p_FieldName) const
{
    QString l_Ret;

    if( "Attributes names" == p_FieldName )
    {
        for( unsigned short i_attributes = 0U; i_attributes < m_Model->m_AttributeNames.count(); i_attributes++ )
        {
            l_Ret += m_Model->m_AttributeNames[i_attributes] + ';';
        }
    }

    return l_Ret;
}

// I_Configurable
void I_OwnershipGraphicsItem::openConfiguration()
{
    OwnershipConfiguration& l_Config = this->getConfig<OwnershipConfiguration>();
    l_Config.registerDiagram(this->getDiagramContainer());
    l_Config.setListener(this->getSelectableType(), this->getID());

    l_Config.setAttributes(m_Model->m_AttributeNames);
    l_Config.setAutoRoute(!this->getPathIsForced());

    ConfigWidget::open(&l_Config);
}
void I_OwnershipGraphicsItem::applyConfiguration()
{
    this->setAttributeNames(this->getConfig<OwnershipConfiguration>().getAttributes());
    this->setPathIsForced(!this->getConfig<OwnershipConfiguration>().getAutoRoute());

    this->configurationApplied();
}

// I_Serializable
void I_OwnershipGraphicsItem::fromJson(const QJsonObject& p_Json)
{
    GraphicConnector::fromJson(p_Json);

    this->refreshDisplay();
}

// Private methods
void I_OwnershipGraphicsItem::setupTip()
{
    static const unsigned short ARROW_DEPTH = 10U;
    static const unsigned short ARROW_WIDTH = 10U;

    // The middle point is the point in the middle of the tip, only for computation ease
    qreal l_firstLineAngle = this->getFirstAngle();
    QPointF l_MiddlePoint;
    l_MiddlePoint.setX(this->getPath().first().x() + (qCos(l_firstLineAngle)*ARROW_DEPTH));
    l_MiddlePoint.setY(this->getPath().first().y() - (qSin(l_firstLineAngle)*ARROW_DEPTH));

    QList<QPointF> l_Points;
    // The polynoma needs 4 points
    l_Points.append(this->getPath().first()); // first point is end of line
    qreal l_currentPointAngle = l_firstLineAngle + (M_PI/2.0);
    l_Points.append(QPointF(l_MiddlePoint.x() + qCos(l_currentPointAngle)*ARROW_WIDTH,
                    l_MiddlePoint.y() - qSin(l_currentPointAngle)*ARROW_WIDTH));
    l_currentPointAngle -= (M_PI / 2.0);
    l_Points.append(QPointF(l_MiddlePoint.x() + qCos(l_currentPointAngle)*ARROW_DEPTH,
                    l_MiddlePoint.y() - qSin(l_currentPointAngle)*ARROW_DEPTH));
    l_currentPointAngle -= (M_PI / 2.0);
    l_Points.append(QPointF(l_MiddlePoint.x() + qCos(l_currentPointAngle)*ARROW_WIDTH,
                    l_MiddlePoint.y() - qSin(l_currentPointAngle)*ARROW_WIDTH));

    QPolygonF l_polyCompose(l_Points);

    m_Tip = new QGraphicsPolygonItem(l_polyCompose);
    m_Tip->setBrush(m_TipColor);

    this->addToGroup(m_Tip);
}
void I_OwnershipGraphicsItem::setupLabel()
{
    if( nullptr == m_Text)
    {
        m_Text = new QGraphicsTextItem();
        this->addToGroup(m_Text);
    }

    if( m_Model->m_AttributeNames.count() != 0 )
    {
        if( m_Model->m_AttributeNames.count() > 1 )
        {
            m_Text->setPlainText(m_Model->m_AttributeNames[0] + ", ...");
        }
        else
        {
            m_Text->setPlainText(m_Model->m_AttributeNames[0]);
        }
        m_Text->setDefaultTextColor(Qt::GlobalColor::darkGray);
    }
    else
    {
        m_Text->setPlainText("");
    }

    switch(this->getConnectFrom()->getConnectDirectionFromPos(this->getPath()[0]))
    {
    case eConnectionDirection_Top:
    {
        m_LabelPosition.setX(this->getPath()[0].x());
        m_LabelPosition.setY(this->getPath()[0].y() - 30);
        break;
    }
    case eConnectionDirection_Bottom:
        m_LabelPosition = this->getPath()[0];
        break;
    case eConnectionDirection_Left:
    {
        m_LabelPosition.setX(this->getPath()[0].x() - m_Text->boundingRect().width());
        m_LabelPosition.setY(this->getPath()[0].y());
        break;
    }
    case eConnectionDirection_Right:
        m_LabelPosition = this->getPath()[0];
        break;
    default:
        m_LabelPosition = this->getPath()[0];
        break;
    }
    m_Text->setPos(m_LabelPosition);
}
void I_OwnershipGraphicsItem::refreshDisplay()
{
    this->clear();

    GraphicConnector::refreshDisplay();

    this->setupTip();
    this->setupLabel();
}
void I_OwnershipGraphicsItem::clear()
{
    GraphicConnector::clear();

    delete m_Tip;
    m_Tip = nullptr;
}
