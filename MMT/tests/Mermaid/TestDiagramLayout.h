#include <QObject>
#include <QTest>

class TestDiagramLayout: public QObject
{
    Q_OBJECT
private slots:
    void empty();
    void alone();
    void goesDown();
    void baseClassesAreAbove();
    void sizes();
    void cycle();
    void severalBetweenTheSameItems();
    void toItself();
    void contained();
    void outOfContainers();
    void unknownEnds();
    void otherItems();
    void anyDiagram_data();
    void anyDiagram();
};
