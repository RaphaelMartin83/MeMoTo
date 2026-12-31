#include <TestMouseToolPolygon.h>

#include <Engine/MouseToolPolygon.h>

QTEST_MAIN(TestMouseToolPolygon)

void TestMouseToolPolygon::shape()
{
    MouseToolPolygon l_Polygon(30U, 100U, 80U);

    // The arrow is a square of the given size, centered into the given area
    QCOMPARE(l_Polygon.count(), 6);
    QCOMPARE(l_Polygon.boundingRect(), QRectF(35, 25, 30, 30));
    QCOMPARE(l_Polygon.first(), QPointF(35, 55));
    QVERIFY(l_Polygon.contains(QPointF(65, 25)));
}
