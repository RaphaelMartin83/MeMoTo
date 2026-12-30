#include <QObject>
#include <QTest>

class TestGraphicsRoundedRectItem: public QObject
{
    Q_OBJECT
private slots:
    void shape();
    void paint();
};
