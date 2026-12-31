#include <TestPathFinder.h>

#include <Mermaid/PathFinder.h>

QTEST_APPLESS_MAIN(TestPathFinder)

static const QRect s_Area(0, 0, 400, 400);
static const int s_Grid = 20;
static const PathFinder::End s_Top{QPoint(200, 40), eConnectionDirection_Bottom};
static const PathFinder::End s_Bottom{QPoint(200, 360), eConnectionDirection_Top};

void TestPathFinder::straight()
{
    const PathFinder::Path l_Path = PathFinder(s_Area, s_Grid).find({s_Top}, {s_Bottom}, 0, {}, {});
    QCOMPARE(l_Path.m_From.m_Point, s_Top.m_Point);
    QCOMPARE(l_Path.m_To.m_Point, s_Bottom.m_Point);
    QVERIFY(l_Path.m_Corners.isEmpty());
}

void TestPathFinder::goesRoundObstacles()
{
    // There is more room on the left
    const QRect l_Obstacle(140, 160, 200, 80);
    const PathFinder::Path l_Path = PathFinder(s_Area, s_Grid).find({s_Top}, {s_Bottom}, 0, {l_Obstacle}, {});
    QCOMPARE(int(l_Path.m_Corners.count()), 4);
    QCOMPARE(l_Path.m_Corners[0].x(), 200);
    QVERIFY(l_Path.m_Corners[0].y() < l_Obstacle.top());
    QVERIFY(l_Path.m_Corners[1].x() < l_Obstacle.left());
    QCOMPARE(l_Path.m_Corners[1].y(), l_Path.m_Corners[0].y());
    QCOMPARE(l_Path.m_Corners[2].x(), l_Path.m_Corners[1].x());
    QVERIFY(l_Path.m_Corners[2].y() > 240);
    QCOMPARE(l_Path.m_Corners[3].x(), 200);
}

void TestPathFinder::noPath()
{
    // From one side to the other
    const PathFinder::Path l_Path = PathFinder(s_Area, s_Grid).find({s_Top}, {s_Bottom}, 0, {QRect(0, 160, 400, 80)}, {});
    QCOMPARE(l_Path.m_From.m_Direction, eConnectionDirection_None);
    QCOMPARE(l_Path.m_To.m_Direction, eConnectionDirection_None);

    // Out of the area
    const PathFinder::End l_Outside{QPoint(200, 0), eConnectionDirection_Top};
    QCOMPARE(PathFinder(s_Area, s_Grid).find({l_Outside}, {s_Bottom}, 0, {}, {}).m_From.m_Direction, eConnectionDirection_None);
}

void TestPathFinder::choosesTheBestEnds()
{
    const PathFinder::End l_Aligned{QPoint(200, 40), eConnectionDirection_Bottom, 1};
    const PathFinder::End l_Aside{QPoint(100, 40), eConnectionDirection_Bottom, 0};
    const PathFinder::Path l_Path = PathFinder(s_Area, s_Grid).find({l_Aside, l_Aligned}, {s_Bottom}, 0, {}, {});
    QCOMPARE(l_Path.m_From.m_Point, l_Aligned.m_Point);

    // Unless it is really not wanted
    const PathFinder::End l_Unwanted{QPoint(200, 40), eConnectionDirection_Bottom, 1000};
    QCOMPARE(PathFinder(s_Area, s_Grid).find({l_Aside, l_Unwanted}, {s_Bottom}, 0, {}, {}).m_From.m_Point, l_Aside.m_Point);
}

void TestPathFinder::avoidsPaths()
{
    PathFinder l_Finder(s_Area, s_Grid);
    l_Finder.addPath({QPoint(200, 120), QPoint(200, 280)});
    const PathFinder::Path l_Path = l_Finder.find({s_Top}, {s_Bottom}, 0, {}, {});
    // Not on it
    QCOMPARE(int(l_Path.m_Corners.count()), 4);
    QVERIFY(l_Path.m_Corners[0].y() < 120);
    QVERIFY(l_Path.m_Corners[2].y() > 280);

    // Going round all of this would be worse than crossing it
    PathFinder l_Crossed(s_Area, s_Grid);
    l_Crossed.addPath({QPoint(0, 200), QPoint(400, 200)});
    QVERIFY(l_Crossed.find({s_Top}, {s_Bottom}, 0, {}, {}).m_Corners.isEmpty());
}

void TestPathFinder::avoidsLabels()
{
    const PathFinder::End l_Other{QPoint(160, 180), eConnectionDirection_Bottom};
    const QList<PathFinder::End> l_From{s_Top, {QPoint(100, 40), eConnectionDirection_Bottom, 1}};
    const QList<PathFinder::End> l_To{s_Bottom, {QPoint(100, 360), eConnectionDirection_Top, 1}};
    PathFinder l_Finder(s_Area, s_Grid);
    QCOMPARE(l_Finder.find(l_From, l_To, 0, {}, {}).m_From.m_Point.x(), 200);
    l_Finder.addLabel(l_Other, 100);
    QCOMPARE(l_Finder.find(l_From, l_To, 0, {}, {}).m_From.m_Point.x(), 100);

    // The label of the path itself needs room too
    PathFinder l_Narrow(s_Area, s_Grid);
    l_Narrow.addPath({QPoint(260, 0), QPoint(260, 400)});
    QCOMPARE(l_Narrow.find(l_From, l_To, 20, {}, {}).m_From.m_Point.x(), 200);
    QCOMPARE(l_Narrow.find(l_From, l_To, 100, {}, {}).m_From.m_Point.x(), 100);
}

void TestPathFinder::goesThroughContainers()
{
    // Straight through its sides
    QVERIFY(PathFinder(s_Area, s_Grid).find({s_Top}, {s_Bottom}, 0, {}, {QRect(100, 200, 200, 200)}).m_Corners.isEmpty());

    // But not along them
    const PathFinder::Path l_Path = PathFinder(s_Area, s_Grid).find({s_Top}, {s_Bottom}, 0, {}, {QRect(200, 80, 160, 240)});
    QVERIFY(l_Path.m_Corners.count() >= 2);
    QVERIFY(l_Path.m_Corners[1].x() != 200);
}
