#include <TestHandleGraphicsItem.h>

#include <CommonGraphics/HandleGraphicsItem.h>

QTEST_MAIN(TestHandleGraphicsItem)

static const QGraphicsEllipseItem* circle(const HandleGraphicsItem& p_Handle)
{
    return static_cast<QGraphicsEllipseItem*>(p_Handle.childItems().first());
}

void TestHandleGraphicsItem::init()
{
    // Handles are not aligned on the grid
    HandleGraphicsItem l_Handle(QPoint(103, 207), eConnectionDirection_Left);

    QCOMPARE(l_Handle.getHandleCoordinates(), QPoint(103, 207));
    QCOMPARE(l_Handle.getFocusPosition(), QPoint(103, 207));
    QCOMPARE(l_Handle.getHandlePosition(), eConnectionDirection_Left);
    QCOMPARE(circle(l_Handle)->rect(), QRectF(98, 202, 10, 10));
    QVERIFY(!l_Handle.isVisible());
    QVERIFY(!l_Handle.isSelected());

    l_Handle.setHandlePosition(eConnectionDirection_Top);
    QCOMPARE(l_Handle.getHandlePosition(), eConnectionDirection_Top);
}

void TestHandleGraphicsItem::selection()
{
    HandleGraphicsItem l_Handle(QPoint(100, 100), eConnectionDirection_Left);
    HandleGraphicsItem l_AlwaysVisible(QPoint(100, 100), eConnectionDirection_Left, true);
    QVERIFY(l_AlwaysVisible.isVisible());

    l_Handle.select();
    QVERIFY(l_Handle.isVisible());
    QVERIFY(l_Handle.isSelected());
    QVERIFY(l_Handle.isFullySelected());
    QCOMPARE(circle(l_Handle)->brush().color(), QColor(Qt::red));

    l_Handle.unselect();
    QVERIFY(!l_Handle.isVisible());
    QVERIFY(!l_Handle.isSelected());
    QCOMPARE(circle(l_Handle)->brush().color(), QColor(Qt::black));

    l_AlwaysVisible.select(QPoint(100, 100));
    QVERIFY(l_AlwaysVisible.isSelected());
    l_AlwaysVisible.unselect();
    QVERIFY(l_AlwaysVisible.isVisible());
}

void TestHandleGraphicsItem::selectForConnection()
{
    HandleGraphicsItem l_Handle(QPoint(100, 100), eConnectionDirection_Left);

    // Bigger, but not a selection
    l_Handle.selectForConnection();
    QVERIFY(l_Handle.isVisible());
    QVERIFY(!l_Handle.isSelected());
    QCOMPARE(circle(l_Handle)->rect().width(), 15.0);
    QCOMPARE(circle(l_Handle)->brush().color(), QColor(Qt::magenta));

    l_Handle.unselect();
    QCOMPARE(circle(l_Handle)->rect().width(), 10.0);
}

void TestHandleGraphicsItem::isItYou()
{
    HandleGraphicsItem l_Handle(QPoint(100, 100), eConnectionDirection_Left);

    QVERIFY(l_Handle.isItYou(QPoint(100, 100)));
    QVERIFY(l_Handle.isItYou(QPoint(109, 91)));
    QVERIFY(!l_Handle.isItYou(QPoint(110, 100)));
    QVERIFY(!l_Handle.isItYou(QPoint(100, 90)));
}

void TestHandleGraphicsItem::move()
{
    HandleGraphicsItem l_Handle(QPoint(100, 100), eConnectionDirection_Left);
    l_Handle.move(QPoint(200, 300));
    QCOMPARE(l_Handle.getHandleCoordinates(), QPoint(200, 300));
}

void TestHandleGraphicsItem::notSearchable()
{
    HandleGraphicsItem l_Handle(QPoint(100, 100), eConnectionDirection_Left);
    QCOMPARE(l_Handle.getSelectableType(), QString());
    QVERIFY(l_Handle.getSearchFields().isEmpty());
    QCOMPARE(l_Handle.getDataFromField("Name"), QString());
}
