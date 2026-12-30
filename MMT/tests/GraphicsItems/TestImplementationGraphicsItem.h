#include <QObject>
#include <QTest>

class TestImplementationGraphicsItem: public QObject
{
    Q_OBJECT
private slots:
    void init();
    void selection();
    void autoRoute();
    void reroute();
    void search();
    void json();
};
