#include <QObject>
#include <QTest>

class TestImplementationConfiguration: public QObject
{
    Q_OBJECT
private slots:
    void autoRoute();
    void focus();
    void okAndCancel();
    void noListener();
};
