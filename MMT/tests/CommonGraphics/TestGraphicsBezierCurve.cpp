#include <TestGraphicsBezierCurve.h>

#include <QImage>
#include <QPainter>
#include <QtMath>

#include <CommonGraphics/GraphicsBezierCurve.h>

QTEST_MAIN(TestGraphicsBezierCurve)

void TestGraphicsBezierCurve::shape_data()
{
    QTest::addColumn<QList<QPoint>>("points");
    QTest::addColumn<QPainterPath>("expected");

    QPainterPath l_Line(QPointF(0, 0));
    l_Line.lineTo(10, 20);
    QTest::newRow("line") << (QList<QPoint>() << QPoint(0, 0) << QPoint(10, 20)) << l_Line;

    QPainterPath l_Quad(QPointF(0, 0));
    l_Quad.quadTo(50, 0, 50, 50);
    QTest::newRow("quadratic") << (QList<QPoint>() << QPoint(0, 0) << QPoint(50, 0) << QPoint(50, 50)) << l_Quad;

    QPainterPath l_Cubic(QPointF(0, 0));
    l_Cubic.cubicTo(50, 0, 50, 50, 100, 50);
    QTest::newRow("cubic") << (QList<QPoint>() << QPoint(0, 0) << QPoint(50, 0) << QPoint(50, 50) << QPoint(100, 50))
                           << l_Cubic;
}

void TestGraphicsBezierCurve::shape()
{
    QFETCH(QList<QPoint>, points);
    QFETCH(QPainterPath, expected);

    GraphicsBezierCurve l_Curve(points);
    l_Curve.setPen(QPen(Qt::black, 4));
    const QPainterPath l_Shape = l_Curve.shape();
    for( qreal i_percent = 0.1; i_percent < 1.0; i_percent += 0.1 )
    {
        // Follows the line, with the thickness of the pen
        const QPointF l_Point = expected.pointAtPercent(i_percent);
        const qreal l_Angle = qDegreesToRadians(expected.angleAtPercent(i_percent));
        const QPointF l_Normal(qSin(l_Angle), qCos(l_Angle));
        QVERIFY(l_Shape.contains(l_Point));
        QVERIFY(l_Shape.contains(l_Point + 1.5*l_Normal));
        QVERIFY(!l_Shape.contains(l_Point + 3.0*l_Normal));
        QVERIFY(!l_Shape.contains(l_Point - 3.0*l_Normal));
    }
}

void TestGraphicsBezierCurve::boundingRect()
{
    // First point is neither a minimum nor a maximum
    GraphicsBezierCurve l_Curve(QList<QPoint>() << QPoint(50, 60) << QPoint(10, 90) << QPoint(80, 20));

    QCOMPARE(l_Curve.boundingRect(), QRectF(10, 20, 70, 70));
}

void TestGraphicsBezierCurve::paint()
{
    GraphicsBezierCurve l_Curve(QList<QPoint>() << QPoint(10, 50) << QPoint(90, 50));
    l_Curve.setPen(QPen(Qt::red, 6));

    QImage l_Image(100, 100, QImage::Format_RGB32);
    l_Image.fill(Qt::white);
    QPainter l_Painter(&l_Image);
    l_Curve.paint(&l_Painter, nullptr, nullptr);
    l_Painter.end();

    QCOMPARE(l_Image.pixelColor(50, 50), QColor(Qt::red));
    QCOMPARE(l_Image.pixelColor(50, 10), QColor(Qt::white));
}
