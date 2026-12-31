#include <TestForkGraphicsItem.h>

#include <GraphicsItems/ForkGraphicsItem.h>

#include <tests/stubs/Selection.h>

QTEST_MAIN(TestForkGraphicsItem)

void TestForkGraphicsItem::init()
{
    ForkGraphicsItem l_Item(QPoint(1000, 1000));

    QCOMPARE(l_Item.getConnectableType(), QString("Fork"));
    QCOMPARE(l_Item.getSelectableType(), QString("Forks"));
    QCOMPARE(l_Item.getSerializableName(), QString("Forks"));
    QCOMPARE(l_Item.getConnectableName(), "Fork" + l_Item.getID().toString());
    QCOMPARE(l_Item.getCollisionRectangle(), QRect(920, 980, 160, 40));
    QCOMPARE(l_Item.getFocusPosition(), QPoint(1000, 1000));
    // Every 5 pixels, but not on the corners
    QCOMPARE(int(l_Item.getConnectableHandles().count()), 2*31 + 2*7);
    QVERIFY(l_Item.isItYou(QPoint(925, 985)));
    QVERIFY(!l_Item.isItYou(QPoint(1000, 960)));
}

void TestForkGraphicsItem::fullSelection()
{
    ForkGraphicsItem l_Item(QPoint(1000, 1000));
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

void TestForkGraphicsItem::resize_data()
{
    QTest::addColumn<QPoint>("handle");
    QTest::addColumn<QPoint>("moveTo");
    QTest::addColumn<QRect>("area");
    QTest::newRow("left") << QPoint(920, 1000) << QPoint(860, 1000) << QRect(860, 980, 280, 40);
    QTest::newRow("right") << QPoint(1080, 1000) << QPoint(1140, 1000) << QRect(860, 980, 280, 40);
    QTest::newRow("top") << QPoint(1000, 980) << QPoint(1000, 920) << QRect(920, 920, 160, 160);
    QTest::newRow("bottom") << QPoint(1000, 1020) << QPoint(1000, 1080) << QRect(920, 920, 160, 160);
    // Not smaller than the grid
    QTest::newRow("too small") << QPoint(1080, 1000) << QPoint(900, 1000) << QRect(980, 980, 40, 40);
}
void TestForkGraphicsItem::resize()
{
    QFETCH(QPoint, handle);
    QFETCH(QPoint, moveTo);
    QFETCH(QRect, area);
    ForkGraphicsItem l_Item(QPoint(1000, 1000));

    l_Item.select(handle);
    QVERIFY(l_Item.isSelected());
    QVERIFY(!l_Item.isFullySelected());
    QCOMPARE(visibleArrows(l_Item), 1);
    l_Item.move(moveTo);
    QCOMPARE(visibleArrows(l_Item), 1);
    QCOMPARE(visibleConnections(l_Item), 0);
    QCOMPARE(l_Item.getCollisionRectangle(), area);
}

void TestForkGraphicsItem::translate()
{
    ForkGraphicsItem l_Item(QPoint(1000, 1000));
    l_Item.select();
    l_Item.move(QPoint(1200, 1300));
    QCOMPARE(l_Item.getCollisionRectangle(), QRect(1120, 1280, 160, 40));
}

void TestForkGraphicsItem::search()
{
    ForkGraphicsItem l_Item(QPoint(1000, 1000));
    QCOMPARE(l_Item.getSearchFields(), QStringList("ID"));
    QCOMPARE(l_Item.getDataFromField("ID"), l_Item.getID().toString());
    QCOMPARE(l_Item.getDataFromField("Unknown"), QString());
}

void TestForkGraphicsItem::json()
{
    ForkGraphicsItem l_Item(QPoint(1000, 1000));
    l_Item.setSize(QSize(200, 80));
    const QJsonObject l_Json = l_Item.toJson();

    ForkGraphicsItem l_Created(l_Json);
    ForkGraphicsItem l_Loaded(QPoint(0, 0));
    l_Loaded.fromJson(l_Json);
    for( const ForkGraphicsItem* i_item: {&l_Created, &l_Loaded} )
    {
        QCOMPARE(i_item->toJson(), l_Json);
        QCOMPARE(i_item->getCollisionRectangle(), QRect(900, 960, 200, 80));
        QCOMPARE(int(i_item->getConnectableHandles().count()), 2*39 + 2*15);
    }
}
