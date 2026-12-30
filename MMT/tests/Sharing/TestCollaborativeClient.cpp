#include <TestCollaborativeClient.h>

#include <QWebSocketServer>

#include <Sharing/CollaborativeClient.h>

#include <tests/stubs/Engine/ErrorDisplayerStub.h>
#include <tests/stubs/Engine/I_ConfigurationContentStub.h>

QTEST_MAIN(TestCollaborativeClient)

class FakeListener: public I_ConnectionListener
{
public:
    virtual void dataChanged(const QByteArray& p_Data) { m_Data.append(p_Data); }
    virtual void newClientConnected() {}
    virtual void connectionClosed() { m_closedCount++; }

    QList<QByteArray> m_Data;
    unsigned int m_closedCount = 0U;
};

// A client connected to a server
struct Fixture
{
    Fixture(): m_Server("FakeServer", QWebSocketServer::NonSecureMode)
    {
        m_Server.listen(QHostAddress::LocalHost);
        m_Client.registerListener(&m_Listener);
        m_Client.start("127.0.0.1", m_Server.serverPort());
        if( m_Server.hasPendingConnections() || QTest::qWaitFor([this]() { return m_Server.hasPendingConnections(); }) )
        {
            m_ServerSide.reset(m_Server.nextPendingConnection());
        }
    }
    bool isConnected()
    {
        return !m_ServerSide.isNull() &&
                QTest::qWaitFor([this]() { return QAbstractSocket::ConnectedState == m_Client.state(); });
    }
    QWebSocketServer m_Server;
    QScopedPointer<QWebSocket> m_ServerSide;
    FakeListener m_Listener;
    CollaborativeClient m_Client;
};

void TestCollaborativeClient::sendsAndReceives()
{
    Fixture f;
    QVERIFY(f.isConnected());

    QByteArray l_Received;
    connect(f.m_ServerSide.data(), &QWebSocket::binaryMessageReceived,
            this, [&l_Received](const QByteArray& p_Data) { l_Received = p_Data; });
    f.m_Client.updateData("from client");
    QTRY_COMPARE(l_Received, QByteArray("from client"));

    f.m_ServerSide->sendBinaryMessage("from server");
    QTRY_COMPARE(f.m_Listener.m_Data, QList<QByteArray>() << "from server");
}

void TestCollaborativeClient::connectionRefused()
{
    // Nobody listens to this port anymore
    QWebSocketServer l_Server("FakeServer", QWebSocketServer::NonSecureMode);
    l_Server.listen(QHostAddress::LocalHost);
    const quint16 l_Port = l_Server.serverPort();
    l_Server.close();

    ErrorDisplayer_count = 0U;
    FakeListener l_Listener;
    CollaborativeClient l_Client;
    l_Client.registerListener(&l_Listener);
    l_Client.start("127.0.0.1", l_Port);

    QTRY_COMPARE(l_Listener.m_closedCount, 1U);
    QCOMPARE(ErrorDisplayer_count, 1U);
    QCOMPARE(ErrorDisplayer_lastTitle, QString("Connection error"));
    QVERIFY(!ErrorDisplayer_lastText.isEmpty());
}

void TestCollaborativeClient::serverCloses()
{
    Fixture f;
    QVERIFY(f.isConnected());
    f.m_ServerSide->close();
    QTRY_COMPARE(f.m_Client.state(), QAbstractSocket::UnconnectedState);
}

void TestCollaborativeClient::stop()
{
    Fixture f;
    QVERIFY(f.isConnected());
    f.m_Client.stop();
    QTRY_COMPARE(f.m_ServerSide->state(), QAbstractSocket::UnconnectedState);
}
