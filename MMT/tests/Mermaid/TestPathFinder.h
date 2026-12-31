#include <QObject>
#include <QTest>

class TestPathFinder: public QObject
{
    Q_OBJECT
private slots:
    void straight();
    void goesRoundObstacles();
    void noPath();
    void choosesTheBestEnds();
    void avoidsPaths();
    void avoidsLabels();
    void goesThroughContainers();
};
