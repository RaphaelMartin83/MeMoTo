#include <TestDoubleArrowGraphicsItem.h>

#include <QPen>

#include <CommonGraphics/DoubleArrowGraphicsItem.h>

QTEST_MAIN(TestDoubleArrowGraphicsItem)

// First line is the main one, followed by the four sides of the tips
static QList<QLineF> lines(const DoubleArrowGraphicsItem& p_Item)
{
    QList<QLineF> l_Ret;
    for( QGraphicsItem* i_child: p_Item.childItems() )
    {
        l_Ret.append(static_cast<QGraphicsLineItem*>(i_child)->line());
    }
    return l_Ret;
}

static bool areAllOfColor(const DoubleArrowGraphicsItem& p_Item, const QColor& p_Color)
{
    for( QGraphicsItem* i_child: p_Item.childItems() )
    {
        if( p_Color != static_cast<QGraphicsLineItem*>(i_child)->pen().color() )
        {
            return false;
        }
    }
    return true;
}

static const QList<QLineF> s_Horizontal = QList<QLineF>()
    << QLineF(90, 200, 110, 200)
    << QLineF(90, 200, 93, 197) << QLineF(90, 200, 93, 203)
    << QLineF(110, 200, 107, 197) << QLineF(110, 200, 107, 203);

static const QList<QLineF> s_Vertical = QList<QLineF>()
    << QLineF(100, 190, 100, 210)
    << QLineF(100, 190, 97, 193) << QLineF(100, 190, 103, 193)
    << QLineF(100, 210, 97, 207) << QLineF(100, 210, 103, 207);

void TestDoubleArrowGraphicsItem::defaultValues()
{
    DoubleArrowGraphicsItem l_Item;

    QCOMPARE(lines(l_Item).count(), 5);
    QCOMPARE(lines(l_Item).first(), QLineF(-10, 0, 10, 0));
    QVERIFY(areAllOfColor(l_Item, Qt::black));
}

void TestDoubleArrowGraphicsItem::horizontal()
{
    DoubleArrowGraphicsItem l_Item(eArrowDirection_Horizontal, 20U, 6U, QPoint(100, 200), Qt::red);

    QCOMPARE(lines(l_Item), s_Horizontal);
    QVERIFY(areAllOfColor(l_Item, Qt::red));
}

void TestDoubleArrowGraphicsItem::vertical()
{
    DoubleArrowGraphicsItem l_Item(eArrowDirection_Vertical, 20U, 6U, QPoint(100, 200), Qt::red);

    QCOMPARE(lines(l_Item), s_Vertical);
}

void TestDoubleArrowGraphicsItem::setters()
{
    DoubleArrowGraphicsItem l_Item(eArrowDirection_Horizontal, 50U, 10U, QPoint(0, 0), Qt::black);

    l_Item.setDirection(eArrowDirection_Vertical);
    l_Item.setLength(20U);
    l_Item.setWidth(6U);
    l_Item.setPosition(QPoint(100, 200));
    l_Item.setColor(Qt::blue);

    QCOMPARE(lines(l_Item), s_Vertical);
    QVERIFY(areAllOfColor(l_Item, Qt::blue));
}
