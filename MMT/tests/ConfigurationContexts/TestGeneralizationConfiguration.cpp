#include <TestGeneralizationConfiguration.h>

#include <ConfigurationContexts/GeneralizationConfiguration.h>

#include <tests/stubs/CommonGraphics/ConfigLineEditStub.h>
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

void TestGeneralizationConfiguration::tabOrder()
{
    GeneralizationConfiguration l_Config;

    // The curved box is displayed between the texts and the buttons
    const QList<QCheckBox*> l_Boxes = l_Config.findChildren<QCheckBox*>();
    QCOMPARE(l_Boxes.count(), 2);
    QCOMPARE(nextWithTab(&l_Config), l_Boxes[0]);
    const QList<QLineEdit*> l_Texts = l_Config.findChildren<QLineEdit*>();
    QCOMPARE(int(l_Texts.count()), 3);
    QCOMPARE(nextWithTab(l_Boxes[0]), l_Texts[0]);
    QCOMPARE(nextWithTab(l_Texts[2]), l_Boxes[1]);
    QCOMPARE(nextWithTab(l_Boxes[1]), findButton(l_Config, "Cancel"));
    QCOMPARE(nextWithTab(findButton(l_Config, "Cancel")), findButton(l_Config, "OK"));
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
