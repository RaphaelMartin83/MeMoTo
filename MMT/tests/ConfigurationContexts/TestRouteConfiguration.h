#include <QObject>
#include <QTest>

class TestRouteConfiguration: public QObject
{
    Q_OBJECT
private slots:
    void autoRoute();
    void focus();
    void okAndCancel();
    void noListener();
};
