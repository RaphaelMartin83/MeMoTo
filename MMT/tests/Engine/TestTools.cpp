#include <TestTools.h>

#include <QGraphicsSceneMouseEvent>

#include <Engine/ConnectableTool.h>
#include <Engine/ConnectorTool.h>
#include <Engine/ContainerTool.h>
#include <GraphicsItems/ChoiceGraphicsItem.h>
#include <GraphicsItems/StateGraphicsItem.h>
#include <GraphicsItems/TransitionGraphicsItem.h>
#include <ToolBoxScenes/SMToolBoxScene.h>

#include <tests/stubs/Engine/FakeDiagram.h>
#include <tests/stubs/Engine/FakeItems.h>

// Tests the templates creating items: ConnectableTool, ContainerTool and ConnectorTool

QTEST_MAIN(TestTools)

typedef FakeDiagram<SMToolBoxScene> Diagram;

// Two states, with handles every 5 pixels on their sides
struct ConnectorFixture
{
    ConnectorFixture():
        m_From(new StateGraphicsItem(QPoint(1000, 1000), 200, 200))
      , m_To(new StateGraphicsItem(QPoint(2000, 1000), 200, 200))
    {
        m_Diagram.addContainer(m_From);
        m_Diagram.addContainer(m_To);
    }
    TransitionGraphicsItem* transition(int p_Index = 0) const
    {
        return static_cast<TransitionGraphicsItem*>(m_Diagram.getAllConnectors()[p_Index]);
    }
    Diagram m_Diagram;
    StateGraphicsItem* m_From;
    StateGraphicsItem* m_To;
    ConnectorTool<TransitionGraphicsItem> m_Tool;
};

void TestTools::properties()
{
    ConnectableTool<ChoiceGraphicsItem> l_Connectable;
    QCOMPARE(l_Connectable.getItemName(), QString("Choices"));
    QVERIFY(!l_Connectable.createsConnectors());
    QVERIFY(!l_Connectable.createsContainers());

    ContainerTool<StateGraphicsItem> l_Container;
    QCOMPARE(l_Container.getItemName(), QString("States"));
    QVERIFY(!l_Container.createsConnectors());
    QVERIFY(l_Container.createsContainers());

    ConnectorTool<TransitionGraphicsItem> l_Connector;
    QCOMPARE(l_Connector.getItemName(), QString("Transitions"));
    QVERIFY(l_Connector.createsConnectors());
    QVERIFY(!l_Connector.createsContainers());
}

void TestTools::clickCreatesItem()
{
    Diagram l_Diagram;
    ConnectableTool<ChoiceGraphicsItem> l_Connectable;
    ContainerTool<StateGraphicsItem> l_Container;

    // Only with left button
    l_Connectable.use(QPoint(1000, 1000), &l_Diagram, Qt::RightButton);
    l_Container.use(QPoint(3000, 3000), &l_Diagram, Qt::RightButton);
    QVERIFY(l_Diagram.getAllSelectables().isEmpty());
    QCOMPARE(l_Diagram.m_changedCount, 0U);

    l_Connectable.use(QPoint(1000, 1000), &l_Diagram, Qt::LeftButton);
    l_Container.use(QPoint(3000, 3000), &l_Diagram, Qt::LeftButton);
    QCOMPARE(int(l_Diagram.getPureConnectables().count()), 1);
    QCOMPARE(l_Diagram.getPureConnectables()[0]->getPos(), QPoint(1000, 1000));
    QCOMPARE(l_Diagram.getPureConnectables()[0]->getDiagramContainer(), static_cast<I_DiagramContainer*>(&l_Diagram));
    QCOMPARE(int(l_Diagram.getPureContainers().count()), 1);
    QCOMPARE(l_Diagram.m_changedCount, 2U);
}

void TestTools::jsonCreatesItem()
{
    Diagram l_Diagram;
    ChoiceGraphicsItem l_Choice(QPoint(1000, 1000));
    StateGraphicsItem l_State(QPoint(3000, 3000));

    ConnectableTool<ChoiceGraphicsItem>().use(l_Choice.toJson(), &l_Diagram);
    ContainerTool<StateGraphicsItem>().use(l_State.toJson(), &l_Diagram);

    QCOMPARE(l_Diagram.getPureConnectables()[0]->getID(), l_Choice.getID());
    QCOMPARE(l_Diagram.getPureConnectables()[0]->getPos(), l_Choice.getPos());
    QCOMPARE(dynamic_cast<StateGraphicsItem*>(l_Diagram.getPureContainers()[0])->getID(), l_State.getID());
    // Loading is not a change
    QCOMPARE(l_Diagram.m_changedCount, 0U);
}

void TestTools::pasteCreatesItemAtCursor_data()
{
    QTest::addColumn<bool>("isContainer");
    QTest::newRow("connectable") << false;
    QTest::newRow("container") << true;
}
void TestTools::pasteCreatesItemAtCursor()
{
    QFETCH(bool, isContainer);
    Diagram l_Diagram;
    QGraphicsSceneMouseEvent l_Move(QEvent::GraphicsSceneMouseMove);
    l_Move.setScenePos(QPointF(5000, 5000));
    l_Diagram.mouseMoveEvent(&l_Move);

    ChoiceGraphicsItem l_Choice(QPoint(1100, 1000));
    StateGraphicsItem l_State(QPoint(1100, 1000));
    ConnectableTool<ChoiceGraphicsItem> l_ConnectableTool;
    ContainerTool<StateGraphicsItem> l_ContainerTool;
    I_Tool* l_Tool = isContainer ? static_cast<I_Tool*>(&l_ContainerTool) : &l_ConnectableTool;
    I_Selectable* l_Origin = isContainer ? static_cast<I_Selectable*>(&l_State) : &l_Choice;

    QUuid l_PastedID;
    QUuid l_NewID;
    l_Tool->paste(l_Origin->toJson(), QPoint(1000, 1000), &l_Diagram, &l_PastedID, &l_NewID);

    // Keeps its position relatively to the middle of the selection, with its own identity
    QCOMPARE(int(l_Diagram.getAllSelectables().count()), 1);
    I_Selectable* l_Pasted = l_Diagram.getAllSelectables()[0];
    QCOMPARE(l_Pasted->getPos(), QPoint(5100, 5000));
    QCOMPARE(l_PastedID, l_Origin->getID());
    QCOMPARE(l_NewID, l_Pasted->getID());
    QVERIFY(l_NewID != l_PastedID);
    QCOMPARE(l_Diagram.m_changedCount, 1U);

    // IDs are optional
    l_Tool->paste(l_Origin->toJson(), QPoint(4000, 1000), &l_Diagram);
    QCOMPARE(int(l_Diagram.getAllSelectables(true).count()), 2);
}

void TestTools::pasteNeedsDiagram()
{
    FakeToolListener l_NotADiagram;
    ChoiceGraphicsItem l_Choice(QPoint(1000, 1000));
    StateGraphicsItem l_State(QPoint(1000, 1000));

    ConnectableTool<ChoiceGraphicsItem>().paste(l_Choice.toJson(), QPoint(), &l_NotADiagram);
    ContainerTool<StateGraphicsItem>().paste(l_State.toJson(), QPoint(), &l_NotADiagram);

    QVERIFY(l_NotADiagram.getAllSelectables().isEmpty());
}

void TestTools::connectorAutoRoute()
{
    ConnectorFixture f;

    f.m_Tool.use(QPoint(1095, 1000), &f.m_Diagram, Qt::LeftButton);
    QCOMPARE(f.m_Diagram.getFromConnectable(), static_cast<const I_Connectable*>(f.m_From));
    f.m_Tool.use(QPoint(1905, 1000), &f.m_Diagram, Qt::RightButton);

    QCOMPARE(int(f.m_Diagram.getAllConnectors().count()), 1);
    QCOMPARE(f.transition()->getConnectFrom(), static_cast<const I_Connectable*>(f.m_From));
    QCOMPARE(f.transition()->getConnectTo(), static_cast<const I_Connectable*>(f.m_To));
    QVERIFY(!f.transition()->getPathIsForced());
    QCOMPARE(f.transition()->getPath(), QList<QPoint>() << QPoint(1100, 1000) << QPoint(1900, 1000));
    QCOMPARE(f.m_Diagram.m_changedCount, 1U);
    // Ready for the next one
    QCOMPARE(f.m_Diagram.getFromConnectable(), static_cast<const I_Connectable*>(nullptr));
}

void TestTools::connectorForcedPath()
{
    ConnectorFixture f;

    f.m_Tool.use(QPoint(1095, 1000), &f.m_Diagram, Qt::LeftButton);
    // Right click out of any connectable adds a point to the path
    f.m_Tool.use(QPoint(1400, 1400), &f.m_Diagram, Qt::RightButton);
    f.m_Tool.use(QPoint(1600, 1400), &f.m_Diagram, Qt::RightButton);
    f.m_Tool.use(QPoint(1905, 1000), &f.m_Diagram, Qt::RightButton);

    QVERIFY(f.transition()->getPathIsForced());
    QCOMPARE(f.transition()->getPath(), QList<QPoint>() << QPoint(1100, 1000) << QPoint(1400, 1400)
             << QPoint(1600, 1400) << QPoint(1900, 1000));

    // Previous path is forgotten
    f.m_Tool.use(QPoint(1095, 1000), &f.m_Diagram, Qt::LeftButton);
    f.m_Tool.use(QPoint(1905, 1000), &f.m_Diagram, Qt::RightButton);
    QVERIFY(!f.transition(1)->getPathIsForced());
}

void TestTools::connectorCancelled()
{
    ConnectorFixture f;

    // Right click without origin
    f.m_Tool.use(QPoint(1905, 1000), &f.m_Diagram, Qt::RightButton);
    QVERIFY(f.m_Diagram.getAllConnectors().isEmpty());

    // Changes the origin, then clicks out of everything
    f.m_Tool.use(QPoint(1095, 1000), &f.m_Diagram, Qt::LeftButton);
    f.m_Tool.use(QPoint(1905, 1000), &f.m_Diagram, Qt::LeftButton);
    QCOMPARE(f.m_Diagram.getFromConnectable(), static_cast<const I_Connectable*>(f.m_To));
    f.m_Tool.use(QPoint(5000, 5000), &f.m_Diagram, Qt::LeftButton);
    QCOMPARE(f.m_Diagram.getFromConnectable(), static_cast<const I_Connectable*>(nullptr));
    QCOMPARE(f.m_Diagram.m_changedCount, 0U);
}

void TestTools::connectorFromJson()
{
    ConnectorFixture f;
    f.m_Tool.use(QPoint(1095, 1000), &f.m_Diagram, Qt::LeftButton);
    f.m_Tool.use(QPoint(1905, 1000), &f.m_Diagram, Qt::RightButton);
    const QJsonObject l_Json = f.transition()->toJson();

    f.m_Tool.use(l_Json, &f.m_Diagram);
    QCOMPARE(f.transition(1)->getID(), f.transition()->getID());
    QCOMPARE(f.transition(1)->getPath(), f.transition()->getPath());
    QCOMPARE(f.m_Diagram.m_changedCount, 1U);

    f.m_Tool.paste(l_Json, QPoint(), &f.m_Diagram);
    QVERIFY(f.transition(2)->getID() != f.transition()->getID());
    QCOMPARE(f.transition(2)->getConnectTo(), static_cast<const I_Connectable*>(f.m_To));
    QCOMPARE(f.m_Diagram.m_changedCount, 2U);
}
