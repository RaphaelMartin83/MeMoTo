#include <TestExportConfiguration.h>

#include <ConfigurationContexts/ExportConfiguration.h>

#include <tests/stubs/CommonGraphics/ConfigLineEditStub.h>
#include <tests/stubs/MeMoToApplicationStub.h>
#include <tests/stubs/WidgetFinder.h>

#include <QTemporaryDir>

QTEST_MAIN(TestExportConfiguration)

void TestExportConfiguration::filePathAndName()
{
    ExportConfiguration l_Config;
    l_Config.setPath("/some/where");
    l_Config.setFileName("MyClass");

    QCOMPARE(l_Config.getFilePathAndName(), QString("/some/where") + QDir::separator() + "MyClass.svg");
}

void TestExportConfiguration::formats_data()
{
    QTest::addColumn<QString>("text");
    QTest::addColumn<ExportFormat>("format");
    QTest::addColumn<QString>("file");
    QTest::newRow("mermaid") << "mermaid" << ExportFormat::MERMAID << "MyClass.mmd";
    QTest::newRow("svg") << "svg" << ExportFormat::SVG << "MyClass.svg";
}
void TestExportConfiguration::formats()
{
    QFETCH(QString, text);
    QFETCH(ExportFormat, format);
    QFETCH(QString, file);

    QTemporaryDir l_Dir;
    ExportConfiguration l_Config;
    l_Config.registerConfigListener(this);
    l_Config.setPath(l_Dir.path());
    l_Config.setFileName("MyClass");
    QComboBox* l_Formats = findUnderLabel<QComboBox>(l_Config, "Format:");
    QVERIFY(nullptr != l_Formats);
    QCOMPARE(l_Formats->count(), 2);
    QCOMPARE(l_Formats->currentText(), QString("svg"));
    m_Selected.clear();

    // Going through the other one: the extension has to follow
    l_Formats->setCurrentText("mermaid");
    l_Formats->setCurrentText(text);
    findButton(l_Config, "OK")->click();

    QCOMPARE(m_Selected, QStringList(l_Dir.path() + QDir::separator() + file));
    QVERIFY(format == m_Format);
}

void TestExportConfiguration::ok()
{
    QTemporaryDir l_Dir;
    ExportConfiguration l_Config;
    l_Config.registerConfigListener(this);
    l_Config.setPath(l_Dir.path());
    l_Config.setFileName("MyClass");
    m_Selected.clear();

    findButton(l_Config, "OK")->click();
    l_Config.enterPressed();

    const QString l_Expected = l_Dir.path() + QDir::separator() + "MyClass.svg";
    QCOMPARE(m_Selected, QStringList() << l_Expected << l_Expected);
}

void TestExportConfiguration::okWithMissingFolder()
{
    QTemporaryDir l_Dir;
    ExportConfiguration l_Config;
    l_Config.registerConfigListener(this);
    l_Config.setPath(l_Dir.filePath("missing"));
    m_Selected.clear();

    l_Config.OKPressed();

    QVERIFY(m_Selected.isEmpty());
}

void TestExportConfiguration::cancel()
{
    ExportConfiguration l_Config;
    l_Config.registerConfigListener(this);
    m_cancelCount = 0U;

    findButton(l_Config, "Cancel")->click();
    l_Config.escapePressed();

    QCOMPARE(m_cancelCount, 2U);
}

void TestExportConfiguration::noListener()
{
    QTemporaryDir l_Dir;
    ExportConfiguration l_Config;
    l_Config.setPath(l_Dir.path());

    l_Config.OKPressed();
    l_Config.CancelPressed();
}

void TestExportConfiguration::writtenPath()
{
    QTemporaryDir l_Dir;
    ExportConfiguration l_Config;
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

void TestExportConfiguration::selectedPath()
{
    QTemporaryDir l_Dir;
    ExportConfiguration l_Config;
    QTreeView* l_Tree = l_Config.findChild<QTreeView*>();
    QFileSystemModel* l_Model = static_cast<QFileSystemModel*>(l_Tree->model());

    emit l_Tree->clicked(l_Model->index(l_Dir.path()));

    QCOMPARE(findUnderLabel<QLineEdit>(l_Config, "Path:")->text(), l_Dir.path());
}

void TestExportConfiguration::focus()
{
    ExportConfiguration l_Config;
    l_Config.setFocusOnFirstZone();
    QCOMPARE(l_Config.focusWidget(), findUnderLabel<QLineEdit>(l_Config, "Name: (without extension)"));
}

void TestExportConfiguration::tabOrder()
{
    ExportConfiguration l_Config;
    QLineEdit* l_Name = findUnderLabel<QLineEdit>(l_Config, "Name: (without extension)");
    QCOMPARE(nextWithTab(findUnderLabel<QComboBox>(l_Config, "Format:")), l_Name);
    QCOMPARE(nextWithTab(l_Name), findUnderLabel<QLineEdit>(l_Config, "Path:"));
    QCOMPARE(nextWithTab(findButton(l_Config, "OK")), findButton(l_Config, "Cancel"));
}
