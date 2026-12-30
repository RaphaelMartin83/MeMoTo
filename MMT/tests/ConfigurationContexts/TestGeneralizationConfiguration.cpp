#include <TestGeneralizationConfiguration.h>

#include <ConfigurationContexts/GeneralizationConfiguration.h>

#include <tests/stubs/Engine/I_ConfigurationContentStub.h>
#include <tests/stubs/WidgetFinder.h>

QTEST_MAIN(TestGeneralizationConfiguration)

void TestGeneralizationConfiguration::autoRoute()
{
    GeneralizationConfiguration l_Config;
    l_Config.setAutoRoute(true);
    QVERIFY(l_Config.getAutoRoute());
    l_Config.setAutoRoute(false);
    QVERIFY(!l_Config.getAutoRoute());
}

void TestGeneralizationConfiguration::curved()
{
    GeneralizationConfiguration l_Config;
    l_Config.setCurvedInfo(true);
    QVERIFY(l_Config.getCurvedInfo());
    // Not mixed up with the other check box
    QVERIFY(!l_Config.getAutoRoute());
    l_Config.setCurvedInfo(false);
    QVERIFY(!l_Config.getCurvedInfo());
}

void TestGeneralizationConfiguration::focus()
{
    GeneralizationConfiguration l_Config;
    l_Config.setFocusOnFirstZone();
    QCOMPARE(l_Config.focusWidget(), l_Config.findChild<QCheckBox*>());
}

void TestGeneralizationConfiguration::okAndCancel()
{
    GeneralizationConfiguration l_Config;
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

void TestGeneralizationConfiguration::noListener()
{
    // The configured item may have been deleted meanwhile
    GeneralizationConfiguration l_Config;
    I_ConfigurationContent_listener = nullptr;

    l_Config.OKPressed();
    l_Config.CancelPressed();
}
