#include <TestEntryStateGraphicsItem.h>

#include <GraphicsItems/EntryStateGraphicsItem.h>

QTEST_MAIN(TestEntryStateGraphicsItem)

static int selectedHandles(const EntryStateGraphicsItem& p_Item)
{
    int l_Ret = 0;
    for( I_ConnectionHandle* i_handle: p_Item.getConnectableHandles() )
    {
        l_Ret += static_cast<HandleGraphicsItem*>(i_handle)->isSelected() ? 1 : 0;
    }
    return l_Ret;
}

void TestEntryStateGraphicsItem::init()
{
    EntryStateGraphicsItem l_Item(QPoint(1000, 1000));

    QCOMPARE(l_Item.getConnectableType(), QString("EntryState"));
    QCOMPARE(l_Item.getSelectableType(), QString("EntryStates"));
    QCOMPARE(l_Item.getSerializableName(), QString("EntryStates"));
    QCOMPARE(l_Item.getConnectableName(), "EntryState" + l_Item.getID().toString());
    QCOMPARE(l_Item.getCollisionRectangle(), QRect(960, 960, 80, 80));
    QCOMPARE(l_Item.getFocusPosition(), QPoint(1000, 1000));
    QCOMPARE(int(l_Item.getConnectableHandles().count()), 4);
    QVERIFY(!l_Item.isSelected());
    // It's a circle
    QVERIFY(l_Item.isItYou(QPoint(1000, 970)));
    QVERIFY(!l_Item.isItYou(QPoint(965, 965)));
}

void TestEntryStateGraphicsItem::fullSelection()
{
    EntryStateGraphicsItem l_Item(QPoint(1000, 1000));

    l_Item.select(QPoint(1010, 1010));
    QVERIFY(l_Item.isFullySelected());
    QCOMPARE(selectedHandles(l_Item), 4);
    // Kept on refresh
    l_Item.refreshDisplay();
    QCOMPARE(selectedHandles(l_Item), 4);

    l_Item.unselect();
    QVERIFY(!l_Item.isSelected());
    QCOMPARE(selectedHandles(l_Item), 0);

    l_Item.select();
    QVERIFY(l_Item.isFullySelected());
    QCOMPARE(selectedHandles(l_Item), 4);
    l_Item.unselect();

    // Away from the item
    l_Item.select(QPoint(2000, 2000));
    QVERIFY(!l_Item.isSelected());
}

void TestEntryStateGraphicsItem::resize_data()
{
    QTest::addColumn<QPoint>("handle");
    QTest::addColumn<QPoint>("moveTo");

    QTest::newRow("left") << QPoint(960, 1000) << QPoint(900, 1000);
    QTest::newRow("right") << QPoint(1040, 1000) << QPoint(1100, 1000);
    QTest::newRow("top") << QPoint(1000, 960) << QPoint(1000, 900);
    QTest::newRow("bottom") << QPoint(1000, 1040) << QPoint(1000, 1100);
}
void TestEntryStateGraphicsItem::resize()
{
    QFETCH(QPoint, handle);
    QFETCH(QPoint, moveTo);
    EntryStateGraphicsItem l_Item(QPoint(1000, 1000));

    l_Item.select(handle);
    QVERIFY(l_Item.isSelected());
    QVERIFY(!l_Item.isFullySelected());
    QCOMPARE(selectedHandles(l_Item), 1);

    l_Item.move(moveTo);
    QCOMPARE(l_Item.getCollisionRectangle(), QRect(900, 900, 200, 200));
    QCOMPARE(selectedHandles(l_Item), 1);

    // Not smaller than the default size, even beyond the opposite side
    l_Item.move(QPoint(1000, 1000));
    QCOMPARE(l_Item.getCollisionRectangle(), QRect(960, 960, 80, 80));
    l_Item.move(2*QPoint(1000, 1000) - moveTo);
    QCOMPARE(l_Item.getCollisionRectangle(), QRect(960, 960, 80, 80));
}

void TestEntryStateGraphicsItem::translate()
{
    EntryStateGraphicsItem l_Item(QPoint(1000, 1000));
    l_Item.select();
    l_Item.move(QPoint(1200, 1300));
    QCOMPARE(l_Item.getCollisionRectangle(), QRect(1160, 1260, 80, 80));

    // Nothing selected
    l_Item.unselect();
    l_Item.move(QPoint(2000, 2000));
    QCOMPARE(l_Item.getCollisionRectangle(), QRect(1160, 1260, 80, 80));
}

void TestEntryStateGraphicsItem::search()
{
    EntryStateGraphicsItem l_Item(QPoint(1000, 1000));
    QCOMPARE(l_Item.getSearchFields(), QStringList("ID"));
    QCOMPARE(l_Item.getDataFromField("ID"), l_Item.getID().toString());
    QCOMPARE(l_Item.getDataFromField("Unknown"), QString());
}

void TestEntryStateGraphicsItem::json()
{
    EntryStateGraphicsItem l_Item(QPoint(1000, 1000));
    l_Item.select(QPoint(960, 1000));
    l_Item.move(QPoint(900, 1000));
    QJsonObject l_Json = l_Item.toJson();
    // It can not be set from the interface, but it shall not be lost
    l_Json["Name"] = "Start";

    EntryStateGraphicsItem l_Created(l_Json);
    EntryStateGraphicsItem l_Loaded(QPoint(0, 0));
    l_Loaded.fromJson(l_Json);
    for( const EntryStateGraphicsItem* i_item: {&l_Created, &l_Loaded} )
    {
        QCOMPARE(i_item->toJson(), l_Json);
        QCOMPARE(i_item->getID(), l_Item.getID());
        QCOMPARE(i_item->getCollisionRectangle(), QRect(900, 900, 200, 200));
    }
}
