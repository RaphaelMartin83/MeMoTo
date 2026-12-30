#include <QObject>
#include <QTest>

class TestGraphicsBezierCurve: public QObject
{
    Q_OBJECT
private slots:
    void shape_data();
    void shape();
    void boundingRect();
    void paint();
};
