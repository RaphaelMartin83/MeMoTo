#include <QObject>
#include <QTest>

class TestMeMoToApplication: public QObject
{
    Q_OBJECT
private slots:
    void initTestCase();
    void init();
    void arguments();
    void defaultDiagram();
    void focus();
    void data();
    void saveAndLoad();
    void displayModeTick();
    void changes();
    void closeAsked();
    void outputSvg_data();
    void outputSvg();
    void server_data();
    void server();
    void serverWithoutInterface();
    void badPeriod();
    void client();
};
