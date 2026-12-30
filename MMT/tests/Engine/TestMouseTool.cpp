#include <TestMouseTool.h>

#include <QApplication>

#include <Engine/MouseTool.h>

#include <tests/stubs/Engine/FakeItems.h>

QTEST_MAIN(TestMouseTool)

struct Fixture
{
    Fixture():
        m_First(new FakeConnectable(QPoint(1000, 1000)))
      , m_Second(new FakeConnectable(QPoint(2000, 2000)))
      , m_Connector(QPoint())
    {
        m_Connector.m_needReroute = true;
        m_Target.addConnectable(m_First);
        m_Target.addConnectable(m_Second);
        m_Target.m_Connectors << &m_Connector;
    }
    MouseTool m_Tool;
    FakeToolListener m_Target;
    FakeConnectable* m_First;
    FakeConnectable* m_Second;
    FakeConnector m_Connector;
};

void TestMouseTool::properties()
{
    MouseTool l_Tool;
    QCOMPARE(l_Tool.getItemName(), QString("Mouse"));
    QVERIFY(!l_Tool.createsConnectors());
    QVERIFY(!l_Tool.createsContainers());

    // Creates nothing
    FakeToolListener l_Target;
    l_Tool.use(QJsonObject(), &l_Target);
    l_Tool.paste(QJsonObject(), QPoint(), &l_Target);
    QCOMPARE(l_Target.m_changedCount, 0U);
}

void TestMouseTool::leftClickSelects()
{
    Fixture f;
    f.m_Second->select();

    f.m_Tool.use(QPoint(1010, 1010), &f.m_Target, Qt::LeftButton);
    QCOMPARE(f.m_First->m_SelectedAt, QList<QPoint>() << QPoint(1010, 1010));
    QVERIFY(!f.m_Second->isSelected());

    // Nothing there
    f.m_Tool.use(QPoint(5000, 5000), &f.m_Target, Qt::LeftButton);
    QVERIFY(!f.m_First->isSelected());
    // Selecting is not a change
    QCOMPARE(f.m_Target.m_changedCount, 0U);
}

void TestMouseTool::leftClickWithControlAddsToSelection()
{
    Fixture f;
    f.m_Second->select();

    // The tool reads the state of the keyboard
    QWidget l_Widget;
    QTest::keyPress(&l_Widget, Qt::Key_Control, Qt::ControlModifier);
    f.m_Tool.use(QPoint(1000, 1000), &f.m_Target, Qt::LeftButton);
    QTest::keyRelease(&l_Widget, Qt::Key_Control, Qt::NoModifier);

    QVERIFY(f.m_First->isSelected());
    QVERIFY(f.m_Second->isSelected());
}

void TestMouseTool::rightClickMovesSelection()
{
    Fixture f;
    f.m_First->select();

    f.m_Tool.use(QPoint(1500, 1500), &f.m_Target, Qt::RightButton);

    QCOMPARE(f.m_First->m_MovedTo, QList<QPoint>() << QPoint(1500, 1500));
    QVERIFY(f.m_Second->m_MovedTo.isEmpty());
    QCOMPARE(f.m_Connector.m_rerouteCount, 1U);
    QCOMPARE(f.m_Target.m_changedCount, 1U);
}

void TestMouseTool::rightClickTranslatesMultipleSelection()
{
    Fixture f;
    f.m_First->select();
    f.m_Second->select();

    // Middle of the selection goes from 1500, 1500 to there
    f.m_Tool.use(QPoint(1600, 1400), &f.m_Target, Qt::RightButton);

    QCOMPARE(f.m_First->getPos(), QPoint(1100, 900));
    QCOMPARE(f.m_Second->getPos(), QPoint(2100, 1900));
    QVERIFY(f.m_Connector.m_rerouteCount > 0U);
    QCOMPARE(f.m_Target.m_changedCount, 1U);
}

void TestMouseTool::rightClickWithoutSelection()
{
    Fixture f;

    f.m_Tool.use(QPoint(1500, 1500), &f.m_Target, Qt::RightButton);
    f.m_Tool.use(QPoint(1500, 1500), &f.m_Target, Qt::MiddleButton);

    QCOMPARE(f.m_Target.m_changedCount, 0U);
}
