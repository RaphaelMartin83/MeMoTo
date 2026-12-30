#include <TestTransitionConfiguration.h>

#include <ConfigurationContexts/TransitionConfiguration.h>

#include <tests/stubs/CommonGraphics/ConfigLineEditStub.h>
#include <tests/stubs/Engine/I_ConfigurationContentStub.h>
#include <tests/stubs/WidgetFinder.h>

QTEST_MAIN(TestTransitionConfiguration)

void TestTransitionConfiguration::fields()
{
    TransitionConfiguration l_Config;
    l_Config.setEvent("timeout");
    l_Config.setAction("retry()");
    l_Config.setGuard("count < 3");
    l_Config.setStereotype("signal");

    QCOMPARE(l_Config.getEvent(), QString("timeout"));
    QCOMPARE(l_Config.getAction(), QString("retry()"));
    QCOMPARE(l_Config.getGuard(), QString("count < 3"));
    QCOMPARE(l_Config.getStereotype(), QString("signal"));

    // Each value is under the right label
    QCOMPARE(findUnderLabel<QLineEdit>(l_Config, "Event:")->text(), QString("timeout"));
    QCOMPARE(findUnderLabel<QLineEdit>(l_Config, "Action:")->text(), QString("retry()"));
    QCOMPARE(findUnderLabel<QLineEdit>(l_Config, "Guard:")->text(), QString("count < 3"));
    QCOMPARE(findUnderLabel<QLineEdit>(l_Config, "Stereotype:")->text(), QString("signal"));
}

void TestTransitionConfiguration::checkBoxes()
{
    TransitionConfiguration l_Config;

    l_Config.setAutoRoute(true);
    l_Config.setCurvedInfo(false);
    QVERIFY(l_Config.getAutoRoute());
    QVERIFY(!l_Config.getCurvedInfo());

    l_Config.setAutoRoute(false);
    l_Config.setCurvedInfo(true);
    QVERIFY(!l_Config.getAutoRoute());
    QVERIFY(l_Config.getCurvedInfo());
}

void TestTransitionConfiguration::connectionInfo()
{
    TransitionConfiguration l_Config;
    l_Config.setFromInfo("State", "Idle");
    l_Config.setToInfo("Choice", "Ready?");

    QStringList l_Texts;
    for( QLabel* i_label: l_Config.findChildren<QLabel*>() )
    {
        l_Texts.append(i_label->text());
    }
    QVERIFY(l_Texts.contains("Connects State:\nIdle"));
    QVERIFY(l_Texts.contains("To Choice:\nReady?"));
}

void TestTransitionConfiguration::focus()
{
    TransitionConfiguration l_Config;
    l_Config.setEvent("timeout");
    l_Config.setFocusOnFirstZone();
    QCOMPARE(findUnderLabel<QLineEdit>(l_Config, "Event:")->selectedText(), QString("timeout"));
}

void TestTransitionConfiguration::okAndCancel()
{
    TransitionConfiguration l_Config;
    ConfigurableSpy l_Spy;
    I_ConfigurationContent_listener = &l_Spy;

    findButton(l_Config, "OK")->click();
    QCOMPARE(l_Spy.m_applyCount, 1U);
    QCOMPARE(l_Spy.m_closeCount, 0U);

    findButton(l_Config, "Cancel")->click();
    QCOMPARE(l_Spy.m_applyCount, 1U);
    QCOMPARE(l_Spy.m_closeCount, 1U);

    // Same thing with the keyboard
    l_Config.enterPressed();
    QCOMPARE(l_Spy.m_applyCount, 2U);
    l_Config.escapePressed();
    QCOMPARE(l_Spy.m_closeCount, 2U);

    I_ConfigurationContent_listener = nullptr;
}

void TestTransitionConfiguration::noListener()
{
    // The configured item may have been deleted meanwhile
    TransitionConfiguration l_Config;
    I_ConfigurationContent_listener = nullptr;

    l_Config.OKPressed();
    l_Config.CancelPressed();
}
