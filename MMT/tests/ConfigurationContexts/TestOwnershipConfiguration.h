#include <QObject>
#include <QTest>

class TestOwnershipConfiguration: public QObject
{
    Q_OBJECT
private slots:
    void autoRoute();
    void attributes();
    void emptyItemIsAlwaysAvailable();
    void focus();
    void tabOrder();
    void okAndCancel();
    void noListener();
};
