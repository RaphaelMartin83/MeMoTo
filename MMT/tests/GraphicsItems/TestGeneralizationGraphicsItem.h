#include <QObject>
#include <QTest>

class TestGeneralizationGraphicsItem: public QObject
{
    Q_OBJECT
private slots:
    void init();
    void selection();
    void autoRoute();
    void curved();
    void curvedIsKept();
    void reroute();
    void search();
    void json();
};
