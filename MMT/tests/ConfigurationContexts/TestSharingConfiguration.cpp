#include <TestSharingConfiguration.h>

#include <ConfigurationContexts/SharingConfiguration.h>

#include <tests/stubs/CommonGraphics/ConfigLineEditStub.h>
#include <tests/stubs/WidgetFinder.h>

QTEST_MAIN(TestSharingConfiguration)

void TestSharingConfiguration::init()
{
    m_Calls.clear();
}

void TestSharingConfiguration::fields()
{
    SharingConfiguration l_Config;
    l_Config.setHostName("192.168.0.1");
    l_Config.setHostPort(2000U);
    l_Config.setSessionAddress(QHostAddress("192.168.0.2"));
    l_Config.setSessionPort(3000U);

    QCOMPARE(l_Config.getHostName(), QString("192.168.0.1"));
    QCOMPARE(l_Config.getHostPort(), quint16(2000U));
    QCOMPARE(l_Config.getSessionAddress(), QString("192.168.0.2"));
    QCOMPARE(l_Config.getSessionPort(), quint16(3000U));

    // System ports cannot be used
    l_Config.setHostPort(80U);
    l_Config.setSessionPort(80U);
    QCOMPARE(l_Config.getHostPort(), quint16(1024U));
    QCOMPARE(l_Config.getSessionPort(), quint16(1024U));
}

void TestSharingConfiguration::running()
{
    SharingConfiguration l_Config;

    l_Config.setRunning(true);
    QVERIFY(findButton(l_Config, "Stop")->isEnabled());
    QVERIFY(!findButton(l_Config, "Start", 0)->isEnabled());
    QVERIFY(!findButton(l_Config, "Start", 1)->isEnabled());

    l_Config.setRunning(false);
    QVERIFY(!findButton(l_Config, "Stop")->isEnabled());
    QVERIFY(findButton(l_Config, "Start", 0)->isEnabled());
    QVERIFY(findButton(l_Config, "Start", 1)->isEnabled());
}

void TestSharingConfiguration::startClient()
{
    SharingConfiguration l_Config;
    l_Config.registerConfigListener(this);
    l_Config.setHostName("192.168.0.1");
    l_Config.setHostPort(2000U);

    findButton(l_Config, "Start", 0)->click();

    QCOMPARE(m_Calls, QStringList() << "client 192.168.0.1:2000");
}

void TestSharingConfiguration::startServer()
{
    SharingConfiguration l_Config;
    l_Config.registerConfigListener(this);
    l_Config.setHostPort(3000U);
    l_Config.setSessionPort(3000U);

    findButton(l_Config, "Start", 1)->click();

    QCOMPARE(m_Calls, QStringList() << "server 3000");
}

void TestSharingConfiguration::startServerUsesItsOwnPort()
{
    SharingConfiguration l_Config;
    l_Config.registerConfigListener(this);
    l_Config.setHostPort(2000U);
    l_Config.setSessionPort(3000U);

    findButton(l_Config, "Start", 1)->click();

    QEXPECT_FAIL("", "Known issue: the port of the client part is used to open the session", Continue);
    QCOMPARE(m_Calls, QStringList() << "server 3000");
}

void TestSharingConfiguration::stopAndCancel()
{
    SharingConfiguration l_Config;
    l_Config.registerConfigListener(this);

    findButton(l_Config, "Stop")->click();
    findButton(l_Config, "Cancel")->click();
    l_Config.escapePressed();
    // Enter does nothing, there is no obvious default action
    l_Config.enterPressed();
    l_Config.OKPressed();

    QCOMPARE(m_Calls, QStringList() << "stopped" << "canceled" << "canceled");
}

void TestSharingConfiguration::noListener()
{
    SharingConfiguration l_Config;
    l_Config.registerConfigListener(nullptr);

    l_Config.clientStartPressed();
    l_Config.serverStartPressed();
    l_Config.stopPressed();
}

void TestSharingConfiguration::focus()
{
    SharingConfiguration l_Config;
    l_Config.setFocusOnFirstZone();
    QCOMPARE(l_Config.focusWidget(), l_Config.findChild<QLineEdit*>());
}
