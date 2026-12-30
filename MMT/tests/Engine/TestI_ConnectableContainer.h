#include <QObject>
#include <QTest>

class TestI_ConnectableContainer: public QObject
{
    Q_OBJECT
private slots:
    void add();
    void findByID();
    void idOverride();
    void findByPosition();
    void lowestPlanWins();
    void connectableByPosition();
    void selectConnectable();
    void deletion();
    void child();
    void selectionCoordinates();
    void currentSelected();
    void unselectAll();
    void fromConnectable();
    void reroute();
    void json();
};
