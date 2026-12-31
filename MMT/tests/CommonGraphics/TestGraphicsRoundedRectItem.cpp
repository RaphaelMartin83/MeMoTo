#include <TestGraphicsRoundedRectItem.h>

#include <QImage>
#include <QPainter>

#include <CommonGraphics/GraphicsRoundedRectItem.h>

QTEST_MAIN(TestGraphicsRoundedRectItem)

void TestGraphicsRoundedRectItem::shape()
{
    GraphicsRoundedRectItem l_Item(QRect(10, 10, 80, 60));

    QCOMPARE(l_Item.rect(), QRectF(10, 10, 80, 60));
    QCOMPARE(l_Item.shape().boundingRect(), QRectF(10, 10, 80, 60));
    QVERIFY(l_Item.shape().contains(QPointF(50, 40)));
    // Corners are rounded
    QVERIFY(!l_Item.shape().contains(QPointF(11, 11)));
}

void TestGraphicsRoundedRectItem::paint()
{
    GraphicsRoundedRectItem l_Item(QRect(10, 10, 80, 60));
    l_Item.setBrush(Qt::red);

    QImage l_Image(100, 80, QImage::Format_RGB32);
    l_Image.fill(Qt::white);
    QPainter l_Painter(&l_Image);
    l_Item.paint(&l_Painter, nullptr, nullptr);
    l_Painter.end();

    QCOMPARE(l_Image.pixelColor(50, 40), QColor(Qt::red));
    QCOMPARE(l_Image.pixelColor(2, 2), QColor(Qt::white));
    QCOMPARE(l_Image.pixelColor(10, 10), QColor(Qt::white));
}
