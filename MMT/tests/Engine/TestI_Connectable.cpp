#include <TestI_Connectable.h>

#include <tests/stubs/Engine/FakeItems.h>

QTEST_MAIN(TestI_Connectable)

static const QPoint s_Pos(1000, 1000);

void TestI_Connectable::getConnectable()
{
    FakeConnectable l_Item(s_Pos);

    QVERIFY(l_Item.isConnectable());
    QCOMPARE(l_Item.getConnectable("Fake", l_Item.getID()), static_cast<const I_Connectable*>(&l_Item));
    QCOMPARE(l_Item.getConnectable("Other", l_Item.getID()), static_cast<const I_Connectable*>(nullptr));
    QCOMPARE(l_Item.getConnectable("Fake", QUuid::createUuid()), static_cast<const I_Connectable*>(nullptr));
}

void TestI_Connectable::connectDirection_data()
{
    QTest::addColumn<QPoint>("pos");
    QTest::addColumn<int>("expected");

    QTest::newRow("on handle") << QPoint(1100, 1000) << int(eConnectionDirection_Right);
    QTest::newRow("near handle") << QPoint(1000, 870) << int(eConnectionDirection_Top);
    QTest::newRow("closest of two") << QPoint(920, 940) << int(eConnectionDirection_TopLeft);
    QTest::newRow("too far") << QPoint(1000, 1000) << int(eConnectionDirection_None);
}
void TestI_Connectable::connectDirection()
{
    QFETCH(QPoint, pos);
    QFETCH(int, expected);
    FakeConnectable l_Item(s_Pos);

    QCOMPARE(int(l_Item.getConnectDirectionFromPos(pos)), expected);
}

// Several handles on the same side
class ManyHandles: public FakeConnectable
{
public:
    ManyHandles(): FakeConnectable(s_Pos)
    {
        m_Many << new HandleGraphicsItem(QPoint(900, 900), eConnectionDirection_Top)
               << new HandleGraphicsItem(QPoint(1000, 900), eConnectionDirection_Top)
               << new HandleGraphicsItem(QPoint(1100, 900), eConnectionDirection_Top)
               << new HandleGraphicsItem(QPoint(900, 1100), eConnectionDirection_Bottom)
               << new HandleGraphicsItem(QPoint(1000, 1100), eConnectionDirection_Bottom);
    }
    ~ManyHandles() { qDeleteAll(m_Many); }
    virtual QList<I_ConnectionHandle*> getConnectableHandles() const
    {
        return QList<I_ConnectionHandle*>(m_Many.begin(), m_Many.end());
    }
private:
    QList<HandleGraphicsItem*> m_Many;
};

void TestI_Connectable::connectionID()
{
    ManyHandles l_Item;

    // IDs restart for each direction
    QCOMPARE(l_Item.getConnectionIDFromPos(QPoint(900, 900)), ushort(0));
    QCOMPARE(l_Item.getConnectionIDFromPos(QPoint(1000, 900)), ushort(1));
    QCOMPARE(l_Item.getConnectionIDFromPos(QPoint(1100, 900)), ushort(2));
    QCOMPARE(l_Item.getConnectionIDFromPos(QPoint(900, 1100)), ushort(0));
    QCOMPARE(l_Item.getConnectionIDFromPos(QPoint(1000, 1100)), ushort(1));
    // Too far from anything
    QCOMPARE(l_Item.getConnectionIDFromPos(QPoint(1000, 1000)), ushort(0));
}

void TestI_Connectable::connectionPosition()
{
    ManyHandles l_Item;

    QCOMPARE(l_Item.getConnectionPosFromIDAndDirection(2U, eConnectionDirection_Top), QPoint(1100, 900));
    QCOMPARE(l_Item.getConnectionPosFromIDAndDirection(1U, eConnectionDirection_Bottom), QPoint(1000, 1100));
    // Unknown direction
    QCOMPARE(l_Item.getConnectionPosFromIDAndDirection(0U, eConnectionDirection_Left), QPoint());
}

void TestI_Connectable::wouldYouConnect()
{
    FakeConnectable l_Item(s_Pos);

    QVERIFY(l_Item.wouldYouConnect(QPoint(1100, 1000)));
    QVERIFY(l_Item.wouldYouConnect(QPoint(1140, 1000)));
    QVERIFY(!l_Item.wouldYouConnect(QPoint(1160, 1000)));
    QVERIFY(!l_Item.wouldYouConnect(s_Pos));
}

void TestI_Connectable::selectForConnection()
{
    FakeConnectable l_Item(s_Pos);
    const HandleGraphicsItem* l_Left = static_cast<HandleGraphicsItem*>(l_Item.getConnectableHandles()[0]);
    const HandleGraphicsItem* l_Right = static_cast<HandleGraphicsItem*>(l_Item.getConnectableHandles()[1]);

    QVERIFY(l_Item.selectForConnection(QPoint(890, 1000), eConnectionPoint_From));
    QVERIFY(l_Item.selectForConnection(QPoint(1110, 1000), eConnectionPoint_To));

    QCOMPARE(l_Item.getSelectedConnectionPositionFrom(), QPoint(900, 1000));
    QCOMPARE(l_Item.getSelectedConnectionPositionTo(), QPoint(1100, 1000));
    QVERIFY(l_Left->isVisible());
    QVERIFY(l_Right->isVisible());

    l_Item.unselectForConnection();
    QVERIFY(!l_Left->isVisible());
    QVERIFY(!l_Right->isVisible());
    QCOMPARE(l_Item.getSelectedConnectionPositionFrom(), QPoint(0, 0));
    QCOMPARE(l_Item.getSelectedConnectionPositionTo(), QPoint(0, 0));
}

void TestI_Connectable::selectFarFromHandles()
{
    FakeConnectable l_Item(s_Pos);

    QVERIFY(!l_Item.selectForConnection(s_Pos, eConnectionPoint_From));
    QVERIFY(!l_Item.selectForConnection(s_Pos, eConnectionPoint_To));
    QCOMPARE(l_Item.getSelectedConnectionPositionFrom(), QPoint(0, 0));
}
