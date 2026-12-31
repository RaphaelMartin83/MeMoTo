#include <QObject>
#include <QTest>

class TestAggregationGraphicsItem: public QObject
{
    Q_OBJECT
private slots:
    void init();
    void attributesLabel();
    void labelPosition_data();
    void labelPosition();
    void selection();
    void autoRoute();
    void configuration();
    void reroute();
    void search();
    void json();
    void cardinalities();
};
