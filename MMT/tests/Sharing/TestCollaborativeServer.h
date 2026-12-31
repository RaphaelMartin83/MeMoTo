#include <QObject>
#include <QTest>

class TestCollaborativeServer: public QObject
{
    Q_OBJECT
private slots:
    void newClient();
    void updateData();
    void dataFromClient();
    void dataFromClientWithOthers();
    void clientDisconnection();
    void stop();
};
