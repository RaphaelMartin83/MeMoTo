#include <TestChoiceConfiguration.h>

#include <ConfigurationContexts/ChoiceConfiguration.h>

#include <tests/stubs/CommonGraphics/ConfigLineEditStub.h>
#include <tests/stubs/Engine/I_ConfigurationContentStub.h>
#include <tests/stubs/WidgetFinder.h>

QTEST_MAIN(TestChoiceConfiguration)

void TestChoiceConfiguration::name()
{
    ChoiceConfiguration l_Config;
    l_Config.setName("Is it?");
    QCOMPARE(l_Config.getName(), QString("Is it?"));
}

void TestChoiceConfiguration::focus()
{
    ChoiceConfiguration l_Config;
    l_Config.setName("Is it?");
    l_Config.setFocusOnFirstZone();
    QCOMPARE(l_Config.findChild<QLineEdit*>()->selectedText(), QString("Is it?"));
}

void TestChoiceConfiguration::okAndCancel()
{
    ChoiceConfiguration l_Config;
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

void TestChoiceConfiguration::noListener()
{
    // The configured item may have been deleted meanwhile
    ChoiceConfiguration l_Config;
    I_ConfigurationContent_listener = nullptr;

    l_Config.OKPressed();
    l_Config.CancelPressed();
}
