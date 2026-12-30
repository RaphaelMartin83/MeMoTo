#include <TestI_SquarishGraphicsItem.h>

#include <CommonGraphics/I_SquarishGraphicsItem.h>

#include <tests/stubs/Engine/FakeItems.h>

QTEST_MAIN(TestI_SquarishGraphicsItem)

class Square: public I_SquarishGraphicsItem
{
public:
    Square(): I_SquarishGraphicsItem(QPoint(1000, 1000), "Square", 200, 200) {}
    Square(const QJsonObject& p_Json): I_SquarishGraphicsItem(p_Json) {}

    virtual QString getSelectableType() const { return "Square"; }
    virtual QStringList getSearchFields() const { return QStringList(); }
    virtual QString getDataFromField(const QString&) const { return QString(); }
    virtual QString getConnectableType() const { return "Square"; }
    virtual QString getSerializableName() const { return "Squares"; }

    // Arrows are created in this order: left, right, top, bottom
    QString visibleArrows() const
    {
        static const QString s_Names = "LRTB";
        QString l_Ret;
        int l_current = 0;
        for( QGraphicsItem* i_child: this->childItems() )
        {
            if( nullptr != dynamic_cast<DoubleArrowGraphicsItem*>(i_child) )
            {
                if( i_child->isVisible() )
                {
                    l_Ret += s_Names[l_current];
                }
                l_current++;
            }
        }
        return l_Ret;
    }
};

void TestI_SquarishGraphicsItem::init()
{
    Square l_Square;

    QCOMPARE(l_Square.getName(), QString("Square"));
    QCOMPARE(l_Square.getConnectableName(), QString("Square"));
    QCOMPARE(l_Square.getWidth(), ushort(200));
    QCOMPARE(l_Square.getHeight(), ushort(200));
    QCOMPARE(l_Square.getCollisionRectangle(), QRect(900, 900, 200, 200));
    QCOMPARE(l_Square.getFocusPosition(), QPoint(1000, 1000));
    QVERIFY(!l_Square.isSelected());
    QCOMPARE(l_Square.visibleArrows(), QString());
}

static void addSides()
{
    QTest::addColumn<QPoint>("pos");
    QTest::addColumn<QString>("arrows");
    QTest::addColumn<QPoint>("moveTo");
    QTest::addColumn<QRect>("expected");

    QTest::newRow("left") << QPoint(910, 1000) << "L" << QPoint(860, 1000) << QRect(860, 900, 240, 200);
    QTest::newRow("right") << QPoint(1090, 1000) << "R" << QPoint(1140, 1000) << QRect(900, 900, 240, 200);
    QTest::newRow("top") << QPoint(1000, 910) << "T" << QPoint(1000, 860) << QRect(900, 860, 200, 240);
    QTest::newRow("bottom") << QPoint(1000, 1090) << "B" << QPoint(1000, 1140) << QRect(900, 900, 200, 240);
    QTest::newRow("top left") << QPoint(910, 910) << "LT" << QPoint(860, 860) << QRect(860, 860, 240, 240);
    QTest::newRow("top right") << QPoint(1090, 910) << "RT" << QPoint(1140, 860) << QRect(900, 860, 240, 240);
    QTest::newRow("bottom left") << QPoint(910, 1090) << "LB" << QPoint(860, 1140) << QRect(860, 900, 240, 240);
    QTest::newRow("bottom right") << QPoint(1090, 1090) << "RB" << QPoint(1140, 1140) << QRect(900, 900, 240, 240);
}

void TestI_SquarishGraphicsItem::select_data()
{
    addSides();
}
void TestI_SquarishGraphicsItem::select()
{
    QFETCH(QPoint, pos);
    QFETCH(QString, arrows);
    Square l_Square;

    l_Square.select(pos);
    QVERIFY(l_Square.isSelected());
    QVERIFY(!l_Square.isFullySelected());
    QCOMPARE(l_Square.visibleArrows(), arrows);

    l_Square.unselect();
    QVERIFY(!l_Square.isSelected());
    QCOMPARE(l_Square.visibleArrows(), QString());
}

void TestI_SquarishGraphicsItem::fullSelection()
{
    Square l_Square;

    l_Square.select(QPoint(1000, 1000));
    QVERIFY(l_Square.isFullySelected());
    QCOMPARE(l_Square.visibleArrows(), QString("LRTB"));
    l_Square.unselect();
    QVERIFY(!l_Square.isSelected());

    l_Square.select();
    QVERIFY(l_Square.isFullySelected());
    // Kept on refresh
    l_Square.refreshDisplay();
    QCOMPARE(l_Square.visibleArrows(), QString("LRTB"));
    l_Square.unselect();

    // Out of the item
    l_Square.select(QPoint(2000, 2000));
    QVERIFY(!l_Square.isSelected());
}

void TestI_SquarishGraphicsItem::translate()
{
    Square l_Square;
    l_Square.select();
    l_Square.move(QPoint(1498, 1302));
    QCOMPARE(l_Square.getPos(), QPoint(1500, 1300));
    QCOMPARE(l_Square.getCollisionRectangle(), QRect(1400, 1200, 200, 200));
}

void TestI_SquarishGraphicsItem::resize_data()
{
    addSides();
}
void TestI_SquarishGraphicsItem::resize()
{
    QFETCH(QPoint, pos);
    QFETCH(QString, arrows);
    QFETCH(QPoint, moveTo);
    QFETCH(QRect, expected);
    Square l_Square;

    l_Square.select(pos);
    l_Square.move(moveTo);

    QCOMPARE(l_Square.getCollisionRectangle(), expected);
    // Still selected
    QCOMPARE(l_Square.visibleArrows(), arrows);
}

void TestI_SquarishGraphicsItem::resizeTooSmall()
{
    // Right side dragged beyond the left one (far away: the closer, the bigger the item gets)
    Square l_Square;
    l_Square.select(QPoint(1090, 1000));
    l_Square.move(QPoint(-59100, 1000));

    QEXPECT_FAIL("", "Negative width is stored as unsigned, item becomes huge", Continue);
    QVERIFY(l_Square.getWidth() <= 200U);
}

void TestI_SquarishGraphicsItem::child()
{
    Square l_Square;
    FakeConnectable* l_Child = new FakeConnectable(QPoint(1000, 1000), 20);
    l_Square.addConnectable(l_Child);

    // The child is selected and moved instead of the container
    l_Square.select(QPoint(1000, 1000));
    QVERIFY(l_Child->isSelected());
    QVERIFY(!l_Square.isSelected());
    l_Square.move(QPoint(1060, 1060));
    QCOMPARE(l_Child->getPos(), QPoint(1060, 1060));
    QCOMPARE(l_Square.getPos(), QPoint(1000, 1000));

    l_Square.unselect();
    QVERIFY(!l_Child->isSelected());
}

void TestI_SquarishGraphicsItem::fitContent_data()
{
    QTest::addColumn<QPoint>("pos");
    QTest::addColumn<QByteArray>("knownBug");

    static const QByteArray s_NotCentered = "Size grows around the center: the item does not reach its content";
    static const QByteArray s_NoBug;
    QTest::newRow("center") << QPoint(1000, 1000) << s_NoBug;
    QTest::newRow("left") << QPoint(800, 1000) << s_NotCentered;
    QTest::newRow("right") << QPoint(1200, 1000) << s_NotCentered;
    QTest::newRow("top") << QPoint(1000, 800) << QByteArray("Grows its width instead of its height");
    QTest::newRow("bottom") << QPoint(1000, 1200) << s_NotCentered;
}
void TestI_SquarishGraphicsItem::fitContent()
{
    QFETCH(QPoint, pos);
    QFETCH(QByteArray, knownBug);
    Square l_Square;
    FakeConnectable* l_Child = new FakeConnectable(pos, 100);

    l_Square.addConnectable(l_Child);

    if( !knownBug.isEmpty() )
    {
        QEXPECT_FAIL("", knownBug.constData(), Continue);
    }
    QVERIFY(l_Square.getCollisionRectangle().contains(l_Child->getCollisionRectangle()));
    // In any case, never shrinks
    QVERIFY(l_Square.getWidth() >= 200U);
    QVERIFY(l_Square.getHeight() >= 200U);
}

void TestI_SquarishGraphicsItem::handles()
{
    Square l_Square;

    // Corners, plus one every 5 pixels on each side
    QCOMPARE(int(l_Square.getConnectableHandles().count()), 4 + 4*39);
    QCOMPARE(l_Square.getConnectDirectionFromPos(QPoint(900, 900)), eConnectionDirection_TopLeft);
    QCOMPARE(l_Square.getConnectDirectionFromPos(QPoint(1100, 900)), eConnectionDirection_TopRight);
    QCOMPARE(l_Square.getConnectDirectionFromPos(QPoint(900, 1100)), eConnectionDirection_BotLeft);
    QCOMPARE(l_Square.getConnectDirectionFromPos(QPoint(1100, 1100)), eConnectionDirection_BotRight);
    QCOMPARE(l_Square.getConnectDirectionFromPos(QPoint(900, 1000)), eConnectionDirection_Left);
    QCOMPARE(l_Square.getConnectDirectionFromPos(QPoint(1100, 1000)), eConnectionDirection_Right);
    QCOMPARE(l_Square.getConnectDirectionFromPos(QPoint(1000, 900)), eConnectionDirection_Top);
    QCOMPARE(l_Square.getConnectDirectionFromPos(QPoint(1000, 1100)), eConnectionDirection_Bottom);
}

void TestI_SquarishGraphicsItem::isItYou()
{
    Square l_Square;
    QVERIFY(l_Square.isItYou(QPoint(1000, 1000)));
    QVERIFY(l_Square.isItYou(QPoint(910, 1000)));
    QVERIFY(!l_Square.isItYou(QPoint(1200, 1000)));
}

void TestI_SquarishGraphicsItem::color()
{
    Square l_Square;
    l_Square.setColor(Qt::red);
    QCOMPARE(l_Square.getColor(), QColor(Qt::red));
    QCOMPARE(l_Square.getColorName().toLower(), QString("red"));
}

void TestI_SquarishGraphicsItem::json()
{
    Square l_Square;
    l_Square.setName("Renamed");
    l_Square.setWidth(300U);
    l_Square.setColor(Qt::red);
    const QJsonObject l_Json = l_Square.toJson();

    Square l_Created(l_Json);
    Square l_Loaded;
    l_Loaded.fromJson(l_Json);
    for( const Square* i_square: {&l_Created, &l_Loaded} )
    {
        QCOMPARE(i_square->getID(), l_Square.getID());
        QCOMPARE(i_square->getName(), QString("Renamed"));
        QCOMPARE(i_square->getCollisionRectangle(), QRect(850, 900, 300, 200));
        QCOMPARE(i_square->getColor(), QColor(Qt::red));
    }
}
