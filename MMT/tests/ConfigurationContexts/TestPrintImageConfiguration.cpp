#include <TestPrintImageConfiguration.h>

#include <ConfigurationContexts/PrintImageConfiguration.h>

#include <tests/stubs/CommonGraphics/ConfigLineEditStub.h>
#include <tests/stubs/MeMoToApplicationStub.h>
#include <tests/stubs/WidgetFinder.h>

#include <QTemporaryDir>

QTEST_MAIN(TestPrintImageConfiguration)

void TestPrintImageConfiguration::filePathAndName()
{
    PrintImageConfiguration l_Config;
    l_Config.setPath("/some/where");
    l_Config.setFileName("MyClass");

    QCOMPARE(l_Config.getFilePathAndName(), QString("/some/where") + QDir::separator() + "MyClass.svg");
}

void TestPrintImageConfiguration::ok()
{
    QTemporaryDir l_Dir;
    PrintImageConfiguration l_Config;
    l_Config.registerConfigListener(this);
    l_Config.setPath(l_Dir.path());
    l_Config.setFileName("MyClass");
    m_Selected.clear();

    findButton(l_Config, "OK")->click();
    l_Config.enterPressed();

    const QString l_Expected = l_Dir.path() + QDir::separator() + "MyClass.svg";
    QCOMPARE(m_Selected, QStringList() << l_Expected << l_Expected);
}

void TestPrintImageConfiguration::okWithMissingFolder()
{
    QTemporaryDir l_Dir;
    PrintImageConfiguration l_Config;
    l_Config.registerConfigListener(this);
    l_Config.setPath(l_Dir.filePath("missing"));
    m_Selected.clear();

    l_Config.OKPressed();

    QVERIFY(m_Selected.isEmpty());
}

void TestPrintImageConfiguration::cancel()
{
    PrintImageConfiguration l_Config;
    l_Config.registerConfigListener(this);
    m_cancelCount = 0U;

    findButton(l_Config, "Cancel")->click();
    l_Config.escapePressed();

    QCOMPARE(m_cancelCount, 2U);
}

void TestPrintImageConfiguration::noListener()
{
    QTemporaryDir l_Dir;
    PrintImageConfiguration l_Config;
    l_Config.setPath(l_Dir.path());

    l_Config.OKPressed();
    l_Config.CancelPressed();
}

void TestPrintImageConfiguration::writtenPath()
{
    QTemporaryDir l_Dir;
    PrintImageConfiguration l_Config;
    QLineEdit* l_PathEdit = findUnderLabel<QLineEdit>(l_Config, "Path:");

    // The user is warned when the folder does not exist
    l_PathEdit->clear();
    QTest::keyClicks(l_PathEdit, l_Dir.filePath("missing"));
    QCOMPARE(l_PathEdit->styleSheet(), QString("color: red"));

    l_PathEdit->clear();
    QTest::keyClicks(l_PathEdit, l_Dir.path());
    QCOMPARE(l_PathEdit->styleSheet(), QString(""));

    // And the browser follows
    QTreeView* l_Tree = l_Config.findChild<QTreeView*>();
    QFileSystemModel* l_Model = static_cast<QFileSystemModel*>(l_Tree->model());
    QCOMPARE(l_Model->filePath(l_Tree->currentIndex()), l_Dir.path());
}

void TestPrintImageConfiguration::selectedPath()
{
    QTemporaryDir l_Dir;
    PrintImageConfiguration l_Config;
    QTreeView* l_Tree = l_Config.findChild<QTreeView*>();
    QFileSystemModel* l_Model = static_cast<QFileSystemModel*>(l_Tree->model());

    emit l_Tree->clicked(l_Model->index(l_Dir.path()));

    QCOMPARE(findUnderLabel<QLineEdit>(l_Config, "Path:")->text(), l_Dir.path());
}

void TestPrintImageConfiguration::focus()
{
    PrintImageConfiguration l_Config;
    l_Config.setFocusOnFirstZone();
    QCOMPARE(l_Config.focusWidget(), findUnderLabel<QLineEdit>(l_Config, "Name: (without extension)"));
}
