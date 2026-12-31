#include <TestFinalStateGraphicsItem.h>

#include <GraphicsItems/FinalStateGraphicsItem.h>

QTEST_MAIN(TestFinalStateGraphicsItem)

static int selectedHandles(const FinalStateGraphicsItem& p_Item)
{
    int l_Ret = 0;
    for( I_ConnectionHandle* i_handle: p_Item.getConnectableHandles() )
    {
        l_Ret += static_cast<HandleGraphicsItem*>(i_handle)->isSelected() ? 1 : 0;
    }
    return l_Ret;
}

static QList<QRectF> discs(const FinalStateGraphicsItem& p_Item)
{
    QList<QRectF> l_Ret;
    for( const QGraphicsItem* i_child: p_Item.childItems() )
    {
        const QGraphicsEllipseItem* l_Disc = dynamic_cast<const QGraphicsEllipseItem*>(i_child);
        if( nullptr != l_Disc )
        {
            l_Ret.append(l_Disc->rect());
        }
    }
    return l_Ret;
}

void TestFinalStateGraphicsItem::init()
{
    FinalStateGraphicsItem l_Item(QPoint(1000, 1000));

    QCOMPARE(l_Item.getConnectableType(), QString("FinalState"));
    QCOMPARE(l_Item.getSelectableType(), QString("FinalStates"));
    QCOMPARE(l_Item.getSerializableName(), QString("FinalStates"));
    QCOMPARE(l_Item.getConnectableName(), "FinalState" + l_Item.getID().toString());
    QCOMPARE(l_Item.getCollisionRectangle(), QRect(960, 960, 80, 80));
    QCOMPARE(l_Item.getFocusPosition(), QPoint(1000, 1000));
    QCOMPARE(int(l_Item.getConnectableHandles().count()), 4);
    QVERIFY(!l_Item.isSelected());
    // It's a circle
    QVERIFY(l_Item.isItYou(QPoint(1000, 970)));
    QVERIFY(!l_Item.isItYou(QPoint(965, 965)));

    // With a disc into it
    QCOMPARE(discs(l_Item), QList<QRectF>() << QRectF(960, 960, 80, 80) << QRectF(976, 976, 48, 48));
}

void TestFinalStateGraphicsItem::fullSelection()
{
    FinalStateGraphicsItem l_Item(QPoint(1000, 1000));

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

void TestFinalStateGraphicsItem::resize_data()
{
    QTest::addColumn<QPoint>("handle");
    QTest::addColumn<QPoint>("moveTo");

    QTest::newRow("left") << QPoint(960, 1000) << QPoint(900, 1000);
    QTest::newRow("right") << QPoint(1040, 1000) << QPoint(1100, 1000);
    QTest::newRow("top") << QPoint(1000, 960) << QPoint(1000, 900);
    QTest::newRow("bottom") << QPoint(1000, 1040) << QPoint(1000, 1100);
}
void TestFinalStateGraphicsItem::resize()
{
    QFETCH(QPoint, handle);
    QFETCH(QPoint, moveTo);
    FinalStateGraphicsItem l_Item(QPoint(1000, 1000));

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

void TestFinalStateGraphicsItem::translate()
{
    FinalStateGraphicsItem l_Item(QPoint(1000, 1000));
    l_Item.select();
    l_Item.move(QPoint(1200, 1300));
    QCOMPARE(l_Item.getCollisionRectangle(), QRect(1160, 1260, 80, 80));

    // Nothing selected
    l_Item.unselect();
    l_Item.move(QPoint(2000, 2000));
    QCOMPARE(l_Item.getCollisionRectangle(), QRect(1160, 1260, 80, 80));
}

void TestFinalStateGraphicsItem::search()
{
    FinalStateGraphicsItem l_Item(QPoint(1000, 1000));
    QCOMPARE(l_Item.getSearchFields(), QStringList("ID"));
    QCOMPARE(l_Item.getDataFromField("ID"), l_Item.getID().toString());
    QCOMPARE(l_Item.getDataFromField("Unknown"), QString());
}

void TestFinalStateGraphicsItem::json()
{
    FinalStateGraphicsItem l_Item(QPoint(1000, 1000));
    l_Item.select(QPoint(960, 1000));
    l_Item.move(QPoint(900, 1000));
    const QJsonObject l_Json = l_Item.toJson();

    FinalStateGraphicsItem l_Created(l_Json);
    FinalStateGraphicsItem l_Loaded(QPoint(0, 0));
    l_Loaded.fromJson(l_Json);
    for( const FinalStateGraphicsItem* i_item: {&l_Created, &l_Loaded} )
    {
        QCOMPARE(i_item->toJson(), l_Json);
        QCOMPARE(i_item->getID(), l_Item.getID());
        QCOMPARE(i_item->getCollisionRectangle(), QRect(900, 900, 200, 200));
        QCOMPARE(discs(*i_item), QList<QRectF>() << QRectF(900, 900, 200, 200) << QRectF(940, 940, 120, 120));
    }
}
