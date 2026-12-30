#include <QObject>
#include <QTest>

class TestTransitionGraphicsItem: public QObject
{
    Q_OBJECT
private slots:
    void init();
    void label();
    void labelPosition_data();
    void labelPosition();
    void selection();
    void autoRoute();
    void configuration();
    void selfTransition();
    void reroute();
    void search();
    void json();
    void jsonWithoutContent();
};
