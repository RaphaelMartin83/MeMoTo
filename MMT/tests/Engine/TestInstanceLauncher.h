#include <QObject>
#include <QTest>

class TestInstanceLauncher: public QObject
{
    Q_OBJECT
private slots:
    void singleton();
    void executeStartsItselfWithArguments();
};
