#include <QBrush>
#include <QGraphicsTextItem>
#include <QPen>
#include <QtMath>

#include <ConfigurationContexts/RelationConfiguration.h>
#include <GraphicsItems/I_RelationGraphicsItem.h>

static const int TIP_WIDTH = 10; // On each side of the line
static const int ARROW_LENGTH = 10;
static const int TRIANGLE_LENGTH = 18;
static const int DIAMOND_LENGTH = 20;
static const int CIRCLE_LENGTH = 16;

static const int TIP_THICKNESS = 2;

// Distances between a cardinality and the item or the line
static const int CARDINALITY_FROM_LINE = 4;
static const int CARDINALITY_FROM_ITEM = 20;

// The line shall not be visible through the tip
static int getReduction(eRelationTip p_Tip)
{
    switch( p_Tip )
    {
    case eRelationTip_Arrow:
        return 3;
    case eRelationTip_Triangle:
        return TRIANGLE_LENGTH;
    case eRelationTip_FilledDiamond:
    case eRelationTip_EmptyDiamond:
        return DIAMOND_LENGTH;
    case eRelationTip_Circle:
        return CIRCLE_LENGTH;
    default:
        return 2;
    }
}

I_RelationGraphicsItem::I_RelationGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container,
            RelationModel* p_Model,
            const RelationStyle& p_Style):
    I_ConfigurableConnectorGraphicsItem(p_ConnectFrom, p_ConnectTo, p_fromPoint, p_toPoint, p_Container, p_Model)
  , m_Model(p_Model)
  , m_Style()
  , m_Decorations()
{
    I_RelationGraphicsItem::setStyle(p_Style);
}

I_RelationGraphicsItem::I_RelationGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container,
            const QList<QPoint>& p_ForcedPath,
            RelationModel* p_Model,
            const RelationStyle& p_Style):
    I_ConfigurableConnectorGraphicsItem(p_ConnectFrom, p_ConnectTo, p_fromPoint, p_toPoint, p_Container, p_ForcedPath, p_Model)
  , m_Model(p_Model)
  , m_Style()
  , m_Decorations()
{
    I_RelationGraphicsItem::setStyle(p_Style);
}

I_RelationGraphicsItem::I_RelationGraphicsItem(
            const QJsonObject& p_JsonObject,
            I_ConnectableContainer* p_Container,
            RelationModel* p_Model,
            const RelationStyle& p_Style):
    I_ConfigurableConnectorGraphicsItem(p_JsonObject, p_Container, p_Model)
  , m_Model(p_Model)
  , m_Style()
  , m_Decorations()
{
    I_RelationGraphicsItem::setStyle(p_Style);
}

void I_RelationGraphicsItem::setStyle(const RelationStyle& p_Style)
{
    m_Style = p_Style;
    this->setStartReduction(getReduction(m_Style.m_FromTip));
    this->setEndReduction(getReduction(m_Style.m_ToTip));

    I_RelationGraphicsItem::refreshDisplay();
}

void I_RelationGraphicsItem::setText(const QString& p_Text)
{
    m_Model->setText(p_Text);
    this->refreshDisplay();
}
QString I_RelationGraphicsItem::getText() const
{
    return m_Model->getText();
}
void I_RelationGraphicsItem::setCardinalities(const QString& p_From, const QString& p_To)
{
    m_Model->m_FromCardinality = p_From;
    m_Model->m_ToCardinality = p_To;
    this->refreshDisplay();
}
const QString& I_RelationGraphicsItem::getFromCardinality() const
{
    return m_Model->m_FromCardinality;
}
const QString& I_RelationGraphicsItem::getToCardinality() const
{
    return m_Model->m_ToCardinality;
}

// I_Selectable
QStringList I_RelationGraphicsItem::getSearchFields() const
{
    return QStringList() << "ID" << "Text";
}
QString I_RelationGraphicsItem::getDataFromField(const QString& p_FieldName) const
{
    QString l_Ret;

    if( "ID" == p_FieldName )
    {
        l_Ret = this->getID().toString();
    }
    else if( "Text" == p_FieldName )
    {
        l_Ret = this->getText();
    }

    return l_Ret;
}

// I_Serializable
void I_RelationGraphicsItem::fromJson(const QJsonObject& p_Json)
{
    GraphicConnector::fromJson(p_Json);

    this->refreshDisplay();
}

void I_RelationGraphicsItem::fillConfiguration(RelationConfiguration& p_rConfig)
{
    p_rConfig.registerDiagram(this->getDiagramContainer());
    p_rConfig.setListener(this->getSelectableType(), this->getID());

    p_rConfig.setAutoRoute(!this->getPathIsForced());
    p_rConfig.setText(this->getText());
    p_rConfig.setCardinalities(this->getFromCardinality(), this->getToCardinality());
}
void I_RelationGraphicsItem::readConfiguration(const RelationConfiguration& p_Config)
{
    this->setPathIsForced(!p_Config.getAutoRoute());
    this->setText(p_Config.getText());
    this->setCardinalities(p_Config.getFromCardinality(), p_Config.getToCardinality());
}

void I_RelationGraphicsItem::refreshDisplay()
{
    this->clear();

    GraphicConnector::refreshDisplay();

    if( m_Style.m_isDashed )
    {
        QPen l_LinesPen(Qt::DashLine);
        l_LinesPen.setWidth(this->getThickness());
        this->setLinesPen(l_LinesPen);
    }

    const QPoint l_From = this->getPath().first();
    const QPoint l_To = this->getPath().last();
    this->addTip(m_Style.m_FromTip, l_From, this->getFirstAngle());
    this->addTip(m_Style.m_ToTip, l_To, this->getLastLineAngle() + M_PI);

    const eConnectDirection l_FromDirection = this->getConnectFrom()->getConnectDirectionFromPos(l_From);
    this->addText(m_Model->getDisplayedText(), l_From, l_FromDirection, false);
    this->addText(m_Model->m_FromCardinality, l_From, l_FromDirection, true);
    this->addText(m_Model->m_ToCardinality, l_To, this->getConnectTo()->getConnectDirectionFromPos(l_To), true);
}

void I_RelationGraphicsItem::clear()
{
    GraphicConnector::clear();

    for( QGraphicsItem* i_decoration: m_Decorations )
    {
        this->removeFromGroup(i_decoration);
        delete i_decoration;
    }
    m_Decorations.clear();
}

void I_RelationGraphicsItem::addTip(eRelationTip p_Tip, const QPointF& p_End, qreal p_angle)
{
    // Point at the given distances of the end, along the line and next to it
    const auto getPoint = [&p_End, p_angle](qreal p_along, qreal p_aside)
    {
        return QPointF(p_End.x() + qCos(p_angle)*p_along + qCos(p_angle + M_PI/2.0)*p_aside,
                       p_End.y() - qSin(p_angle)*p_along - qSin(p_angle + M_PI/2.0)*p_aside);
    };

    QAbstractGraphicsShapeItem* l_Tip = nullptr;
    switch( p_Tip )
    {
    case eRelationTip_Arrow:
    {
        QPainterPath l_Arrow(getPoint(ARROW_LENGTH, TIP_WIDTH));
        l_Arrow.lineTo(p_End);
        l_Arrow.lineTo(getPoint(ARROW_LENGTH, -TIP_WIDTH));
        l_Tip = new QGraphicsPathItem(l_Arrow);
        l_Tip->setPen(QPen(Qt::black, this->getThickness()));
        break;
    }
    case eRelationTip_Triangle:
    {
        l_Tip = new QGraphicsPolygonItem(QPolygonF() << p_End << getPoint(TRIANGLE_LENGTH, TIP_WIDTH)
                                                     << getPoint(TRIANGLE_LENGTH, -TIP_WIDTH));
        l_Tip->setPen(QPen(Qt::black, TIP_THICKNESS));
        l_Tip->setBrush(Qt::white);
        break;
    }
    case eRelationTip_FilledDiamond:
    case eRelationTip_EmptyDiamond:
    {
        l_Tip = new QGraphicsPolygonItem(QPolygonF() << p_End << getPoint(DIAMOND_LENGTH/2, TIP_WIDTH)
                                                     << getPoint(DIAMOND_LENGTH, 0) << getPoint(DIAMOND_LENGTH/2, -TIP_WIDTH));
        l_Tip->setBrush((eRelationTip_FilledDiamond == p_Tip) ? Qt::black : Qt::white);
        break;
    }
    case eRelationTip_Circle:
    {
        const QPointF l_Radius(CIRCLE_LENGTH/2, CIRCLE_LENGTH/2);
        const QPointF l_Center = getPoint(CIRCLE_LENGTH/2, 0);
        l_Tip = new QGraphicsEllipseItem(QRectF(l_Center - l_Radius, l_Center + l_Radius));
        l_Tip->setPen(QPen(Qt::black, TIP_THICKNESS));
        l_Tip->setBrush(Qt::white);
        break;
    }
    default:
        return;
    }

    m_Decorations.append(l_Tip);
    this->addToGroup(l_Tip);
}

void I_RelationGraphicsItem::addText(const QString& p_Text, const QPoint& p_End, eConnectDirection p_Direction, bool p_isCardinality)
{
    if( p_Text.isEmpty() )
    {
        return;
    }

    QGraphicsTextItem* l_Text = new QGraphicsTextItem(p_Text);
    l_Text->setDefaultTextColor(Qt::darkGray);
    const int l_width = qCeil(l_Text->boundingRect().width());
    const int l_height = qCeil(l_Text->boundingRect().height());

    // The text is on the right of the line or under it, the cardinalities are on the other side
    QPoint l_Position = p_End;
    switch( p_Direction )
    {
    case eConnectionDirection_Top:
        l_Position += p_isCardinality ? QPoint(-l_width - TIP_WIDTH, -30) : QPoint(0, -30);
        break;
    case eConnectionDirection_Bottom:
        l_Position += p_isCardinality ? QPoint(-l_width - TIP_WIDTH, 0) : QPoint(0, 0);
        break;
    case eConnectionDirection_Left:
        l_Position += p_isCardinality ? QPoint(-l_width - CARDINALITY_FROM_ITEM, -l_height - CARDINALITY_FROM_LINE) : QPoint(-l_width, 0);
        break;
    case eConnectionDirection_Right:
        l_Position += p_isCardinality ? QPoint(CARDINALITY_FROM_ITEM, -l_height - CARDINALITY_FROM_LINE) : QPoint(0, 0);
        break;
    default:
        l_Position += p_isCardinality ? QPoint(0, -30) : QPoint(0, 0);
        break;
    }
    l_Text->setPos(l_Position);

    m_Decorations.append(l_Text);
    this->addToGroup(l_Text);
}
