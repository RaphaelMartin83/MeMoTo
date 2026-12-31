#include <QObject>
#include <QTest>

class TestRegionGraphicsItem: public QObject
{
    Q_OBJECT
private slots:
    void init();
    void search();
    void json();
};
