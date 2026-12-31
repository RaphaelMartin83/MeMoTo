#include <TestClassToolBoxScene.h>

#include <QGraphicsRectItem>
#include <QGraphicsSceneMouseEvent>

#include <ToolBoxScenes/ClassToolBoxScene.h>

#include <tests/stubs/Engine/FakeItems.h>

QTEST_MAIN(TestClassToolBoxScene)

// The frame around the selected tool is the last item added to the scene
static QRectF selection(const ClassToolBoxScene& p_ToolBox)
{
    return static_cast<QGraphicsRectItem*>(p_ToolBox.items(Qt::AscendingOrder).last())->rect();
}

void TestClassToolBoxScene::tools()
{
    ClassToolBoxScene l_ToolBox;

    QStringList l_Names;
    for( const I_Tool* i_tool: l_ToolBox.getToolsList() )
    {
        l_Names.append(i_tool->getItemName());
    }
    QCOMPARE(l_Names, QStringList() << "Mouse" << "Classes" << "ExternalClass" << "Generalizations"
             << "Compositions" << "Aggregations" << "Implementations"
             << "Associations" << "Namespaces" << "Notes" << "NoteLinks");
    QCOMPARE(l_ToolBox.getToolsQuantity(), ushort(11));
    QCOMPARE(l_ToolBox.getCurrentToolID(), ushort(0));
}

void TestClassToolBoxScene::drawing()
{
    // Every tool is drawn in its own area
    ClassToolBoxScene l_ToolBox;
    for( int i_tool = 0; i_tool < l_ToolBox.getToolsQuantity(); i_tool++ )
    {
        const QRectF l_Area(0, i_tool*80, 100, 80);
        int l_count = 0;
        for( const QGraphicsItem* i_item: l_ToolBox.items() )
        {
            // Tolerance for the width of the pens
            l_count += l_Area.adjusted(-1, -1, 1, 1).contains(i_item->sceneBoundingRect()) ? 1 : 0;
        }
        QVERIFY2(l_count > 0, qPrintable(QString("Tool %1 is not drawn").arg(i_tool)));
    }
}

void TestClassToolBoxScene::clickSelectsTool_data()
{
    QTest::addColumn<qreal>("y");
    QTest::addColumn<int>("expected");

    QTest::newRow("above") << -10.0 << 0;
    for( int i_tool = 0; i_tool < 11; i_tool++ )
    {
        QTest::addRow("tool %d", i_tool) << (i_tool + 0.5)*80 << i_tool;
    }
    QTest::newRow("below") << 11*80 + 10.0 << 10;
}
void TestClassToolBoxScene::clickSelectsTool()
{
    QFETCH(qreal, y);
    QFETCH(int, expected);
    FakeToolListener l_Listener;
    ClassToolBoxScene l_ToolBox;
    l_ToolBox.registerToolBoxListener(&l_Listener);

    QGraphicsSceneMouseEvent l_Event(QEvent::GraphicsSceneMousePress);
    l_Event.setScenePos(QPointF(50, y));
    l_ToolBox.mousePressEvent(&l_Event);

    QCOMPARE(int(l_ToolBox.getCurrentToolID()), expected);
    QCOMPARE(selection(l_ToolBox), QRectF(10, expected*80 + 0, 80, 80));
    QCOMPARE(l_Listener.m_toolChangedCount, (0 == expected) ? 0U : 1U);
}

void TestClassToolBoxScene::selectByID()
{
    ClassToolBoxScene l_ToolBox;
    l_ToolBox.selectByID(2U);
    QCOMPARE(l_ToolBox.getCurrentToolID(), ushort(2));
    QCOMPARE(selection(l_ToolBox), QRectF(10, 2*80 + 0, 80, 80));

    // Limited to the last tool
    l_ToolBox.selectByID(50U);
    QCOMPARE(int(l_ToolBox.getCurrentToolID()), 10);
    QCOMPARE(selection(l_ToolBox), QRectF(10, 10*80 + 0, 80, 80));
}
