#include <QObject>
#include <QTest>

class TestSharingManager: public QObject
{
    Q_OBJECT
private slots:
    void initTestCase();
    void cleanup();
    void notStarted();
    void server();
    void serverReadOnly();
    void invalidData();
    void client();
    void connectionRefused();
    void startAndStopFromConfiguration();
    void cancel();
};
