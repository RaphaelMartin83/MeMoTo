#include <TestExternalClassConfiguration.h>

#include <ConfigurationContexts/ExternalClassConfiguration.h>

#include <tests/stubs/CommonGraphics/ConfigLineEditStub.h>
#include <tests/stubs/Engine/I_ConfigurationContentStub.h>
#include <tests/stubs/Engine/InstanceLauncherStub.h>
#include <tests/stubs/MeMoToApplicationStub.h>
#include <tests/stubs/WidgetFinder.h>

QTEST_MAIN(TestExternalClassConfiguration)

void TestExternalClassConfiguration::fields()
{
    ExternalClassConfiguration l_Config;
    l_Config.setName("MyClass");
    l_Config.setRoot("ROOT");
    l_Config.setPath("doc/");
    l_Config.setColor("red");
    l_Config.setContentToHide(true);

    QCOMPARE(l_Config.getName(), QString("MyClass"));
    QCOMPARE(l_Config.getRoot(), QString("ROOT"));
    QCOMPARE(l_Config.getPath(), QString("doc/"));
    QCOMPARE(l_Config.getColor(), QColor(Qt::red));
    QVERIFY(l_Config.isContentToHide());

    QCOMPARE(findUnderLabel<QLineEdit>(l_Config, "Root:")->text(), QString("ROOT"));
    QCOMPARE(findUnderLabel<QLineEdit>(l_Config, "Path:")->text(), QString("doc/"));
}

void TestExternalClassConfiguration::resolvedPath_data()
{
    qputenv("MEMOTO_TEST_ROOT", "/from/env");

    QTest::addColumn<QString>("root");
    QTest::addColumn<QString>("path");
    QTest::addColumn<QString>("expected");

    const QString l_Sep = QDir::separator();
    QTest::newRow("no root") << "" << "doc/" << "doc/MyClass.memoto";
    QTest::newRow("root is a folder") << "/root" << "doc/" << "/root" + l_Sep + "doc/MyClass.memoto";
    QTest::newRow("root is a variable") << "MEMOTO_TEST_ROOT" << "doc/" << "/from/env" + l_Sep + "doc/MyClass.memoto";
    QTest::newRow("path is a file") << "" << "doc/Other.memoto" << "doc/Other.memoto";
}
void TestExternalClassConfiguration::resolvedPath()
{
    QFETCH(QString, root);
    QFETCH(QString, path);
    QFETCH(QString, expected);

    QCOMPARE(ExternalClassConfiguration::getResolvedPath(root, path, "MyClass"), expected);
}

void TestExternalClassConfiguration::openStartsNewInstance()
{
    ExternalClassConfiguration l_Config;
    l_Config.setName("MyClass");
    l_Config.setPath("doc/");

    InstanceLauncher_count = 0U;
    findButton(l_Config, "Open")->click();

    QCOMPARE(InstanceLauncher_count, 1U);
    QCOMPARE(InstanceLauncher_lastArguments, QStringList() << "doc/MyClass.memoto"
             << "--focus-on" << "MyClass" << "--default-diagram" << "ClassDiagram");
}

void TestExternalClassConfiguration::focus()
{
    ExternalClassConfiguration l_Config;
    l_Config.setName("MyClass");
    l_Config.setFocusOnFirstZone();
    QCOMPARE(findUnderLabel<QLineEdit>(l_Config, "Name:")->selectedText(), QString("MyClass"));
}

void TestExternalClassConfiguration::okAndCancel()
{
    ExternalClassConfiguration l_Config;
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

void TestExternalClassConfiguration::noListener()
{
    // The configured item may have been deleted meanwhile
    ExternalClassConfiguration l_Config;
    I_ConfigurationContent_listener = nullptr;

    l_Config.OKPressed();
    l_Config.CancelPressed();
}

void TestExternalClassConfiguration::colorWithoutName()
{
    ExternalClassConfiguration l_Config;
    l_Config.setColor("#ff9966");
    QCOMPARE(l_Config.getColor(), QColor(255, 153, 102));
}
