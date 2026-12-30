#include <QObject>
#include <QTest>

class TestAggregationConfiguration: public QObject
{
    Q_OBJECT
private slots:
    void autoRoute();
    void attributes();
    void emptyItemIsAlwaysAvailable();
    void focus();
    void okAndCancel();
    void noListener();
};
