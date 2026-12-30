#include <TestErrorDisplayer.h>

#include <QApplication>
#include <QClipboard>

#include <Engine/ErrorDisplayer.h>

#include <tests/stubs/Engine/ConfigurationDisplayerStub.h>
#include <tests/stubs/WidgetFinder.h>

QTEST_MAIN(TestErrorDisplayer)

static ConfigurationDisplayerStub s_Displayer;

static bool hasLabel(const QString& p_Text)
{
    for( QLabel* i_label: s_Displayer.m_LastOpened->findChildren<QLabel*>() )
    {
        if( p_Text == i_label->text() )
        {
            return true;
        }
    }
    return false;
}

void TestErrorDisplayer::displayError()
{
    ErrorDisplayer::displayError("Title", "Text");

    QVERIFY(nullptr != s_Displayer.m_LastOpened);
    QVERIFY(hasLabel("Title"));
    QVERIFY(hasLabel("Text"));

    // The same widget is used for all errors
    I_ConfigurationContent* l_First = s_Displayer.m_LastOpened;
    ErrorDisplayer::displayError("Other title", "Other text");
    QCOMPARE(s_Displayer.m_LastOpened, l_First);
    QVERIFY(hasLabel("Other title"));
    QVERIFY(hasLabel("Other text"));
    QVERIFY(!hasLabel("Title"));
}

void TestErrorDisplayer::okClosesConfiguration()
{
    ErrorDisplayer::displayError("Title", "Text");

    s_Displayer.m_LastOpened->setFocusOnFirstZone();
    QCOMPARE(s_Displayer.m_LastOpened->focusWidget(), findButton(*s_Displayer.m_LastOpened, "OK"));

    s_Displayer.m_closeCount = 0U;
    findButton(*s_Displayer.m_LastOpened, "OK")->click();
    QCOMPARE(s_Displayer.m_closeCount, 1U);
}

void TestErrorDisplayer::copyToClipboard()
{
    ErrorDisplayer::displayError("Title", "Something to report");

    findButton(*s_Displayer.m_LastOpened, "Copy Error")->click();

    QCOMPARE(QApplication::clipboard()->text(), QString("Something to report"));
}
