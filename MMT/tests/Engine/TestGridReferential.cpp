#include <TestGridReferential.h>

#include <Engine/GridReferential.h>

QTEST_MAIN(TestGridReferential)

Q_DECLARE_METATYPE(GridReferential::roundness)

void TestGridReferential::distance_data()
{
    QTest::addColumn<qint64>("input");
    QTest::addColumn<GridReferential::roundness>("roundness");
    QTest::addColumn<qint64>("expected");

    QTest::newRow("zero") << qint64(0) << GridReferential::eFindClosest << qint64(0);
    QTest::newRow("on grid, closest") << qint64(40) << GridReferential::eFindClosest << qint64(40);
    QTest::newRow("on grid, up") << qint64(40) << GridReferential::eFindDirectUp << qint64(40);
    QTest::newRow("on grid, down") << qint64(40) << GridReferential::eFindDirectDown << qint64(40);
    QTest::newRow("closest is under") << qint64(49) << GridReferential::eFindClosest << qint64(40);
    QTest::newRow("closest, in the middle") << qint64(50) << GridReferential::eFindClosest << qint64(40);
    QTest::newRow("closest is over") << qint64(51) << GridReferential::eFindClosest << qint64(60);
    QTest::newRow("up") << qint64(41) << GridReferential::eFindDirectUp << qint64(60);
    QTest::newRow("down") << qint64(59) << GridReferential::eFindDirectDown << qint64(40);
}

void TestGridReferential::distance()
{
    QFETCH(qint64, input);
    QFETCH(GridReferential::roundness, roundness);
    QFETCH(qint64, expected);

    QCOMPARE(GridReferential::getGridDistance(input, roundness), expected);
}

void TestGridReferential::point()
{
    QCOMPARE(GridReferential::getPointOnGrid(QPoint(12, 28)), QPoint(20, 20));
    QCOMPARE(GridReferential::getPointOnGrid(QPoint(1, 21), GridReferential::eFindDirectUp), QPoint(20, 40));
    QCOMPARE(GridReferential::getPointOnGrid(QPoint(19, 39), GridReferential::eFindDirectDown), QPoint(0, 20));
}

void TestGridReferential::negativeDistance()
{
    QCOMPARE(GridReferential::getGridDistance(-40), qint64(-40));

    QEXPECT_FAIL("", "Known issue: the integer division truncates towards zero, -5 is moved to 20", Continue);
    QCOMPARE(GridReferential::getGridDistance(-5), qint64(0));
    QEXPECT_FAIL("", "Known issue: the integer division truncates towards zero, -15 is moved to 0", Continue);
    QCOMPARE(GridReferential::getGridDistance(-15), qint64(-20));
}
