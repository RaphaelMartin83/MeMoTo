#include <TestSharingManager.h>

#include <QTcpServer>
#include <QWebSocketServer>

#include <CommonGraphics/ConfigWidget.h>
#include <ConfigurationContexts/SharingConfiguration.h>
#include <Engine/ErrorDisplayer.h>
#include <Engine/MeMoToLoader.h>
#include <Sharing/SharingManager.h>

#include <tests/stubs/MeMoToApplicationStub.h>

QTEST_MAIN(TestSharingManager)

// The application is replaced by this data
static QJsonObject s_ApplicationData;
static unsigned int s_setDataCount = 0U;
static bool s_isReadOnly = false;
static quint16 s_CollaborativePort = 11310U;

void MeMoToApplication::getApplicationData(QJsonObject& p_rData)
{
    p_rData = s_ApplicationData;
}
void MeMoToApplication::setApplicationData(const QJsonObject& p_Data)
{
    s_ApplicationData = p_Data;
    s_setDataCount++;
}
bool MeMoToApplication::isReadOnly()
{
    return s_isReadOnly;
}
const quint16& MeMoToApplication::getCollaborativePort()
{
    return s_CollaborativePort;
}

static QJsonObject data(const QString& p_Name)
{
    QJsonObject l_Ret;
    l_Ret.insert("Name", p_Name);
    return l_Ret;
}
static QByteArray encode(const QJsonObject& p_Data)
{
    QByteArray l_Text;
    MeMoToLoader::JsonToArray(p_Data, l_Text);
    return qCompress(l_Text);
}
static QJsonObject decode(const QByteArray& p_Payload)
{
    QJsonObject l_Ret;
    MeMoToLoader::loadFromArray(qUncompress(p_Payload), l_Ret);
    return l_Ret;
}

static quint16 freePort()
{
    QTcpServer l_Server;
    l_Server.listen(QHostAddress::LocalHost);
    return l_Server.serverPort();
}

// The other end of the session
class Peer: public QObject
{
public:
    void listen(QWebSocket* p_Socket)
    {
        m_Socket.reset(p_Socket);
        connect(p_Socket, &QWebSocket::binaryMessageReceived,
                this, [this](const QByteArray& p_Data) { m_Received.append(decode(p_Data)); });
    }
    QScopedPointer<QWebSocket> m_Socket;
    QList<QJsonObject> m_Received;
};

static QWidget* displayed()
{
    const QLayout* l_Layout = ConfigWidget::getInstance().layout();
    return (0 != l_Layout->count()) ? l_Layout->itemAt(0)->widget() : nullptr;
}

void TestSharingManager::initTestCase()
{
    ConfigWidget::getInstance();
}

void TestSharingManager::cleanup()
{
    SharingManager::getInstance().sharingStopped();
    s_setDataCount = 0U;
    s_isReadOnly = false;
}

void TestSharingManager::notStarted()
{
    // Called for each modification, even when nothing is shared
    SharingManager::getInstance().pushModifications();
    QCOMPARE(&SharingManager::getInstance(), &SharingManager::getInstance());
}

void TestSharingManager::server()
{
    s_ApplicationData = data("initial");
    const quint16 l_Port = freePort();
    SharingManager::getInstance().start("127.0.0.1", l_Port);

    // Clients receive everything when they connect
    Peer l_Client;
    l_Client.listen(new QWebSocket());
    l_Client.m_Socket->open(QUrl(QString("ws://127.0.0.1:%1").arg(l_Port)));
    QTRY_COMPARE(l_Client.m_Received, QList<QJsonObject>() << data("initial"));

    s_ApplicationData = data("from server");
    SharingManager::getInstance().pushModifications();
    QTRY_COMPARE(l_Client.m_Received.last(), data("from server"));

    l_Client.m_Socket->sendBinaryMessage(encode(data("from client")));
    QTRY_COMPARE(s_ApplicationData, data("from client"));
    QCOMPARE(s_setDataCount, 1U);
}

void TestSharingManager::serverReadOnly()
{
    s_isReadOnly = true;
    s_ApplicationData = data("initial");
    SharingManager::getInstance().dataChanged(encode(data("from client")));
    QCOMPARE(s_ApplicationData, data("initial"));

    s_isReadOnly = false;
    SharingManager::getInstance().dataChanged(encode(data("from client")));
    QCOMPARE(s_ApplicationData, data("from client"));
}

void TestSharingManager::invalidData()
{
    s_ApplicationData = data("initial");
    SharingManager::getInstance().dataChanged("not compressed");
    SharingManager::getInstance().dataChanged(qCompress(QByteArray("{ oops")));

    QCOMPARE(s_ApplicationData, data("initial"));
    QCOMPARE(s_setDataCount, 0U);
    QVERIFY(nullptr != dynamic_cast<ErrorDisplayer*>(displayed()));
}

void TestSharingManager::client()
{
    QWebSocketServer l_Server("FakeServer", QWebSocketServer::NonSecureMode);
    QVERIFY(l_Server.listen(QHostAddress::LocalHost));
    SharingManager::getInstance().sharingHostSelected("127.0.0.1", l_Server.serverPort());
    QTRY_VERIFY(l_Server.hasPendingConnections());
    Peer l_Peer;
    l_Peer.listen(l_Server.nextPendingConnection());

    l_Peer.m_Socket->sendBinaryMessage(encode(data("from server")));
    QTRY_COMPARE(s_ApplicationData, data("from server"));

    s_ApplicationData = data("from client");
    SharingManager::getInstance().pushModifications();
    QTRY_COMPARE(l_Peer.m_Received, QList<QJsonObject>() << data("from client"));

    // Only one session at a time
    SharingManager::getInstance().sharingHostSelected("127.0.0.1", l_Server.serverPort());
    SharingManager::getInstance().sharingSessionCreationSelected(freePort());
    QTest::qWait(50);
    QVERIFY(!l_Server.hasPendingConnections());

    SharingManager::getInstance().sharingStopped();
    QTRY_COMPARE(l_Peer.m_Socket->state(), QAbstractSocket::UnconnectedState);
}

void TestSharingManager::connectionRefused()
{
    SharingManager::getInstance().sharingHostSelected("127.0.0.1", freePort());
    QTRY_VERIFY(nullptr != dynamic_cast<ErrorDisplayer*>(displayed()));
    ConfigWidget::close();

    // The user can try again
    QWebSocketServer l_Server("FakeServer", QWebSocketServer::NonSecureMode);
    QVERIFY(l_Server.listen(QHostAddress::LocalHost));
    SharingManager::getInstance().sharingHostSelected("127.0.0.1", l_Server.serverPort());
    QTRY_VERIFY(l_Server.hasPendingConnections());
}

void TestSharingManager::startAndStopFromConfiguration()
{
    SharingManager::getInstance().start();
    SharingConfiguration* l_Config = dynamic_cast<SharingConfiguration*>(displayed());
    QVERIFY(nullptr != l_Config);
    QCOMPARE(l_Config->getHostName(), QString());
    QCOMPARE(l_Config->getHostPort(), s_CollaborativePort);
    QCOMPARE(l_Config->getSessionPort(), s_CollaborativePort);

    const quint16 l_Port = freePort();
    l_Config->setSessionAddress(QHostAddress(QHostAddress::LocalHost));
    SharingManager::getInstance().sharingSessionCreationSelected(l_Port);
    QCOMPARE(displayed(), static_cast<QWidget*>(nullptr));
    QTcpSocket l_Socket;
    l_Socket.connectToHost(QHostAddress::LocalHost, l_Port);
    QVERIFY(l_Socket.waitForConnected());
    l_Socket.abort();

    // Opening the configuration again allows to stop
    SharingManager::getInstance().start();
    l_Config->stopPressed();
    QCOMPARE(displayed(), static_cast<QWidget*>(nullptr));
    l_Socket.connectToHost(QHostAddress::LocalHost, l_Port);
    QVERIFY(!l_Socket.waitForConnected(1000));

    // Told by the server itself
    SharingManager::getInstance().start("127.0.0.1", l_Port);
    SharingManager::getInstance().connectionClosed();
    SharingManager::getInstance().pushModifications();
}

void TestSharingManager::cancel()
{
    SharingManager::getInstance().start();
    QVERIFY(nullptr != displayed());
    SharingManager::getInstance().sharingCanceled();
    QCOMPARE(displayed(), static_cast<QWidget*>(nullptr));
}
