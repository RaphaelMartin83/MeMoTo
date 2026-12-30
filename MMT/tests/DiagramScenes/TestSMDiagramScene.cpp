#include <TestSMDiagramScene.h>

#include <DiagramScenes/SMDiagramScene.h>
#include <GraphicsItems/StateGraphicsItem.h>
#include <ToolBoxScenes/SMToolBoxScene.h>

QTEST_MAIN(TestSMDiagramScene)

class ChangeCounter: public I_DiagramListener
{
public:
    virtual void diagramChanged() { m_count++; }
    virtual void diagramRestored() {}
    unsigned int m_count = 0U;
};

// The toolbox is only created for the first instance
static SMDiagramScene& diagram()
{
    static SMDiagramScene* ls_Diagram = new SMDiagramScene();
    return *ls_Diagram;
}

void TestSMDiagramScene::properties()
{
    QCOMPARE(diagram().getDiagramString(), QString("StateMachine"));
    QCOMPARE(diagram().getSerializableName(), QString("StateMachine"));
    QCOMPARE(diagram().getDiagramMaxWidth(), 100000U);
    QCOMPARE(diagram().getDiagramMaxHeight(), 100000U);
    QCOMPARE(diagram().sceneRect(), QRectF(0, 0, 100000, 100000));
}

void TestSMDiagramScene::toolBox()
{
    I_ToolBox* l_ToolBox = diagram().getToolBox();
    QVERIFY(nullptr != dynamic_cast<SMToolBoxScene*>(l_ToolBox));
    QCOMPARE(diagram().getToolBox(), l_ToolBox);

    SMDiagramScene l_Other;
    QVERIFY(nullptr != l_Other.getToolBox());
}

void TestSMDiagramScene::startPosition()
{
    SMDiagramScene l_Diagram;
    QCOMPARE(l_Diagram.getStartPosition(), QPoint(0, 0));

    // Middle of the content
    l_Diagram.addContainer(new StateGraphicsItem(QPoint(1000, 1000), 200, 200));
    l_Diagram.addContainer(new StateGraphicsItem(QPoint(2000, 3000), 200, 200));
    const QPoint l_Distance = l_Diagram.getStartPosition() - QPoint(1500, 2000);
    QVERIFY2(l_Distance.manhattanLength() < 20, qPrintable(QString::number(l_Distance.manhattanLength())));
    l_Diagram.clearAll();
}

void TestSMDiagramScene::roundTrip()
{
    // Uses every tool of the diagram, and loads the result
    ChangeCounter l_Listener;
    diagram().registerDiagramListener(&l_Listener);
    I_ToolBox* l_ToolBox = diagram().getToolBox();
    int l_x = 1000;
    for( int i_tool = 1; i_tool < l_ToolBox->getToolsQuantity(); i_tool++ )
    {
        if( !l_ToolBox->getToolsList()[i_tool]->createsConnectors() )
        {
            l_ToolBox->selectByID(i_tool);
            l_ToolBox->useTool(QPoint(l_x, 1000), Qt::LeftButton);
            l_x += 1000;
        }
    }
    const int l_itemsCount = diagram().getAllSelectables().count();
    const I_Selectable* l_First = diagram().getSelectable(QPoint(1000, 1000));
    const I_Selectable* l_Second = diagram().getSelectable(QPoint(2000, 1000));
    for( int i_tool = 1; i_tool < l_ToolBox->getToolsQuantity(); i_tool++ )
    {
        if( l_ToolBox->getToolsList()[i_tool]->createsConnectors() )
        {
            l_ToolBox->selectByID(i_tool);
            l_ToolBox->useTool(QPoint(l_First->getCollisionRectangle().right(), 1000), Qt::LeftButton);
            l_ToolBox->useTool(QPoint(l_Second->getCollisionRectangle().left(), 1000), Qt::RightButton);
        }
    }
    QCOMPARE(int(l_Listener.m_count), l_ToolBox->getToolsQuantity() - 1);
    QCOMPARE(int(diagram().getAllSelectables().count()), l_ToolBox->getToolsQuantity() - 1);
    QVERIFY(diagram().getAllSelectables().count() > l_itemsCount);

    const QJsonObject l_Json = diagram().toJson();
    diagram().clearAll();
    QVERIFY(diagram().toJson().isEmpty());
    diagram().fromJson(l_Json);
    QCOMPARE(diagram().toJson(), l_Json);
    diagram().clearAll();
}

void TestSMDiagramScene::mermaid()
{
    StateGraphicsItem* l_State = new StateGraphicsItem(QPoint(1000, 1000), 200, 200);
    l_State->setName("Idle");
    diagram().addContainer(l_State);

    const QString l_Mermaid = diagram().toMermaid();
    QVERIFY(l_Mermaid.startsWith("stateDiagram-v2\n"));
    QVERIFY(l_Mermaid.contains("state \"Idle\" as Idle\n"));
    diagram().clearAll();
}

void TestSMDiagramScene::fromMermaid()
{
    ChangeCounter l_Listener;
    diagram().registerDiagramListener(&l_Listener);
    QStringList l_Remarks;
    QVERIFY(!diagram().importMermaid("classDiagram\nclass A", l_Remarks));
    QVERIFY(diagram().getAllSelectables().isEmpty());

    QVERIFY(diagram().importMermaid("stateDiagram-v2\nA", l_Remarks));
    QCOMPARE(int(diagram().getAllSelectables().count()), 1);
    QCOMPARE(l_Listener.m_count, 1U);
    QVERIFY(diagram().toMermaid().contains("A"));
    diagram().clearAll();
}
