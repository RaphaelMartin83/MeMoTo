#include <TestLoadFileConfiguration.h>

#include <ConfigurationContexts/LoadFileConfiguration.h>

#include <tests/stubs/CommonGraphics/ConfigLineEditStub.h>
#include <tests/stubs/MeMoToApplicationStub.h>
#include <tests/stubs/WidgetFinder.h>

QTEST_MAIN(TestLoadFileConfiguration)

QString TestLoadFileConfiguration::createFile(const QString& p_Name)
{
    QFile l_File(m_Dir.filePath(p_Name));
    if( !l_File.open(QIODevice::WriteOnly) )
    {
        qFatal("Cannot create test file");
    }
    return l_File.fileName();
}

void TestLoadFileConfiguration::init()
{
    m_Selected.clear();
    m_cancelCount = 0U;
}

void TestLoadFileConfiguration::ok()
{
    const QString l_File = this->createFile("sample.memoto");
    LoadFileConfiguration l_Config;
    l_Config.registerConfigListener(this);
    l_Config.setFilePathAndName(l_File);
    QCOMPARE(l_Config.getFilePathAndName(), l_File);

    findButton(l_Config, "OK")->click();
    l_Config.enterPressed();

    QCOMPARE(m_Selected, QStringList() << l_File << l_File);
}

void TestLoadFileConfiguration::okOnlyWithMemotoFiles_data()
{
    QTest::addColumn<QString>("path");
    QTest::newRow("missing file") << m_Dir.filePath("missing.memoto");
    QTest::newRow("folder") << m_Dir.path();
    QTest::newRow("bad extension") << this->createFile("sample.txt");
}
void TestLoadFileConfiguration::okOnlyWithMemotoFiles()
{
    QFETCH(QString, path);
    LoadFileConfiguration l_Config;
    l_Config.registerConfigListener(this);
    l_Config.setFilePathAndName(path);

    l_Config.OKPressed();

    QVERIFY(m_Selected.isEmpty());
}

void TestLoadFileConfiguration::cancel()
{
    LoadFileConfiguration l_Config;
    l_Config.registerConfigListener(this);

    findButton(l_Config, "Cancel")->click();
    l_Config.escapePressed();

    QCOMPARE(m_cancelCount, 2U);
}

void TestLoadFileConfiguration::noListener()
{
    LoadFileConfiguration l_Config;
    l_Config.setFilePathAndName(this->createFile("sample.memoto"));

    l_Config.OKPressed();
    l_Config.CancelPressed();
}

void TestLoadFileConfiguration::writtenPath()
{
    const QString l_File = this->createFile("sample.memoto");
    LoadFileConfiguration l_Config;
    QLineEdit* l_Edit = l_Config.findChild<QLineEdit*>();

    l_Edit->clear();
    QTest::keyClicks(l_Edit, l_File.chopped(1));
    QCOMPARE(l_Edit->styleSheet(), QString("color: red"));

    QTest::keyClicks(l_Edit, l_File.right(1));
    QCOMPARE(l_Edit->text(), l_File);
    QCOMPARE(l_Edit->styleSheet(), QString("color: black"));
}

void TestLoadFileConfiguration::selectedPath()
{
    const QString l_File = this->createFile("sample.memoto");
    LoadFileConfiguration l_Config;
    QLineEdit* l_Edit = l_Config.findChild<QLineEdit*>();
    QTreeView* l_Tree = l_Config.findChild<QTreeView*>();
    QFileSystemModel* l_Model = static_cast<QFileSystemModel*>(l_Tree->model());

    emit l_Tree->clicked(l_Model->index(m_Dir.path()));
    QCOMPARE(l_Edit->text(), m_Dir.path());
    QCOMPARE(l_Edit->styleSheet(), QString("color: red"));

    emit l_Tree->clicked(l_Model->index(l_File));
    QCOMPARE(l_Edit->text(), l_File);
    QCOMPARE(l_Edit->styleSheet(), QString(""));
}

void TestLoadFileConfiguration::focus()
{
    LoadFileConfiguration l_Config;
    l_Config.setFocusOnFirstZone();
    QCOMPARE(l_Config.focusWidget(), l_Config.findChild<QLineEdit*>());
}
