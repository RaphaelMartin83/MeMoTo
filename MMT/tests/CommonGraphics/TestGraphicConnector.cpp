#include <TestGraphicConnector.h>

#include <CommonGraphics/GraphicConnector.h>

#include <tests/stubs/Engine/FakeItems.h>

QTEST_MAIN(TestGraphicConnector)

class PlainConnector: public GraphicConnector
{
public:
    using GraphicConnector::GraphicConnector;
    using GraphicConnector::getFirstAngle;
    using GraphicConnector::getLastLineAngle;
    using GraphicConnector::setLinesPen;
    using GraphicConnector::getThickness;

    virtual QString getSelectableType() const { return QString(); }
    virtual QStringList getSearchFields() const { return QStringList(); }
    virtual QString getDataFromField(const QString&) const { return QString(); }
    virtual QString getSerializableName() const { return "PlainConnectors"; }

    template <class ITEM> QList<ITEM*> children() const
    {
        QList<ITEM*> l_Ret;
        for( QGraphicsItem* i_child: this->childItems() )
        {
            if( nullptr != dynamic_cast<ITEM*>(i_child) )
            {
                l_Ret.append(dynamic_cast<ITEM*>(i_child));
            }
        }
        return l_Ret;
    }
};

// Path is (1100, 1000) (1500, 1000) (1500, 1400) (1900, 1400)
struct Fixture
{
    Fixture():
        m_From(new FakeConnectable(QPoint(1000, 1000)))
      , m_To(new FakeConnectable(QPoint(2000, 1400)))
      , m_Connector(m_From, m_To, QPoint(1100, 1000), QPoint(1900, 1400), &m_Container)
    {
        m_Container.addConnectable(m_From);
        m_Container.addConnectable(m_To);
    }
    FakeToolListener m_Container;
    FakeConnectable* m_From;
    FakeConnectable* m_To;
    PlainConnector m_Connector;
};

void TestGraphicConnector::selection_data()
{
    QTest::addColumn<QPoint>("pos");
    QTest::addColumn<bool>("selected");
    QTest::addColumn<bool>("fully");

    QTest::newRow("first handle") << QPoint(1105, 1000) << true << false;
    QTest::newRow("intermediate handle") << QPoint(1500, 1400) << true << false;
    QTest::newRow("last handle") << QPoint(1900, 1400) << true << false;
    QTest::newRow("line") << QPoint(1300, 1005) << true << true;
    QTest::newRow("away") << QPoint(1300, 1200) << false << false;
}
void TestGraphicConnector::selection()
{
    QFETCH(QPoint, pos);
    QFETCH(bool, selected);
    QFETCH(bool, fully);
    Fixture f;

    f.m_Connector.select(pos);
    QCOMPARE(f.m_Connector.isSelected(), selected);
    QCOMPARE(f.m_Connector.isFullySelected(), fully);

    int l_selectedHandles = 0;
    for( HandleGraphicsItem* i_handle: f.m_Connector.children<HandleGraphicsItem>() )
    {
        l_selectedHandles += i_handle->isSelected() ? 1 : 0;
    }
    QCOMPARE(l_selectedHandles, fully ? 4 : (selected ? 1 : 0));

    f.m_Connector.unselect();
    QVERIFY(!f.m_Connector.isSelected());
}

void TestGraphicConnector::moveFirstHandle()
{
    Fixture f;
    FakeConnectable* l_Other = new FakeConnectable(QPoint(1000, 3000));
    f.m_Container.addConnectable(l_Other);

    f.m_Connector.select(QPoint(1100, 1000));
    f.m_Connector.move(QPoint(1105, 3000));

    QCOMPARE(f.m_Connector.getConnectFrom(), static_cast<const I_Connectable*>(l_Other));
    QCOMPARE(f.m_Connector.getConnectTo(), static_cast<const I_Connectable*>(f.m_To));
    QCOMPARE(f.m_Connector.getPath().first(), QPoint(1100, 3000));
    QCOMPARE(f.m_Connector.getPath().last(), QPoint(1900, 1400));
    QVERIFY(!f.m_Connector.isSelected());
}

void TestGraphicConnector::moveLastHandle()
{
    // To another side of the same item
    Fixture f;

    f.m_Connector.select(QPoint(1900, 1400));
    f.m_Connector.move(QPoint(2000, 1290));

    QCOMPARE(f.m_Connector.getConnectTo(), static_cast<const I_Connectable*>(f.m_To));
    QCOMPARE(f.m_Connector.getConnectionToDirection(), eConnectionDirection_Top);
    QCOMPARE(f.m_Connector.getPath().last(), QPoint(2000, 1300));
}

void TestGraphicConnector::moveIntermediateHandle()
{
    Fixture f;

    f.m_Connector.select(QPoint(1500, 1000));
    f.m_Connector.move(QPoint(1600, 1100));

    QVERIFY(f.m_Connector.getPathIsForced());
    QCOMPARE(f.m_Connector.getPath()[1], QPoint(1600, 1100));
    QVERIFY(!f.m_Connector.isSelected());
}

void TestGraphicConnector::moveNowhere()
{
    Fixture f;
    const QList<QPoint> l_Path = f.m_Connector.getPath();

    // Ends stay connected
    f.m_Connector.select(l_Path.first());
    f.m_Connector.move(QPoint(5000, 5000));
    f.m_Connector.select(l_Path.last());
    f.m_Connector.move(QPoint(5000, 5000));
    // A whole connector does not move by itself
    f.m_Connector.select();
    f.m_Connector.move(QPoint(5000, 5000));

    QCOMPARE(f.m_Connector.getPath(), l_Path);
    QVERIFY(!f.m_Connector.getPathIsForced());
}

void TestGraphicConnector::isItYou()
{
    Fixture f;
    QVERIFY(f.m_Connector.isItYou(QPoint(1100, 1000)));
    QVERIFY(f.m_Connector.isItYou(QPoint(1300, 1006)));
    QVERIFY(f.m_Connector.isItYou(QPoint(1505, 1200)));
    QVERIFY(!f.m_Connector.isItYou(QPoint(1300, 1020)));
}

void TestGraphicConnector::curved()
{
    Fixture f;
    QVERIFY(!f.m_Connector.isCurved());
    QCOMPARE(int(f.m_Connector.children<QGraphicsLineItem>().count()), 3);
    QCOMPARE(f.m_Connector.getFirstAngle(), 0.0);
    QCOMPARE(f.m_Connector.getLastLineAngle(), 0.0);

    f.m_Connector.setCurved(true);
    QVERIFY(f.m_Connector.isCurved());
    QCOMPARE(int(f.m_Connector.children<GraphicsBezierCurve>().count()), 1);
    QCOMPARE(int(f.m_Connector.children<QGraphicsLineItem>().count()), 0);
    QCOMPARE(f.m_Connector.getClearanceFromConnectables(), 150);
    QCOMPARE(f.m_Connector.getFirstAngle(), 0.0);
    QCOMPARE(f.m_Connector.getLastLineAngle(), 0.0);
    QVERIFY(!f.m_Connector.isItYou(QPoint(1500, 900)));
    // The curve goes through (1337, 1062), and is selectable 8 pixels around
    QEXPECT_FAIL("", "The shape of a curve is the area between its ends, not its line", Continue);
    QVERIFY(f.m_Connector.isItYou(QPoint(1337, 1057)));

    f.m_Connector.setCurved(false);
    QCOMPARE(int(f.m_Connector.children<QGraphicsLineItem>().count()), 3);
    QCOMPARE(f.m_Connector.getClearanceFromConnectables(), 50);
}

void TestGraphicConnector::reductions()
{
    // Lets some space for the tips
    Fixture f;
    f.m_Connector.setStartReduction(20);
    f.m_Connector.setEndReduction(10);
    f.m_Connector.reroute();

    const QList<QGraphicsLineItem*> l_Lines = f.m_Connector.children<QGraphicsLineItem>();
    QCOMPARE(l_Lines.first()->line(), QLineF(1120, 1000, 1500, 1000));
    QCOMPARE(l_Lines.last()->line(), QLineF(1500, 1400, 1890, 1400));

    f.m_Connector.setLinesPen(QPen(Qt::red, f.m_Connector.getThickness()));
    QCOMPARE(l_Lines.first()->pen().color(), QColor(Qt::red));
    QCOMPARE(l_Lines.first()->pen().width(), 4);
}

void TestGraphicConnector::position()
{
    Fixture f;
    QCOMPARE(f.m_Connector.getPos(), QPoint(1500, 1200));
    QCOMPARE(f.m_Connector.getFocusPosition(), QPoint(1100, 1000));

    f.m_Connector.route(QPoint(1100, 1000), QPoint(1900, 1000));
    QCOMPARE(f.m_Connector.getPath(), QList<QPoint>() << QPoint(1100, 1000) << QPoint(1900, 1000));
}

void TestGraphicConnector::json()
{
    Fixture f;
    PlainConnector l_Copy(f.m_Connector.toJson(), &f.m_Container);
    QCOMPARE(l_Copy.getPath(), f.m_Connector.getPath());
    QCOMPARE(int(l_Copy.children<QGraphicsLineItem>().count()), 3);

    PlainConnector l_Forced(f.m_From, f.m_To, QPoint(1100, 1000), QPoint(1900, 1400), &f.m_Container,
                            QList<QPoint>() << QPoint(1200, 1200));
    QCOMPARE(int(l_Forced.children<QGraphicsLineItem>().count()), 2);
}
