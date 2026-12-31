#include <TestDiagramGraphicsView.h>

#include <QApplication>
#include <QScrollBar>
#include <QWheelEvent>

#include <Engine/DiagramGraphicsView.h>

QTEST_MAIN(TestDiagramGraphicsView)

static void sendWheel(DiagramGraphicsView& p_View, int p_Delta)
{
    const QPointF l_Pos = p_View.viewport()->rect().center();
    QWheelEvent l_Event(l_Pos, p_View.viewport()->mapToGlobal(l_Pos), QPoint(), QPoint(0, p_Delta),
                        Qt::NoButton, QApplication::keyboardModifiers(), Qt::NoScrollPhase, false);
    QApplication::sendEvent(p_View.viewport(), &l_Event);
}

void TestDiagramGraphicsView::wheelZoomsWithControl_data()
{
    QTest::addColumn<int>("delta");
    QTest::addColumn<qreal>("scale");

    QTest::newRow("zoom in") << 120 << qreal(1.1);
    QTest::newRow("zoom out") << -120 << qreal(0.9);
}

void TestDiagramGraphicsView::wheelZoomsWithControl()
{
    QFETCH(int, delta);
    QFETCH(qreal, scale);

    DiagramGraphicsView l_View;

    // The view reads the state of the keyboard, not the one of the event
    QTest::keyPress(&l_View, Qt::Key_Control, Qt::ControlModifier);
    QCOMPARE(QApplication::keyboardModifiers(), Qt::KeyboardModifiers(Qt::ControlModifier));
    sendWheel(l_View, delta);
    QTest::keyRelease(&l_View, Qt::Key_Control, Qt::NoModifier);

    QCOMPARE(l_View.transform().m11(), scale);
    QCOMPARE(l_View.transform().m22(), scale);
}

void TestDiagramGraphicsView::wheelScrollsWithoutControl()
{
    QGraphicsScene l_Scene(0, 0, 10000, 10000);
    DiagramGraphicsView l_View;
    l_View.setScene(&l_Scene);
    l_View.resize(200, 200);
    l_View.show();
    l_View.centerOn(5000, 5000);
    const int l_Before = l_View.verticalScrollBar()->value();

    sendWheel(l_View, -120);

    QCOMPARE(l_View.transform().m11(), qreal(1.0));
    QVERIFY(l_View.verticalScrollBar()->value() > l_Before);
}
