#include <TestNamespaceConfiguration.h>

#include <ConfigurationContexts/NamespaceConfiguration.h>

#include <tests/stubs/CommonGraphics/ConfigLineEditStub.h>
#include <tests/stubs/Engine/I_ConfigurationContentStub.h>
#include <tests/stubs/WidgetFinder.h>

QTEST_MAIN(TestNamespaceConfiguration)

void TestNamespaceConfiguration::fields()
{
    NamespaceConfiguration l_Config;
    l_Config.setName("Farm");
    QCOMPARE(l_Config.getName(), QString("Farm"));
    QCOMPARE(findUnderLabel<QLineEdit>(l_Config, "Name:")->text(), QString("Farm"));

    l_Config.setColor("red");
    QCOMPARE(l_Config.getColor(), QColor(Qt::red));
    // Unknown colors are not selectable
    l_Config.setColor("not a color");
    QCOMPARE(l_Config.getColor(), QColor(Qt::red));
    // Those without name are
    l_Config.setColor("#ff9966");
    QCOMPARE(l_Config.getColor(), QColor(255, 153, 102));
}

void TestNamespaceConfiguration::focus()
{
    NamespaceConfiguration l_Config;
    l_Config.setName("Farm");
    l_Config.setFocusOnFirstZone();
    QCOMPARE(findUnderLabel<QLineEdit>(l_Config, "Name:")->selectedText(), QString("Farm"));
}

void TestNamespaceConfiguration::staysAtTheTop()
{
    // Whatever the height of the window
    NamespaceConfiguration l_Config;
    l_Config.resize(l_Config.sizeHint());
    l_Config.show();
    const int l_bottom = findButton(l_Config, "OK")->geometry().bottom();
    l_Config.resize(l_Config.width(), 1000);
    QCoreApplication::processEvents();
    QVERIFY(findButton(l_Config, "OK")->geometry().bottom() <= l_bottom);
}

void TestNamespaceConfiguration::okAndCancel()
{
    NamespaceConfiguration l_Config;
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

void TestNamespaceConfiguration::noListener()
{
    // The configured item may have been deleted meanwhile
    NamespaceConfiguration l_Config;
    I_ConfigurationContent_listener = nullptr;

    l_Config.OKPressed();
    l_Config.CancelPressed();
}
