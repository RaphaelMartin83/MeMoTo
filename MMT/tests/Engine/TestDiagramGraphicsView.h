#include <QObject>
#include <QTest>

class TestDiagramGraphicsView: public QObject
{
    Q_OBJECT
private slots:
    void wheelZoomsWithControl_data();
    void wheelZoomsWithControl();
    void wheelScrollsWithoutControl();
};
