#include <QObject>
#include <QTest>

class TestCompositionConfiguration: public QObject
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
