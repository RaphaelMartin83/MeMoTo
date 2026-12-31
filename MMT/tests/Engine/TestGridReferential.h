#include <QObject>
#include <QTest>

class TestGridReferential: public QObject
{
    Q_OBJECT
private slots:
    void distance_data();
    void distance();
    void point();
    void negativeDistance();
};
