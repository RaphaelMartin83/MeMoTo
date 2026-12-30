#include <TestRouteConfiguration.h>

#include <ConfigurationContexts/RouteConfiguration.h>

#include <tests/stubs/Engine/I_ConfigurationContentStub.h>
#include <tests/stubs/WidgetFinder.h>

QTEST_MAIN(TestRouteConfiguration)

void TestRouteConfiguration::autoRoute()
{
    RouteConfiguration l_Config;
    l_Config.setAutoRoute(true);
    QVERIFY(l_Config.getAutoRoute());
    l_Config.setAutoRoute(false);
    QVERIFY(!l_Config.getAutoRoute());
}

void TestRouteConfiguration::focus()
{
    RouteConfiguration l_Config;
    l_Config.setFocusOnFirstZone();
    QCOMPARE(l_Config.focusWidget(), l_Config.findChild<QCheckBox*>());
}

void TestRouteConfiguration::okAndCancel()
{
    RouteConfiguration l_Config;
    ConfigurableSpy l_Spy;
    I_ConfigurationContent_listener = &l_Spy;

    findButton(l_Config, "OK")->click();
    QCOMPARE(l_Spy.m_applyCount, 1U);
    QCOMPARE(l_Spy.m_closeCount, 0U);

    findButton(l_Config, "Cancel")->click();
    QCOMPARE(l_Spy.m_applyCount, 1U);
    QCOMPARE(l_Spy.m_closeCount, 1U);

    I_ConfigurationContent_listener = nullptr;
}

void TestRouteConfiguration::noListener()
{
    // The configured item may have been deleted meanwhile
    RouteConfiguration l_Config;
    I_ConfigurationContent_listener = nullptr;

    l_Config.OKPressed();
    l_Config.CancelPressed();
}
