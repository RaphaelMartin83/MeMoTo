#include <QObject>
#include <QTest>

class TestGraphicConnector: public QObject
{
    Q_OBJECT
private slots:
    void selection_data();
    void selection();
    void moveFirstHandle();
    void moveLastHandle();
    void moveIntermediateHandle();
    void moveNowhere();
    void isItYou();
    void curved();
    void reductions();
    void position();
    void json();
};
