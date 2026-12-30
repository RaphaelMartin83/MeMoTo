#include <QObject>
#include <QTest>

class TestConnector: public QObject
{
    Q_OBJECT
private slots:
    void route_data();
    void route();
    void selfRoute_data();
    void selfRoute();
    void reachesBothEnds_data();
    void reachesBothEnds();
    void rightAngles_data();
    void rightAngles();
    void noDuplicatedPoint();
    void accessors();
    void forcedPath();
    void forcedPathEnds();
    void rerouteForcedPath();
    void rerouteAuto();
    void model();
    void json();
    void jsonForcedPath();
};
