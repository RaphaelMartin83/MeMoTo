#include <TestConnector.h>

#include <Engine/Connector.h>

#include <tests/stubs/Engine/FakeItems.h>

QTEST_MAIN(TestConnector)

// Only the routing is tested here, not the graphics
class RoutedConnector: public Connector
{
public:
    using Connector::Connector;

    virtual void refreshDisplay() {}
    virtual void select() {}
    virtual void select(QPoint) {}
    virtual void unselect() {}
    virtual void move(QPoint) {}
    virtual bool isItYou(QPoint) const { return false; }
    virtual bool isSelected() const { return false; }
    virtual bool isFullySelected() const { return false; }
    virtual QPoint getFocusPosition() const { return QPoint(); }
    virtual QString getSelectableType() const { return QString(); }
    virtual QStringList getSearchFields() const { return QStringList(); }
    virtual QString getDataFromField(const QString&) const { return QString(); }
    virtual QRect getCollisionRectangle() const { return QRect(); }
    virtual QString getSerializableName() const { return "RoutedConnectors"; }
};

static const QPoint s_FromPos(1000, 1000);
static const QList<int> s_Offsets = {-620, -260, -40, 0, 40, 260, 620};

static const eConnectDirection s_Left = eConnectionDirection_Left;
static const eConnectDirection s_Right = eConnectionDirection_Right;
static const eConnectDirection s_Top = eConnectionDirection_Top;
static const eConnectDirection s_Bottom = eConnectionDirection_Bottom;

typedef QList<QPoint> Path;

static Path route(eConnectDirection p_From, eConnectDirection p_To, const QPoint& p_ToPos)
{
    FakeToolListener l_Container;
    FakeConnectable l_From(s_FromPos);
    FakeConnectable l_To(p_ToPos);
    RoutedConnector l_Connector(static_cast<const I_Connectable*>(&l_From), &l_To,
                                l_From.handlePos(p_From), l_To.handlePos(p_To), &l_Container);
    return l_Connector.getPath();
}

static void addAllDirections()
{
    QTest::addColumn<int>("from");
    QTest::addColumn<int>("to");

    static const char* s_Names[] = {"none", "left", "right", "top", "bottom"};
    for( int i_from = s_Left; i_from <= s_Bottom; i_from++ )
    {
        for( int i_to = s_Left; i_to <= s_Bottom; i_to++ )
        {
            QTest::addRow("%s to %s", s_Names[i_from], s_Names[i_to]) << i_from << i_to;
        }
    }
}

void TestConnector::route_data()
{
    QTest::addColumn<int>("from");
    QTest::addColumn<int>("to");
    QTest::addColumn<QPoint>("toPos");
    QTest::addColumn<Path>("expected");

    QTest::newRow("face to face, horizontal") << int(s_Right) << int(s_Left) << QPoint(1600, 1200)
        << (Path() << QPoint(1100, 1000) << QPoint(1300, 1000) << QPoint(1300, 1200) << QPoint(1500, 1200));
    QTest::newRow("face to face, vertical") << int(s_Bottom) << int(s_Top) << QPoint(1200, 1600)
        << (Path() << QPoint(1000, 1100) << QPoint(1000, 1300) << QPoint(1200, 1300) << QPoint(1200, 1500));
    QTest::newRow("straight, horizontal") << int(s_Right) << int(s_Left) << QPoint(1600, 1000)
        << (Path() << QPoint(1100, 1000) << QPoint(1500, 1000));
    QTest::newRow("straight, vertical") << int(s_Bottom) << int(s_Top) << QPoint(1000, 1600)
        << (Path() << QPoint(1000, 1100) << QPoint(1000, 1500));
    QTest::newRow("back to back") << int(s_Left) << int(s_Right) << QPoint(1600, 1200)
        << (Path() << QPoint(900, 1000) << QPoint(850, 1000) << QPoint(850, 850)
            << QPoint(1750, 850) << QPoint(1750, 1200) << QPoint(1700, 1200));
    QTest::newRow("face to side") << int(s_Right) << int(s_Top) << QPoint(1600, 1200)
        << (Path() << QPoint(1100, 1000) << QPoint(1600, 1000) << QPoint(1600, 1100));
}
void TestConnector::route()
{
    QFETCH(int, from);
    QFETCH(int, to);
    QFETCH(QPoint, toPos);
    QFETCH(Path, expected);

    QCOMPARE(::route(eConnectDirection(from), eConnectDirection(to), toPos), expected);
}

// Several handles on each side
class ManyHandles: public FakeConnectable
{
public:
    ManyHandles(): FakeConnectable(s_FromPos)
    {
        for( int i_offset = -40; i_offset <= 40; i_offset += 80 )
        {
            m_Many << new HandleGraphicsItem(QPoint(900, 1000 + i_offset), s_Left)
                   << new HandleGraphicsItem(QPoint(1100, 1000 + i_offset), s_Right)
                   << new HandleGraphicsItem(QPoint(1000 + i_offset, 900), s_Top)
                   << new HandleGraphicsItem(QPoint(1000 + i_offset, 1100), s_Bottom);
        }
    }
    ~ManyHandles() { qDeleteAll(m_Many); }
    virtual QList<I_ConnectionHandle*> getConnectableHandles() const
    {
        return QList<I_ConnectionHandle*>(m_Many.begin(), m_Many.end());
    }
private:
    QList<HandleGraphicsItem*> m_Many;
};

void TestConnector::selfRoute_data()
{
    QTest::addColumn<QPoint>("from");
    QTest::addColumn<QPoint>("to");
    QTest::addColumn<QPoint>("clearance");

    QTest::newRow("left") << QPoint(900, 960) << QPoint(900, 1040) << QPoint(-50, 0);
    QTest::newRow("right") << QPoint(1100, 960) << QPoint(1100, 1040) << QPoint(50, 0);
    QTest::newRow("top") << QPoint(960, 900) << QPoint(1040, 900) << QPoint(0, -50);
    QTest::newRow("bottom") << QPoint(960, 1100) << QPoint(1040, 1100) << QPoint(0, 50);
}
void TestConnector::selfRoute()
{
    QFETCH(QPoint, from);
    QFETCH(QPoint, to);
    QFETCH(QPoint, clearance);
    FakeToolListener l_Container;
    ManyHandles l_Item;

    RoutedConnector l_Connector(static_cast<const I_Connectable*>(&l_Item), &l_Item, from, to, &l_Container);

    QCOMPARE(l_Connector.getPath(), Path() << from << from + clearance << to + clearance << to);
}

void TestConnector::reachesBothEnds_data()
{
    addAllDirections();
}
void TestConnector::reachesBothEnds()
{
    QFETCH(int, from);
    QFETCH(int, to);

    for( int i_dx: s_Offsets )
    {
        for( int i_dy: s_Offsets )
        {
            const QPoint l_ToPos = s_FromPos + QPoint(i_dx, i_dy);
            const Path l_Path = ::route(eConnectDirection(from), eConnectDirection(to), l_ToPos);

            QCOMPARE(l_Path.first(), FakeConnectable(s_FromPos).handlePos(eConnectDirection(from)));
            QCOMPARE(l_Path.last(), FakeConnectable(l_ToPos).handlePos(eConnectDirection(to)));
        }
    }
}

void TestConnector::rightAngles_data()
{
    addAllDirections();
}
void TestConnector::rightAngles()
{
    QFETCH(int, from);
    QFETCH(int, to);

    for( int i_dx: s_Offsets )
    {
        for( int i_dy: s_Offsets )
        {
            const Path l_Path = ::route(eConnectDirection(from), eConnectDirection(to), s_FromPos + QPoint(i_dx, i_dy));
            for( int i_pt = 1; i_pt < l_Path.count(); i_pt++ )
            {
                // Bounds of rectangles may be shifted by one pixel
                const QPoint l_Segment = l_Path[i_pt] - l_Path[i_pt - 1];
                const bool l_isStraight = (qAbs(l_Segment.x()) <= 1) || (qAbs(l_Segment.y()) <= 1);

                QVERIFY2(l_isStraight, qPrintable(QString("Item moved by %1, %2: segment %3 is not straight")
                                                  .arg(i_dx).arg(i_dy).arg(i_pt)));
            }
        }
    }
}

void TestConnector::noDuplicatedPoint()
{
    // Each point gets a handle
    Path l_Path = ::route(s_Left, s_Bottom, s_FromPos + QPoint(620, 620));

    QCOMPARE(int(l_Path.removeAll(QPoint(850, 1149))), 1);
}

// Two items, 1000 pixels away from each other
struct Fixture
{
    Fixture():
        m_From(new FakeConnectable(QPoint(1000, 1000)))
      , m_To(new FakeConnectable(QPoint(2000, 1000)))
    {
        m_Container.addConnectable(m_From);
        m_Container.addConnectable(m_To);
    }
    RoutedConnector* create(const Path& p_ForcedPath)
    {
        return new RoutedConnector(static_cast<const I_Connectable*>(m_From), m_To,
                                   QPoint(1100, 1000), QPoint(1900, 1000), &m_Container, p_ForcedPath);
    }
    FakeToolListener m_Container;
    FakeConnectable* m_From;
    FakeConnectable* m_To;
};

void TestConnector::accessors()
{
    Fixture f;
    RoutedConnector l_Connector(static_cast<const I_Connectable*>(f.m_From), f.m_To,
                                QPoint(1100, 1000), QPoint(1900, 1000), &f.m_Container);

    QCOMPARE(l_Connector.getContainer(), static_cast<I_ConnectableContainer*>(&f.m_Container));
    QCOMPARE(l_Connector.getConnectFrom(), static_cast<const I_Connectable*>(f.m_From));
    QCOMPARE(l_Connector.getConnectTo(), static_cast<const I_Connectable*>(f.m_To));
    QCOMPARE(l_Connector.getConnectionFromDirection(), s_Right);
    QCOMPARE(l_Connector.getConnectionToDirection(), s_Left);
    QCOMPARE(l_Connector.getConnectionFromID(), ushort(0));
    QCOMPARE(l_Connector.getConnectionToID(), ushort(0));

    l_Connector.setConnectFrom(f.m_To);
    l_Connector.setConnectTo(f.m_From);
    l_Connector.setConnectionFromDirection(s_Top);
    l_Connector.setConnectionToDirection(s_Bottom);
    l_Connector.setConnectionFromID(3U);
    l_Connector.setConnectionToID(4U);
    l_Connector.setPathIsForced(true);
    QCOMPARE(l_Connector.getConnectFrom(), static_cast<const I_Connectable*>(f.m_To));
    QCOMPARE(l_Connector.getConnectTo(), static_cast<const I_Connectable*>(f.m_From));
    QCOMPARE(l_Connector.getConnectionFromDirection(), s_Top);
    QCOMPARE(l_Connector.getConnectionToDirection(), s_Bottom);
    QCOMPARE(l_Connector.getConnectionFromID(), ushort(3));
    QCOMPARE(l_Connector.getConnectionToID(), ushort(4));
    QVERIFY(l_Connector.getPathIsForced());

    QCOMPARE(l_Connector.getClearanceFromConnectables(), 50);
    l_Connector.setClearanceFromConnectables(150);
    QCOMPARE(l_Connector.getClearanceFromConnectables(), 150);
}

void TestConnector::forcedPath()
{
    Fixture f;
    QScopedPointer<RoutedConnector> l_Connector(f.create(Path() << QPoint(1203, 1297) << QPoint(1500, 1300)));

    // On the grid
    QVERIFY(l_Connector->getPathIsForced());
    QCOMPARE(l_Connector->getPath(), Path() << QPoint(1100, 1000) << QPoint(1200, 1300)
             << QPoint(1500, 1300) << QPoint(1900, 1000));

    l_Connector->setPath(1U, QPoint(1260, 1400));
    QCOMPARE(l_Connector->getPath()[1], QPoint(1260, 1400));
}

void TestConnector::forcedPathEnds()
{
    // Handles are not always on the grid: ends shall stay on them
    FakeToolListener l_Container;
    FakeConnectable l_From(QPoint(1000, 1000), 105);
    FakeConnectable l_To(QPoint(2000, 1000), 105);
    const QPoint l_Start = l_From.handlePos(eConnectionDirection_Right);
    const QPoint l_End = l_To.handlePos(eConnectionDirection_Left);
    QVERIFY(GridReferential::getPointOnGrid(l_Start) != l_Start);

    RoutedConnector l_Connector(static_cast<const I_Connectable*>(&l_From), &l_To, l_Start, l_End,
                                &l_Container, Path() << QPoint(1500, 1300));
    QCOMPARE(l_Connector.getPath(), Path() << l_Start << QPoint(1500, 1300) << l_End);
    QVERIFY(!l_Connector.needReroute());

    l_To.move(QPoint(2000, 1200));
    l_Connector.reroute();
    QCOMPARE(l_Connector.getPath(), Path() << l_Start << QPoint(1500, 1300) << l_End + QPoint(0, 200));
    QVERIFY(!l_Connector.needReroute());
}

void TestConnector::rerouteForcedPath()
{
    Fixture f;
    QScopedPointer<RoutedConnector> l_Connector(f.create(Path() << QPoint(1500, 1300)));

    // Only one end moves
    f.m_To->move(QPoint(2000, 1200));
    QVERIFY(l_Connector->needReroute());
    l_Connector->reroute();
    QCOMPARE(l_Connector->getPath(), Path() << QPoint(1100, 1000) << QPoint(1500, 1300) << QPoint(1900, 1200));

    // Everything moves: the path follows
    f.m_From->move(QPoint(1100, 1100));
    f.m_To->move(QPoint(2100, 1300));
    l_Connector->reroute();
    QCOMPARE(l_Connector->getPath(), Path() << QPoint(1200, 1100) << QPoint(1600, 1400) << QPoint(2000, 1300));
    QVERIFY(!l_Connector->needReroute());
}

void TestConnector::rerouteAuto()
{
    Fixture f;
    RoutedConnector l_Connector(static_cast<const I_Connectable*>(f.m_From), f.m_To,
                                QPoint(1100, 1000), QPoint(1900, 1000), &f.m_Container);
    QVERIFY(!l_Connector.needReroute());

    f.m_From->move(QPoint(1000, 1200));
    QVERIFY(l_Connector.needReroute());
    l_Connector.reroute();

    QCOMPARE(l_Connector.getPath(), Path() << QPoint(1100, 1200) << QPoint(1500, 1200)
             << QPoint(1500, 1000) << QPoint(1900, 1000));
}

void TestConnector::model()
{
    Fixture f;
    QScopedPointer<RoutedConnector> l_Connector(f.create(Path() << QPoint(1500, 1300)));

    // The model follows what happens to the items and to the path
    f.m_To->rerollID();
    f.m_To->move(QPoint(2000, 1200));
    l_Connector->reroute();
    l_Connector->setPath(1U, QPoint(1600, 1400));

    const ConnectorModel& l_Model = dynamic_cast<const ConnectorModel&>(l_Connector->getModel());
    QCOMPARE(l_Model.m_ID, l_Connector->getID());
    QCOMPARE(l_Model.m_From.m_ItemID, f.m_From->getID());
    QCOMPARE(l_Model.m_From.m_Direction, s_Right);
    QCOMPARE(l_Model.m_To.m_ItemType, QString("Fake"));
    QCOMPARE(l_Model.m_To.m_ItemID, f.m_To->getID());
    QCOMPARE(l_Model.m_To.m_Direction, s_Left);
    QVERIFY(l_Model.m_isPathForced);
    QCOMPARE(l_Model.m_ForcedPath, Path() << QPoint(1600, 1400));

    l_Connector->route(QPoint(1100, 1000), QPoint(1900, 1200));
    l_Connector->getModel();
    QVERIFY(!l_Model.m_isPathForced);
    QVERIFY(l_Model.m_ForcedPath.isEmpty());
}

void TestConnector::json()
{
    Fixture f;
    RoutedConnector l_Connector(static_cast<const I_Connectable*>(f.m_From), f.m_To,
                                QPoint(1100, 1000), QPoint(2000, 900), &f.m_Container);

    const QJsonObject l_Json = l_Connector.toJson();
    QCOMPARE(l_Json["ConnectFromType"].toString(), QString("Fake"));
    QCOMPARE(l_Json["ConnectFromID"].toString(), f.m_From->getID().toString());
    QCOMPARE(l_Json["ConnectFromDirection"].toInt(), int(s_Right));
    QCOMPARE(l_Json["ConnectToID"].toString(), f.m_To->getID().toString());
    QCOMPARE(l_Json["ConnectToDirection"].toInt(), int(s_Top));
    QVERIFY(!l_Json.contains("ForcedPath"));

    RoutedConnector l_Copy(l_Json, &f.m_Container);
    QCOMPARE(l_Copy.getID(), l_Connector.getID());
    QCOMPARE(l_Copy.getConnectFrom(), static_cast<const I_Connectable*>(f.m_From));
    QCOMPARE(l_Copy.getConnectTo(), static_cast<const I_Connectable*>(f.m_To));
    QCOMPARE(l_Copy.getPath(), l_Connector.getPath());
    QVERIFY(!l_Copy.getPathIsForced());
}

void TestConnector::jsonForcedPath()
{
    Fixture f;
    QScopedPointer<RoutedConnector> l_Connector(f.create(Path() << QPoint(1200, 1300) << QPoint(1500, 1300)));

    RoutedConnector l_Copy(l_Connector->toJson(), &f.m_Container);

    QVERIFY(l_Copy.getPathIsForced());
    QCOMPARE(l_Copy.getPath(), l_Connector->getPath());
}
