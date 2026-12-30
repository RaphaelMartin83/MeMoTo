#include <TestCollaborativeServer.h>

#include <QSignalSpy>

#include <Sharing/CollaborativeServer.h>

QTEST_MAIN(TestCollaborativeServer)

class FakeListener: public I_ConnectionListener
{
public:
    virtual void dataChanged(const QByteArray& p_Data) { m_Data.append(p_Data); }
    virtual void newClientConnected() { m_newClientsCount++; }
    virtual void connectionClosed() {}

    QList<QByteArray> m_Data;
    unsigned int m_newClientsCount = 0U;
};

// A client which keeps everything it receives
class FakeClient: public QWebSocket
{
public:
    FakeClient(const CollaborativeServer& p_Server)
    {
        connect(this, &QWebSocket::binaryMessageReceived, this, [this](const QByteArray& p_Data) { m_Data.append(p_Data); });
        this->open(p_Server.serverUrl());
    }
    QList<QByteArray> m_Data;
};

struct Fixture
{
    Fixture()
    {
        m_Server.registerListener(&m_Listener);
        // Any free port
        m_Server.start("127.0.0.1", 0U);
    }
    FakeListener m_Listener;
    CollaborativeServer m_Server;
};

void TestCollaborativeServer::newClient()
{
    Fixture f;
    QVERIFY(f.m_Server.isListening());

    FakeClient l_First(f.m_Server);
    QTRY_COMPARE(f.m_Listener.m_newClientsCount, 1U);
    FakeClient l_Second(f.m_Server);
    QTRY_COMPARE(f.m_Listener.m_newClientsCount, 2U);
}

void TestCollaborativeServer::updateData()
{
    Fixture f;
    FakeClient l_First(f.m_Server);
    FakeClient l_Second(f.m_Server);
    QTRY_COMPARE(f.m_Listener.m_newClientsCount, 2U);

    f.m_Server.updateData("data");

    QTRY_COMPARE(l_First.m_Data, QList<QByteArray>() << "data");
    QTRY_COMPARE(l_Second.m_Data, QList<QByteArray>() << "data");
    QVERIFY(f.m_Listener.m_Data.isEmpty());
}

void TestCollaborativeServer::dataFromClient()
{
    Fixture f;
    FakeClient l_Client(f.m_Server);
    QTRY_COMPARE(f.m_Listener.m_newClientsCount, 1U);
    QTRY_COMPARE(l_Client.state(), QAbstractSocket::ConnectedState);

    l_Client.sendBinaryMessage("data");

    QTRY_COMPARE(f.m_Listener.m_Data, QList<QByteArray>() << "data");
    QVERIFY(l_Client.m_Data.isEmpty());
}

void TestCollaborativeServer::dataFromClientWithOthers()
{
    Fixture f;
    FakeClient l_Sender(f.m_Server);
    FakeClient l_Other(f.m_Server);
    QTRY_COMPARE(f.m_Listener.m_newClientsCount, 2U);
    QTRY_COMPARE(l_Sender.state(), QAbstractSocket::ConnectedState);

    l_Sender.sendBinaryMessage("data");
    QTRY_COMPARE(l_Other.m_Data, QList<QByteArray>() << "data");

    // Everything the server sent before this has been received too
    f.m_Server.updateData("last");
    QTRY_VERIFY(l_Sender.m_Data.contains("last"));

    QEXPECT_FAIL("", "The sender receives its own data", Continue);
    QCOMPARE(l_Sender.m_Data, QList<QByteArray>() << "last");
    QEXPECT_FAIL("", "Data is applied once per connected client", Continue);
    QCOMPARE(f.m_Listener.m_Data, QList<QByteArray>() << "data");
}

void TestCollaborativeServer::clientDisconnection()
{
    Fixture f;
    FakeClient l_Leaving(f.m_Server);
    FakeClient l_Staying(f.m_Server);
    QTRY_COMPARE(f.m_Listener.m_newClientsCount, 2U);
    QTRY_COMPARE(l_Leaving.state(), QAbstractSocket::ConnectedState);

    l_Leaving.close();
    QTRY_COMPARE(l_Leaving.state(), QAbstractSocket::UnconnectedState);

    f.m_Server.updateData("data");
    QTRY_COMPARE(l_Staying.m_Data, QList<QByteArray>() << "data");
    QVERIFY(l_Leaving.m_Data.isEmpty());
}

void TestCollaborativeServer::stop()
{
    Fixture f;
    f.m_Server.stop();
    QVERIFY(!f.m_Server.isListening());
}
