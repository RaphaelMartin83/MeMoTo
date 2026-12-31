#include <QGraphicsSceneMouseEvent>
#include <QGraphicsItem>

#include <Engine/MouseToolPolygon.h>
#include <Engine/ConnectableTool.h>
#include <Engine/ContainerTool.h>
#include <Engine/ConnectorTool.h>
#include <Engine/MouseTool.h>

#include <GraphicsItems/StateGraphicsItem.h>
#include <GraphicsItems/ChoiceGraphicsItem.h>
#include <GraphicsItems/TransitionGraphicsItem.h>
#include <GraphicsItems/EntryStateGraphicsItem.h>
#include <GraphicsItems/InitialStateGraphicsItem.h>
#include <GraphicsItems/FinalStateGraphicsItem.h>
#include <GraphicsItems/ForkGraphicsItem.h>
#include <GraphicsItems/JoinGraphicsItem.h>
#include <GraphicsItems/RegionGraphicsItem.h>
#include <GraphicsItems/NoteGraphicsItem.h>
#include <GraphicsItems/NoteLinkGraphicsItem.h>

#include "SMToolBoxScene.h"

static const unsigned short s_heightPerTool = 80U;
static const unsigned short s_sceneWidth = 100U;
static const unsigned short s_border = 10U;
static const unsigned short s_nbTools = 12U;

SMToolBoxScene::SMToolBoxScene():
    m_SelectionRect(nullptr)
  , m_ToolsList()
{
    // With some space above and below, so that the selection is visible around the first and the last tools
    this->setSceneRect(QRectF(0, -s_border, s_sceneWidth, s_heightPerTool*s_nbTools + 2*s_border));

    // Mouse tool
    m_ToolsList.append(new MouseTool());
    qreal size = 30;
    MouseToolPolygon* l_MouseTool = new MouseToolPolygon(size, s_sceneWidth, s_heightPerTool);
    this->addPolygon(*l_MouseTool);

    // State tool
    m_ToolsList.append(new ContainerTool<StateGraphicsItem>());
    qreal w = 70;
    qreal h = 50;
    qreal dx = s_sceneWidth/2 - w/2;
    qreal dy = 2*s_heightPerTool - s_heightPerTool/2 - h/2;
    m_StateItem = this->addRect(QRectF(dx, dy, w, h));
    m_StateItem->setBrush(QColor("blanchedalmond"));

    // Choice tool
    m_ToolsList.append(new ConnectableTool<ChoiceGraphicsItem>());
    w = 50;
    h = 60;
    dx = s_sceneWidth/2 - w/2;
    dy = 3*s_heightPerTool - s_heightPerTool/2 - h/2;
    QPolygonF l_poly;
    l_poly << QPointF(w/2 + dx, 0 + dy) << QPointF(0 + dx, h/2 + dy) << QPointF(w/2 + dx, h + dy) << QPointF(w + dx, h/2 + dy);
    m_choiceItem = this->addPolygon(l_poly);
    m_choiceItem->setBrush(Qt::green);

    // Transition tool
    m_ToolsList.append(new ConnectorTool<TransitionGraphicsItem>());
    qreal len = 70;
    qreal tipW = 20;
    qreal tipH = 40;
    dx = s_sceneWidth/2 - len/2;
    dy = 4*s_heightPerTool - s_heightPerTool/2;
    // The line
    m_transitionItemLine = this->addLine(QLineF(dx, dy, dx+len, dy));
    // The left arrow side
    m_transitionItemArrowLeft = this->addLine(QLine(dx + len, dy, dx + len - tipW, dy - tipH/2));
    m_transitionItemArrowRight = this->addLine(QLine(dx + len, dy, dx + len - tipW, dy + tipH/2));

    // Init tool
    m_ToolsList.append(new ConnectableTool<InitialStateGraphicsItem>());
    qreal diameter = 40;
    dx = s_sceneWidth/2 - diameter/2;
    dy = 5*s_heightPerTool - s_heightPerTool/2 - diameter/2;
    m_InitItem = this->addEllipse(QRect(dx, dy, diameter, diameter));
    m_InitItem->setBrush(Qt::blue);

    // Entry tool
    m_ToolsList.append(new ConnectableTool<EntryStateGraphicsItem>());
    diameter = 40;
    dx = s_sceneWidth/2 - diameter/2;
    dy = 6*s_heightPerTool - s_heightPerTool/2 - diameter/2;
    m_EntryPointItem = this->addEllipse(QRect(dx, dy, diameter, diameter));
    m_EntryPointItem->setBrush(Qt::green);

    // Final tool
    m_ToolsList.append(new ConnectableTool<FinalStateGraphicsItem>());
    dy = 7*s_heightPerTool - s_heightPerTool/2 - diameter/2;
    this->addEllipse(QRect(dx, dy, diameter, diameter))->setBrush(Qt::white);
    this->addEllipse(QRect(dx + diameter/5, dy + diameter/5, 3*diameter/5, 3*diameter/5))->setBrush(Qt::blue);

    // Fork and join tools: a bar, with two lines on the side which has several transitions
    m_ToolsList.append(new ConnectableTool<ForkGraphicsItem>());
    m_ToolsList.append(new ConnectableTool<JoinGraphicsItem>());
    w = 60;
    h = 10;
    dx = s_sceneWidth/2 - w/2;
    len = 20;
    for( int i_tool: {7, 8} )
    {
        const bool l_isFork = (7 == i_tool);
        dy = i_tool*s_heightPerTool + s_heightPerTool/2 - h/2;
        this->addRect(QRectF(dx, dy, w, h))->setBrush(Qt::black);
        const qreal l_severalY = l_isFork ? (dy + h) : (dy - len);
        const qreal l_oneY = l_isFork ? (dy - len) : (dy + h);
        this->addLine(QLineF(dx + 10, l_severalY, dx + 10, l_severalY + len));
        this->addLine(QLineF(dx + w - 10, l_severalY, dx + w - 10, l_severalY + len));
        this->addLine(QLineF(dx + w/2, l_oneY, dx + w/2, l_oneY + len));
    }

    // Region tool
    m_ToolsList.append(new ContainerTool<RegionGraphicsItem>());
    w = 70;
    h = 50;
    dx = s_sceneWidth/2 - w/2;
    dy = 10*s_heightPerTool - s_heightPerTool/2 - h/2;
    this->addRect(QRectF(dx, dy, w, h))->setPen(QPen(Qt::DashLine));

    // Note tools
    m_ToolsList.append(new ConnectableTool<NoteGraphicsItem>());
    dy = 11*s_heightPerTool - s_heightPerTool/2 - h/2;
    this->addPolygon(QPolygonF() << QPointF(dx, dy) << QPointF(dx + w - 15, dy) << QPointF(dx + w, dy + 15)
                                 << QPointF(dx + w, dy + h) << QPointF(dx, dy + h))->setBrush(QColor("lightyellow"));
    m_ToolsList.append(new ConnectorTool<NoteLinkGraphicsItem>());
    dy = 12*s_heightPerTool - s_heightPerTool/2;
    this->addLine(QLineF(dx, dy, dx + w, dy))->setPen(QPen(Qt::darkGray, 2, Qt::DotLine));

    SMToolBoxScene::selectByID(0U);
}

void SMToolBoxScene::mousePressEvent(QGraphicsSceneMouseEvent* p_Event)
{
    QPointF l_Pos = p_Event->scenePos();

    // X is not important here, only Y is.
    if( l_Pos.y() > (s_heightPerTool*s_nbTools) )
    {
        l_Pos.setY(s_heightPerTool*(s_nbTools-1U));
    }
    else if( l_Pos.y() < 0 )
    {
        l_Pos.setY(0);
    }
    l_Pos.setY(l_Pos.y() - qint16(l_Pos.y()) % s_heightPerTool);

    if( nullptr != m_SelectionRect)
    {
        m_SelectionRect->setRect(QRect(10, l_Pos.y(), 80, 80));
    }
    else
    {
        m_SelectionRect = this->addRect(QRectF(10, l_Pos.y(), 80, 80));
    }

    this->selectByID(static_cast<unsigned short>(
                static_cast<unsigned int>(l_Pos.y()) / s_heightPerTool));
}

unsigned short SMToolBoxScene::getToolsQuantity() const
{
    return m_ToolsList.count();
}
const QList<I_Tool*>& SMToolBoxScene::getToolsList() const
{
    return m_ToolsList;
}

void SMToolBoxScene::selectByID(unsigned short p_ID)
{
    I_ToolBox::selectByID(p_ID);

    // Graphics
    if( nullptr != m_SelectionRect)
    {
        m_SelectionRect->setRect(QRect(10, this->getCurrentToolID()*s_heightPerTool, 80, 80));
    }
    else
    {
        m_SelectionRect = this->addRect(QRectF(10, this->getCurrentToolID()*s_heightPerTool, 80, 80));
    }

}
