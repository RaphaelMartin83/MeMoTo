#include <QObject>
#include <QTest>

class TestCollaborativeClient: public QObject
{
    Q_OBJECT
private slots:
    void sendsAndReceives();
    void connectionRefused();
    void serverCloses();
    void stop();
};
