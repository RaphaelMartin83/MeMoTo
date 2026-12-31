#include <QObject>
#include <QTest>

class TestI_Connectable: public QObject
{
    Q_OBJECT
private slots:
    void getConnectable();
    void connectDirection_data();
    void connectDirection();
    void connectionID();
    void connectionPosition();
    void wouldYouConnect();
    void selectForConnection();
    void selectFarFromHandles();
};
