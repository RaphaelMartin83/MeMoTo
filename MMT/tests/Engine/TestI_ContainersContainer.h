#include <QObject>
#include <QTest>

class TestI_ContainersContainer: public QObject
{
    Q_OBJECT
private slots:
    void dispatch();
    void connectables();
    void selectables();
    void childSelected();
    void deleteSelectedChild_data();
    void deleteSelectedChild();
    void isItYourChild();
    void ownership();
    void json();
};
