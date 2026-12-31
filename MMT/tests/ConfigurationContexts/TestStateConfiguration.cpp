#include <TestStateConfiguration.h>

#include <ConfigurationContexts/StateConfiguration.h>

#include <tests/stubs/CommonGraphics/ConfigLineEditStub.h>
#include <tests/stubs/Engine/I_ConfigurationContentStub.h>
#include <tests/stubs/WidgetFinder.h>

QTEST_MAIN(TestStateConfiguration)

void TestStateConfiguration::fields()
{
    StateConfiguration l_Config;
    l_Config.setName("Idle");
    l_Config.setEntryAction("start()");
    l_Config.setExitAction("stop()");
    l_Config.setStereotype("thread");

    QCOMPARE(l_Config.getName(), QString("Idle"));
    QCOMPARE(l_Config.getEntryAction(), QString("start()"));
    QCOMPARE(l_Config.getExitAction(), QString("stop()"));
    QCOMPARE(l_Config.getStereotype(), QString("thread"));

    l_Config.setDescription(QStringList() << "one" << "two");
    QCOMPARE(findUnderLabel<QPlainTextEdit>(l_Config, "Description:")->toPlainText(), QString("one\ntwo"));
    findUnderLabel<QPlainTextEdit>(l_Config, "Description:")->setPlainText("one\n\nthree\n");
    QCOMPARE(l_Config.getDescription(), QStringList() << "one" << "three");

    // Each value is under the right label
    QCOMPARE(findUnderLabel<QLineEdit>(l_Config, "Name:")->text(), QString("Idle"));
    QCOMPARE(findUnderLabel<QLineEdit>(l_Config, "Entry Action:")->text(), QString("start()"));
    QCOMPARE(findUnderLabel<QLineEdit>(l_Config, "Exit Action:")->text(), QString("stop()"));
    QCOMPARE(findUnderLabel<QLineEdit>(l_Config, "Stereotype:")->text(), QString("thread"));
}

void TestStateConfiguration::color()
{
    StateConfiguration l_Config;
    l_Config.setColor("red");
    QCOMPARE(l_Config.getColor(), QColor(Qt::red));

    // Unknown colors are not selectable
    l_Config.setColor("not a color");
    QCOMPARE(l_Config.getColor(), QColor(Qt::red));
}

void TestStateConfiguration::focus()
{
    StateConfiguration l_Config;
    l_Config.setName("Idle");
    l_Config.setFocusOnFirstZone();
    QCOMPARE(findUnderLabel<QLineEdit>(l_Config, "Name:")->selectedText(), QString("Idle"));
}

void TestStateConfiguration::okAndCancel()
{
    StateConfiguration l_Config;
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

void TestStateConfiguration::noListener()
{
    // The configured item may have been deleted meanwhile
    StateConfiguration l_Config;
    I_ConfigurationContent_listener = nullptr;

    l_Config.OKPressed();
    l_Config.CancelPressed();
}

void TestStateConfiguration::colorWithoutName()
{
    StateConfiguration l_Config;
    l_Config.setColor("#ff9966");
    QCOMPARE(l_Config.getColor(), QColor(255, 153, 102));
}
