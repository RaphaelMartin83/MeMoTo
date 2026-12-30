#include <QPen>
#include <QtMath>

#include <GraphicsItems/I_ArrowGraphicsItem.h>

static const int ARROW_START_REDUCTION = 2;

I_ArrowGraphicsItem::I_ArrowGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container,
            ConnectorModel* p_Model,
            Qt::PenStyle p_LineStyle):
    I_ConfigurableConnectorGraphicsItem(p_ConnectFrom, p_ConnectTo, p_fromPoint, p_toPoint, p_Container, p_Model)
  , m_LineStyle(p_LineStyle)
  , m_Arrow()
{
    this->setStartReduction(ARROW_START_REDUCTION);
    I_ArrowGraphicsItem::refreshDisplay();
}

I_ArrowGraphicsItem::I_ArrowGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container,
            const QList<QPoint>& p_ForcedPath,
            ConnectorModel* p_Model,
            Qt::PenStyle p_LineStyle):
    I_ConfigurableConnectorGraphicsItem(p_ConnectFrom, p_ConnectTo, p_fromPoint, p_toPoint, p_Container, p_ForcedPath, p_Model)
  , m_LineStyle(p_LineStyle)
  , m_Arrow()
{
    this->setStartReduction(ARROW_START_REDUCTION);
    I_ArrowGraphicsItem::refreshDisplay();
}

I_ArrowGraphicsItem::I_ArrowGraphicsItem(
            const QJsonObject& p_JsonObject,
            I_ConnectableContainer* p_Container,
            ConnectorModel* p_Model,
            Qt::PenStyle p_LineStyle):
    I_ConfigurableConnectorGraphicsItem(p_JsonObject, p_Container, p_Model)
  , m_LineStyle(p_LineStyle)
  , m_Arrow()
{
    this->setStartReduction(ARROW_START_REDUCTION);
    I_ArrowGraphicsItem::refreshDisplay();
}

// I_Selectable
QStringList I_ArrowGraphicsItem::getSearchFields() const
{
    return QStringList("ID");
}
QString I_ArrowGraphicsItem::getDataFromField(const QString& p_FieldName) const
{
    QString l_Ret;

    if( "ID" == p_FieldName )
    {
        l_Ret = this->getID().toString();
    }

    return l_Ret;
}

void I_ArrowGraphicsItem::refreshDisplay()
{
    this->clear();

    GraphicConnector::refreshDisplay();

    if( Qt::SolidLine != m_LineStyle )
    {
        QPen l_LinesPen(m_LineStyle);
        l_LinesPen.setWidth(this->getThickness());
        this->setLinesPen(l_LinesPen);
    }

    this->setupArrow();
}

void I_ArrowGraphicsItem::clear()
{
    GraphicConnector::clear();

    for( unsigned short i_arrow=0U; i_arrow < m_Arrow.count(); i_arrow++ )
    {
        this->removeFromGroup(m_Arrow[i_arrow]);
        delete m_Arrow[i_arrow];
    }
    m_Arrow.clear();
}

void I_ArrowGraphicsItem::setupArrow()
{
    static const unsigned short ARROW_WIDTH = 10U;
    static const unsigned short ARROW_DEPTH = 10U;
    static const unsigned short ARROW_THICKNESS = 4U;
    static const Qt::GlobalColor ARROW_COLOR = Qt::black;

    // The middle point is the point in the middle of the tip, only for computation ease
    qreal l_lastLineAngle = this->getLastLineAngle();
    QPointF l_MiddlePoint;
    l_MiddlePoint.setX(this->getPath().last().x() - (qCos(l_lastLineAngle)*ARROW_DEPTH));
    l_MiddlePoint.setY(this->getPath().last().y() + (qSin(l_lastLineAngle)*ARROW_DEPTH));

    QList<QPointF> l_Points;
    // 3 points are needed to define the arrow
    l_Points.append(this->getPath().last()); // first point is end of line
    qreal l_currentPointAngle = l_lastLineAngle + (M_PI/2.0);
    l_Points.append(QPointF(l_MiddlePoint.x() + qCos(l_currentPointAngle)*ARROW_WIDTH,
                    l_MiddlePoint.y() - qSin(l_currentPointAngle)*ARROW_WIDTH));
    l_currentPointAngle += (M_PI);
    l_Points.append(QPointF(l_MiddlePoint.x() + qCos(l_currentPointAngle)*ARROW_WIDTH,
                    l_MiddlePoint.y() - qSin(l_currentPointAngle)*ARROW_WIDTH));

    m_Arrow.append(new QGraphicsLineItem(QLineF(l_Points[0], l_Points[1])));
    m_Arrow.last()->setPen(QPen(ARROW_COLOR, ARROW_THICKNESS));
    this->addToGroup(m_Arrow.last());
    m_Arrow.append(new QGraphicsLineItem(QLineF(l_Points[0], l_Points[2])));
    m_Arrow.last()->setPen(QPen(ARROW_COLOR, ARROW_THICKNESS));
    this->addToGroup(m_Arrow.last());
}
