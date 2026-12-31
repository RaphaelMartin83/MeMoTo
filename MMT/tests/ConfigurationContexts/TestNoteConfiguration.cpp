#include <TestNoteConfiguration.h>

#include <ConfigurationContexts/NoteConfiguration.h>

#include <tests/stubs/Engine/I_ConfigurationContentStub.h>
#include <tests/stubs/WidgetFinder.h>

QTEST_MAIN(TestNoteConfiguration)

void TestNoteConfiguration::text()
{
    NoteConfiguration l_Config;
    l_Config.setText("one\n\ntwo");
    QCOMPARE(l_Config.getText(), QString("one\n\ntwo"));
}

void TestNoteConfiguration::focus()
{
    NoteConfiguration l_Config;
    l_Config.setText("text");
    l_Config.setFocusOnFirstZone();
    QCOMPARE(l_Config.findChild<QPlainTextEdit*>()->textCursor().selectedText(), QString("text"));
    QCOMPARE(nextWithTab(l_Config.findChild<QPlainTextEdit*>()), findButton(l_Config, "Cancel"));
}

void TestNoteConfiguration::okAndCancel()
{
    NoteConfiguration l_Config;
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

void TestNoteConfiguration::noListener()
{
    // The configured item may have been deleted meanwhile
    NoteConfiguration l_Config;
    I_ConfigurationContent_listener = nullptr;

    l_Config.OKPressed();
    l_Config.CancelPressed();
}
