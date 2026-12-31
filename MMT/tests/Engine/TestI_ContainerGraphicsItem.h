#include <QObject>
#include <QTest>

class TestI_ContainerGraphicsItem: public QObject
{
    Q_OBJECT
private slots:
    void addSetsPlan();
    void addOnLastPlan();
    void childrenFollow();
    void selectChild();
    void moveChild();
    void findRecursively();
    void json();
};
