#include <TestJoinGraphicsItem.h>

#include <GraphicsItems/JoinGraphicsItem.h>

#include <tests/stubs/Selection.h>

QTEST_MAIN(TestJoinGraphicsItem)

void TestJoinGraphicsItem::init()
{
    JoinGraphicsItem l_Item(QPoint(1000, 1000));

    QCOMPARE(l_Item.getConnectableType(), QString("Join"));
    QCOMPARE(l_Item.getSelectableType(), QString("Joins"));
    QCOMPARE(l_Item.getSerializableName(), QString("Joins"));
    QCOMPARE(l_Item.getConnectableName(), "Join" + l_Item.getID().toString());
    QCOMPARE(l_Item.getCollisionRectangle(), QRect(920, 980, 160, 40));
    QCOMPARE(l_Item.getFocusPosition(), QPoint(1000, 1000));
    // Every 5 pixels, but not on the corners
    QCOMPARE(int(l_Item.getConnectableHandles().count()), 2*31 + 2*7);
    QVERIFY(l_Item.isItYou(QPoint(925, 985)));
    QVERIFY(!l_Item.isItYou(QPoint(1000, 960)));
}

void TestJoinGraphicsItem::fullSelection()
{
    JoinGraphicsItem l_Item(QPoint(1000, 1000));
    l_Item.select(QPoint(1010, 1000));
    QVERIFY(l_Item.isFullySelected());
    // Not the connections: there are too many of them
    QCOMPARE(visibleArrows(l_Item), 4);
    QCOMPARE(visibleConnections(l_Item), 0);
    l_Item.unselect();
    QVERIFY(!l_Item.isSelected());
    QCOMPARE(visibleArrows(l_Item), 0);
    QCOMPARE(visibleConnections(l_Item), 0);

    // Away from the item
    l_Item.select(QPoint(2000, 2000));
    QVERIFY(!l_Item.isSelected());
}

void TestJoinGraphicsItem::resize_data()
{
    QTest::addColumn<QPoint>("selected");
    QTest::addColumn<QPoint>("moveTo");
    QTest::addColumn<int>("arrows");
    QTest::addColumn<QRect>("area");
    // The opposite side does not move
    QTest::newRow("left") << QPoint(945, 1000) << QPoint(860, 1000) << 1 << QRect(860, 980, 220, 40);
    QTest::newRow("right") << QPoint(1055, 1000) << QPoint(1140, 1000) << 1 << QRect(920, 980, 220, 40);
    QTest::newRow("top") << QPoint(1000, 990) << QPoint(1000, 920) << 1 << QRect(920, 920, 160, 100);
    QTest::newRow("bottom") << QPoint(1000, 1010) << QPoint(1000, 1080) << 1 << QRect(920, 980, 160, 100);
    QTest::newRow("top left") << QPoint(925, 985) << QPoint(860, 920) << 2 << QRect(860, 920, 220, 100);
    QTest::newRow("top right") << QPoint(1075, 985) << QPoint(1140, 920) << 2 << QRect(920, 920, 220, 100);
    QTest::newRow("bottom left") << QPoint(925, 1015) << QPoint(860, 1080) << 2 << QRect(860, 980, 220, 100);
    QTest::newRow("bottom right") << QPoint(1075, 1015) << QPoint(1140, 1080) << 2 << QRect(920, 980, 220, 100);
    QTest::newRow("too small") << QPoint(1070, 1000) << QPoint(900, 1000) << 1 << QRect(920, 980, 40, 40);
    QTest::newRow("too small, corner") << QPoint(925, 985) << QPoint(2000, 2000) << 2 << QRect(1040, 980, 40, 40);
}
void TestJoinGraphicsItem::resize()
{
    QFETCH(QPoint, selected);
    QFETCH(QPoint, moveTo);
    QFETCH(int, arrows);
    QFETCH(QRect, area);
    JoinGraphicsItem l_Item(QPoint(1000, 1000));

    l_Item.select(selected);
    QVERIFY(l_Item.isSelected());
    QVERIFY(!l_Item.isFullySelected());
    QCOMPARE(visibleArrows(l_Item), arrows);
    l_Item.move(moveTo);
    QCOMPARE(visibleArrows(l_Item), arrows);
    QCOMPARE(visibleConnections(l_Item), 0);
    QCOMPARE(l_Item.getCollisionRectangle(), area);
}

void TestJoinGraphicsItem::translate()
{
    JoinGraphicsItem l_Item(QPoint(1000, 1000));
    l_Item.select();
    l_Item.move(QPoint(1200, 1300));
    QCOMPARE(l_Item.getCollisionRectangle(), QRect(1120, 1280, 160, 40));
}

void TestJoinGraphicsItem::search()
{
    JoinGraphicsItem l_Item(QPoint(1000, 1000));
    QCOMPARE(l_Item.getSearchFields(), QStringList("ID"));
    QCOMPARE(l_Item.getDataFromField("ID"), l_Item.getID().toString());
    QCOMPARE(l_Item.getDataFromField("Unknown"), QString());
}

void TestJoinGraphicsItem::json()
{
    JoinGraphicsItem l_Item(QPoint(1000, 1000));
    l_Item.setSize(QSize(200, 80));
    const QJsonObject l_Json = l_Item.toJson();

    JoinGraphicsItem l_Created(l_Json);
    JoinGraphicsItem l_Loaded(QPoint(0, 0));
    l_Loaded.fromJson(l_Json);
    for( const JoinGraphicsItem* i_item: {&l_Created, &l_Loaded} )
    {
        QCOMPARE(i_item->toJson(), l_Json);
        QCOMPARE(i_item->getCollisionRectangle(), QRect(900, 960, 200, 80));
        QCOMPARE(int(i_item->getConnectableHandles().count()), 2*39 + 2*15);
    }
}
