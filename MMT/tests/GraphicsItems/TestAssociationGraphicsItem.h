#include <QObject>
#include <QTest>

class TestAssociationGraphicsItem: public QObject
{
    Q_OBJECT
private slots:
    void init();
    void tips_data();
    void tips();
    void texts();
    void textsPosition_data();
    void textsPosition();
    void selection();
    void autoRoute();
    void configuration();
    void reroute();
    void search();
    void json();
};
