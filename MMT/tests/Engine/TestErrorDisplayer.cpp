#include <TestErrorDisplayer.h>

#include <QApplication>
#include <QClipboard>

#include <Engine/ErrorDisplayer.h>

#include <tests/stubs/CommonGraphics/ConfigWidgetStub.h>
#include <tests/stubs/WidgetFinder.h>

QTEST_MAIN(TestErrorDisplayer)

static bool hasLabel(const QString& p_Text)
{
    for( QLabel* i_label: ConfigWidget_lastOpened->findChildren<QLabel*>() )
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

    QVERIFY(nullptr != ConfigWidget_lastOpened);
    QVERIFY(hasLabel("Title"));
    QVERIFY(hasLabel("Text"));

    // The same widget is used for all errors
    I_ConfigurationContent* l_First = ConfigWidget_lastOpened;
    ErrorDisplayer::displayError("Other title", "Other text");
    QCOMPARE(ConfigWidget_lastOpened, l_First);
    QVERIFY(hasLabel("Other title"));
    QVERIFY(hasLabel("Other text"));
    QVERIFY(!hasLabel("Title"));
}

void TestErrorDisplayer::okClosesConfiguration()
{
    ErrorDisplayer::displayError("Title", "Text");

    ConfigWidget_lastOpened->setFocusOnFirstZone();
    QCOMPARE(ConfigWidget_lastOpened->focusWidget(), findButton(*ConfigWidget_lastOpened, "OK"));

    ConfigWidget_closeCount = 0U;
    findButton(*ConfigWidget_lastOpened, "OK")->click();
    QCOMPARE(ConfigWidget_closeCount, 1U);
}

void TestErrorDisplayer::copyToClipboard()
{
    ErrorDisplayer::displayError("Title", "Something to report");

    findButton(*ConfigWidget_lastOpened, "Copy Error")->click();

    QCOMPARE(QApplication::clipboard()->text(), QString("Something to report"));
}
