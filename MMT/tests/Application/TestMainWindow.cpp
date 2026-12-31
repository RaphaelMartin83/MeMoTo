#include <TestMainWindow.h>

#include <QMimeData>
#include <QTemporaryDir>
#include <QTemporaryFile>

#include <CommonGraphics/ConfigWidget.h>
#include <ConfigurationContexts/CloseWithoutSavingConfiguration.h>
#include <ConfigurationContexts/ExportConfiguration.h>
#include <ConfigurationContexts/FindConfiguration.h>
#include <ConfigurationContexts/ImportConfiguration.h>
#include <ConfigurationContexts/LoadFileConfiguration.h>
#include <ConfigurationContexts/SaveFileConfiguration.h>
#include <ConfigurationContexts/SharingConfiguration.h>
#include <Engine/ErrorDisplayer.h>
#include <MainWindow.h>
#include <QScrollBar>

#include <ToolBoxScenes/ClassToolBoxScene.h>
#include <ToolBoxScenes/SMToolBoxScene.h>

#include <tests/stubs/Engine/FakeDiagram.h>
#include <tests/stubs/Engine/InstanceLauncherStub.h>
#include <tests/stubs/WidgetFinder.h>

QTEST_MAIN(TestMainWindow)

class FakeFileManager: public I_FileManager
{
public:
    virtual bool hasChangesUnsaved() const { return m_hasChanges; }
    virtual bool saveDiagrams() { m_saveCount++; return m_isWorking; }
    virtual bool loadDiagrams() { m_loadCount++; return m_isWorking; }
    virtual int importMermaid(const QString& p_FileName) { m_Imported.append(p_FileName); return m_isWorking ? 1 : -1; }
    virtual void setFileName(const QString& p_FileName) { m_FileName = p_FileName; }
    virtual const QString& getFileName() const { return m_FileName; }

    bool m_hasChanges = false;
    bool m_isWorking = true;
    unsigned int m_saveCount = 0U;
    unsigned int m_loadCount = 0U;
    QString m_FileName;
    QStringList m_Imported;
};

class FakeListener: public I_MainWindowListener
{
public:
    virtual void closeAsked() { m_closeCount++; }
    unsigned int m_closeCount = 0U;
};

class FirstDiagram: public FakeDiagram<SMToolBoxScene>
{
    virtual QString getDiagramString() { return "First"; }
    virtual QString toMermaid() const { return "first diagram"; }
};
class SecondDiagram: public FakeDiagram<ClassToolBoxScene>
{
    virtual QString getDiagramString() { return "Second"; }
};

// Configurations keep a pointer on the first window created, so there is only one for all the tests
static MainWindow* s_Window = nullptr;
static FirstDiagram* s_First = nullptr;
static SecondDiagram* s_Second = nullptr;
static FakeFileManager s_FileManager;
static FakeListener s_Listener;

// Returns the configuration currently opened
template <class CONFIGURATION> CONFIGURATION* opened()
{
    const QLayout* l_Layout = ConfigWidget::getInstance().layout();
    return (0 != l_Layout->count()) ? dynamic_cast<CONFIGURATION*>(l_Layout->itemAt(0)->widget()) : nullptr;
}

static void triggerMenu(const QString& p_Text)
{
    for( QAction* i_menu: s_Window->menuBar()->actions() )
    {
        for( QAction* i_action: i_menu->menu()->actions() )
        {
            if( p_Text == i_action->text() )
            {
                i_action->trigger();
                return;
            }
        }
    }
    QFAIL(qPrintable("No menu called " + p_Text));
}

static void pressShortcut(QKeySequence::StandardKey p_Key)
{
    const QList<QKeySequence> l_Bindings = QKeySequence::keyBindings(p_Key);
    QVERIFY(!l_Bindings.isEmpty());
    const QKeyCombination l_Keys = l_Bindings.first()[0];
    QTest::keyClick(s_Window, l_Keys.key(), l_Keys.keyboardModifiers());
}

static QGraphicsView* findToolBoxView()
{
    QGraphicsView* l_Ret = nullptr;
    for( QGraphicsView* i_view: s_Window->findChildren<QGraphicsView*>() )
    {
        l_Ret = (nullptr == dynamic_cast<DiagramGraphicsView*>(i_view)) ? i_view : l_Ret;
    }
    return l_Ret;
}

void TestMainWindow::initTestCase()
{
    s_Window = new MainWindow();
    s_Window->initGUI(QIcon());
    s_Window->registerFileManager(&s_FileManager);
    s_Window->registerListener(&s_Listener);
    s_First = new FirstDiagram();
    s_Second = new SecondDiagram();
    s_Window->addDiagram(s_First);
    s_Window->addDiagram(s_Second);
    s_Window->show();
}

void TestMainWindow::init()
{
    s_FileManager = FakeFileManager();
    s_Listener = FakeListener();
    InstanceLauncher_count = 0U;
    InstanceLauncher_lastArguments.clear();
    while( opened<QWidget>() )
    {
        ConfigWidget::close();
    }
    s_First->clearAll();
    s_Second->clearAll();
    s_Window->switchToContext(0U, true);
    s_First->selectToolByID(0U);
}

void TestMainWindow::cleanupTestCase()
{
    delete s_Window;
}

void TestMainWindow::title()
{
    s_Window->updateTitle();
    QCOMPARE(s_Window->windowTitle(), QString("MeMoTo (First)"));

    s_FileManager.m_hasChanges = true;
    s_FileManager.m_FileName = "diagram.memoto";
    s_Window->updateTitle();
    QCOMPARE(s_Window->windowTitle(), QString("MeMoTo on diagram.memoto (First)*"));

    // End of the path is the most interesting
    s_FileManager.m_hasChanges = false;
    s_FileManager.m_FileName = QString(200, 'a') + QString(100, 'b');
    s_Window->updateTitle();
    QCOMPARE(s_Window->windowTitle(), "MeMoTo on .." + QString(100, 'b') + " (First)");
}

void TestMainWindow::exportToSvg()
{
    // The save configuration has been opened before
    triggerMenu("Save");
    s_Window->fileSavingCanceled();

    QTemporaryDir l_Dir;
    triggerMenu("Export...");
    ExportConfiguration* l_Config = opened<ExportConfiguration>();
    QVERIFY(nullptr != l_Config);
    QVERIFY(l_Config->getFilePathAndName().contains("First"));

    s_Window->exportCanceled();
    QVERIFY(nullptr == opened<ExportConfiguration>());

    pressShortcut(QKeySequence::Print);
    QVERIFY(nullptr != opened<ExportConfiguration>());
    s_Window->fileSelectedForExport(ExportFormat::SVG, l_Dir.filePath("diagram.svg"));
    QVERIFY(nullptr == opened<ExportConfiguration>());
    QVERIFY(QFile::exists(l_Dir.filePath("diagram.svg")));

    // The user is told when it fails
    s_Window->fileSelectedForExport(ExportFormat::SVG, l_Dir.filePath("missing/diagram.svg"));
    QVERIFY(nullptr != opened<ErrorDisplayer>());
}

void TestMainWindow::exportKnownFile()
{
    // Image is proposed next to the diagram, which is not saved
    s_FileManager.m_FileName = "/some/where/diagram.memoto";
    triggerMenu("Export...");
    ExportConfiguration* l_Config = opened<ExportConfiguration>();
    QVERIFY(nullptr != l_Config);
    QCOMPARE(QDir::cleanPath(l_Config->getFilePathAndName()), QDir::cleanPath(QDir("/some/where").absoluteFilePath("diagramFirst.svg")));
    QCOMPARE(s_FileManager.m_saveCount, 0U);
}

void TestMainWindow::exportToMermaid()
{
    QTemporaryDir l_Dir;
    s_FileManager.m_FileName = l_Dir.filePath("diagram.memoto");
    triggerMenu("Export...");
    ExportConfiguration* l_Config = opened<ExportConfiguration>();
    QVERIFY(nullptr != l_Config);
    QComboBox* l_Formats = findUnderLabel<QComboBox>(*l_Config, "Format:");
    l_Formats->setCurrentText("mermaid");
    const QString l_File = l_Dir.filePath("diagramFirst.mmd");
    QCOMPARE(QDir::cleanPath(l_Config->getFilePathAndName()), QDir::cleanPath(l_File));

    findButton(*l_Config, "Cancel")->click();
    QVERIFY(nullptr == opened<QWidget>());
    QVERIFY(!QFile::exists(l_File));

    triggerMenu("Export...");
    findButton(*l_Config, "OK")->click();
    QVERIFY(nullptr == opened<QWidget>());
    QFile l_Exported(l_File);
    QVERIFY(l_Exported.open(QIODevice::ReadOnly));
    QCOMPARE(l_Exported.readAll(), QByteArray("first diagram"));

    // This one does not exist in mermaid: the user is told
    s_Window->switchToContext(1U);
    triggerMenu("Export...");
    findButton(*l_Config, "OK")->click();
    QVERIFY(nullptr != opened<ErrorDisplayer>());
    QVERIFY(!QFile::exists(l_Dir.filePath("diagramSecond.mmd")));

    // The form is the same for all the tests
    l_Formats->setCurrentText("svg");
}

void TestMainWindow::toolsAreVisible()
{
    // Even when there are too many of them for the height of the window
    const QGraphicsView* l_ToolBoxView = findToolBoxView();
    const QSize l_Size = s_Window->size();
    s_Window->resize(s_Window->minimumSizeHint());
    for( unsigned int i_diagram: {0U, 1U} )
    {
        s_Window->switchToContext(i_diagram, true);
        QTRY_VERIFY(l_ToolBoxView->verticalScrollBar()->isVisible());
        // With some space around them
        QVERIFY(l_ToolBoxView->viewport()->width() >= l_ToolBoxView->sceneRect().width() + 10);
        QVERIFY(!l_ToolBoxView->horizontalScrollBar()->isVisible());
    }
    s_Window->resize(l_Size);
}

void TestMainWindow::toolsStartAtTheTop()
{
    const QScrollBar* l_Bar = findToolBoxView()->verticalScrollBar();
    const QSize l_Size = s_Window->size();
    s_Window->resize(s_Window->minimumSizeHint());
    for( unsigned int i_diagram: {0U, 1U} )
    {
        findToolBoxView()->verticalScrollBar()->setValue(l_Bar->maximum());
        s_Window->switchToContext(i_diagram, true);
        QTRY_VERIFY(l_Bar->isVisible());
        QCOMPARE(l_Bar->value(), l_Bar->minimum());
    }
    s_Window->resize(l_Size);
}

void TestMainWindow::selectedToolIsVisible()
{
    // Its frame is not cut, even around the first and the last ones
    QGraphicsView* l_ToolBoxView = findToolBoxView();
    QScrollBar* l_Bar = l_ToolBoxView->verticalScrollBar();
    I_DiagramContainer* l_Diagrams[] = {s_First, s_Second};
    for( unsigned int i_diagram: {0U, 1U} )
    {
        s_Window->switchToContext(i_diagram, true);
        I_ToolBox* l_ToolBox = l_Diagrams[i_diagram]->getToolBox();
        for( bool i_isFirst: {true, false} )
        {
            const int l_tool = i_isFirst ? 0 : (l_ToolBox->getToolsQuantity() - 1);
            l_ToolBox->selectByID(l_tool);
            l_Bar->setValue(i_isFirst ? l_Bar->minimum() : l_Bar->maximum());
            const QRect l_Frame = l_ToolBoxView->mapFromScene(QRectF(10, l_tool*80, 80, 80)).boundingRect();
            QVERIFY(l_ToolBoxView->viewport()->rect().contains(l_Frame.adjusted(-5, -5, 5, 5)));
        }
        l_ToolBox->selectByID(0U);
    }
}

void TestMainWindow::switchDiagram()
{
    const QGraphicsView* l_ToolBoxView = findToolBoxView();
    QCOMPARE(s_Window->getCurrentDiagram(), static_cast<I_DiagramContainer*>(s_First));
    QCOMPARE(l_ToolBoxView->scene(), static_cast<QGraphicsScene*>(s_First->getToolBox()));

    QTest::mousePress(findButton(*s_Window, "->"), Qt::LeftButton);
    QCOMPARE(s_Window->getCurrentDiagram(), static_cast<I_DiagramContainer*>(s_Second));
    QCOMPARE(l_ToolBoxView->scene(), static_cast<QGraphicsScene*>(s_Second->getToolBox()));
    QCOMPARE(s_Second->getView()->scene(), static_cast<QGraphicsScene*>(s_Second));
    QCOMPARE(s_Window->windowTitle(), QString("MeMoTo (Second)"));

    // Loops in both ways
    QTest::mousePress(findButton(*s_Window, "->"), Qt::LeftButton);
    QCOMPARE(s_Window->getCurrentDiagram(), static_cast<I_DiagramContainer*>(s_First));
    QTest::mousePress(findButton(*s_Window, "<-"), Qt::LeftButton);
    QCOMPARE(s_Window->getCurrentDiagram(), static_cast<I_DiagramContainer*>(s_Second));
    QTest::mousePress(findButton(*s_Window, "<-"), Qt::LeftButton);
    QCOMPARE(s_Window->getCurrentDiagram(), static_cast<I_DiagramContainer*>(s_First));

    QTest::keyClick(s_Window, Qt::Key_Tab, Qt::ControlModifier);
    QCOMPARE(s_Window->getCurrentDiagram(), static_cast<I_DiagramContainer*>(s_Second));
}

void TestMainWindow::switchDiagramKeys_data()
{
    QTest::addColumn<int>("key");
    QTest::addColumn<bool>("isFirst");
    QTest::newRow("F1") << int(Qt::Key_F1) << true;
    // Limited to the last diagram
    for( int i_key = Qt::Key_F2; i_key <= Qt::Key_F12; i_key++ )
    {
        QTest::addRow("F%d", i_key - Qt::Key_F1 + 1) << i_key << false;
    }
}
void TestMainWindow::switchDiagramKeys()
{
    QFETCH(int, key);
    QFETCH(bool, isFirst);
    s_Window->switchToContext(isFirst ? 1U : 0U);

    QTest::keyClick(s_Window, Qt::Key(key), Qt::AltModifier);

    QCOMPARE(s_Window->getCurrentDiagram() == s_First, isFirst);
}

void TestMainWindow::toolKeys_data()
{
    QTest::addColumn<int>("key");
    QTest::addColumn<int>("expected");
    for( int i_tool = 0; i_tool < 12; i_tool++ )
    {
        // There are 11 tools
        QTest::addRow("F%d", i_tool + 1) << Qt::Key_F1 + i_tool << qMin(i_tool, 10);
    }
}
void TestMainWindow::toolKeys()
{
    QFETCH(int, key);
    QFETCH(int, expected);
    s_Window->switchToContext(1U);
    s_Second->selectToolByID((0 == expected) ? 1U : 0U);

    QTest::keyClick(s_Window, Qt::Key(key));

    QCOMPARE(int(s_Second->getToolBox()->getCurrentToolID()), expected);
}

void TestMainWindow::saveNewFile()
{
    // The user has to choose the file
    pressShortcut(QKeySequence::Save);
    QVERIFY(nullptr != opened<SaveFileConfiguration>());
    QCOMPARE(s_FileManager.m_saveCount, 0U);

    s_Window->fileSelectedForSaving("diagram.memoto");
    QVERIFY(nullptr == opened<SaveFileConfiguration>());
    QCOMPARE(s_FileManager.m_saveCount, 1U);
    QCOMPARE(s_FileManager.m_FileName, QString("diagram.memoto"));
    QCOMPARE(s_Window->windowTitle(), QString("MeMoTo on diagram.memoto (First)"));
}

void TestMainWindow::saveKnownFile()
{
    s_FileManager.m_FileName = "diagram.memoto";
    triggerMenu("Save");
    pressShortcut(QKeySequence::Save);
    QCOMPARE(s_FileManager.m_saveCount, 2U);
    QVERIFY(nullptr == opened<SaveFileConfiguration>());
}

void TestMainWindow::saveAs()
{
    s_FileManager.m_FileName = "diagram.memoto";
    triggerMenu("Save as");
    QCOMPARE(s_FileManager.m_saveCount, 0U);
    QVERIFY(nullptr != opened<SaveFileConfiguration>());
}

void TestMainWindow::saveFailure()
{
    s_FileManager.m_FileName = "diagram.memoto";
    s_FileManager.m_isWorking = false;
    triggerMenu("Save as");
    s_Window->fileSelectedForSaving("other.memoto");

    // Next save goes to the file which works
    QCOMPARE(s_FileManager.m_saveCount, 1U);
    QCOMPARE(s_FileManager.m_FileName, QString("diagram.memoto"));
    QCOMPARE(s_Window->windowTitle(), QString("MeMoTo on diagram.memoto (First)"));
}

void TestMainWindow::cancelSave()
{
    triggerMenu("Save");
    s_Window->fileSavingCanceled();
    QVERIFY(nullptr == opened<SaveFileConfiguration>());
    QCOMPARE(s_FileManager.m_saveCount, 0U);
}

void TestMainWindow::load()
{
    QTemporaryFile l_File;
    QVERIFY(l_File.open());

    QTest::keyClick(s_Window, Qt::Key_O, Qt::ControlModifier);
    QVERIFY(nullptr != opened<LoadFileConfiguration>());
    s_Window->fileLoadingCanceled();
    QVERIFY(nullptr == opened<LoadFileConfiguration>());
    QCOMPARE(s_FileManager.m_loadCount, 0U);

    triggerMenu("Open");
    s_Window->fileSelectedForLoading(l_File.fileName());
    QVERIFY(nullptr == opened<LoadFileConfiguration>());
    QCOMPARE(s_FileManager.m_loadCount, 1U);
    QCOMPARE(s_FileManager.m_FileName, l_File.fileName());
}

void TestMainWindow::loadKnownFile()
{
    // Reloads it
    s_FileManager.m_FileName = "diagram.memoto";
    triggerMenu("Open");
    QCOMPARE(s_FileManager.m_loadCount, 1U);
    QVERIFY(nullptr == opened<LoadFileConfiguration>());
}

void TestMainWindow::loadNew()
{
    s_FileManager.m_FileName = "diagram.memoto";
    triggerMenu("Open new");
    QVERIFY(nullptr != opened<LoadFileConfiguration>());
    ConfigWidget::close();

    QTest::keyClick(s_Window, Qt::Key_O, Qt::ControlModifier | Qt::ShiftModifier);
    QVERIFY(nullptr != opened<LoadFileConfiguration>());
    QCOMPARE(s_FileManager.m_loadCount, 0U);
}

void TestMainWindow::loadMissingFile()
{
    s_Window->fileSelectedForLoading("missing.memoto");
    QCOMPARE(s_FileManager.m_loadCount, 0U);
    QCOMPARE(s_FileManager.m_FileName, QString());
}

void TestMainWindow::loadFailure()
{
    QTemporaryFile l_File;
    QVERIFY(l_File.open());
    s_FileManager.m_FileName = "diagram.memoto";
    s_FileManager.m_isWorking = false;
    s_Window->fileSelectedForLoading(l_File.fileName());

    // Saving must not write the current diagrams in the other file
    QCOMPARE(s_FileManager.m_loadCount, 1U);
    QCOMPARE(s_FileManager.m_FileName, QString("diagram.memoto"));
    QCOMPARE(s_Window->windowTitle(), QString("MeMoTo on diagram.memoto (First)"));
}

void TestMainWindow::newInstance()
{
    triggerMenu("New");
    pressShortcut(QKeySequence::New);
    QCOMPARE(InstanceLauncher_count, 2U);
    QVERIFY(InstanceLauncher_lastArguments.isEmpty());
}

static int count()
{
    // Some may be pasted into others
    return s_First->getAllSelectables(true).count();
}
// Adds a state
static void addState(const QPoint& p_Pos)
{
    s_First->selectToolByID(1U);
    s_First->getToolBox()->useTool(p_Pos, Qt::LeftButton);
}

void TestMainWindow::copyPasteDelete()
{
    addState(QPoint(1000, 1000));
    s_First->getAllSelectables()[0]->select();

    triggerMenu("Copy");
    triggerMenu("Paste");
    QCOMPARE(count(), 2);
    pressShortcut(QKeySequence::Copy);
    pressShortcut(QKeySequence::Paste);
    QCOMPARE(count(), 3);

    s_First->unselectAll();
    s_First->getAllSelectables()[0]->select();
    QTest::keyClick(s_Window, Qt::Key_Delete);
    QCOMPARE(count(), 2);
}

void TestMainWindow::undoRedo()
{
    addState(QPoint(1000, 1000));
    addState(QPoint(3000, 1000));

    triggerMenu("Undo");
    QCOMPARE(count(), 1);
    triggerMenu("Redo");
    QCOMPARE(count(), 2);
    pressShortcut(QKeySequence::Undo);
    QCOMPARE(count(), 1);
    pressShortcut(QKeySequence::Redo);
    QCOMPARE(count(), 2);
}

void TestMainWindow::redoNothing()
{
    addState(QPoint(1000, 1000));

    triggerMenu("Redo");
    pressShortcut(QKeySequence::Redo);

    QCOMPARE(count(), 1);
}

void TestMainWindow::find()
{
    // Nothing to find
    triggerMenu("Find");
    QVERIFY(nullptr == opened<FindConfiguration>());

    addState(QPoint(1000, 1000));
    triggerMenu("Find");
    QVERIFY(nullptr != opened<FindConfiguration>());
    ConfigWidget::close();
    pressShortcut(QKeySequence::Find);
    QVERIFY(nullptr != opened<FindConfiguration>());
}

void TestMainWindow::share()
{
    triggerMenu("Share");
    QVERIFY(nullptr != opened<SharingConfiguration>());
    ConfigWidget::close();
    QTest::keyClick(s_Window, Qt::Key_Space, Qt::ControlModifier);
    QVERIFY(nullptr != opened<SharingConfiguration>());
}

void TestMainWindow::escape()
{
    addState(QPoint(1000, 1000));
    s_First->getAllSelectables()[0]->select();
    QTest::keyClick(s_Window, Qt::Key_Escape);
    QVERIFY(!s_First->getAllSelectables()[0]->isSelected());
}

void TestMainWindow::closeWithoutChanges()
{
    QCloseEvent l_Event;
    s_Window->closeEvent(&l_Event);
    QVERIFY(l_Event.isAccepted());
    QVERIFY(nullptr == opened<QWidget>());
}

void TestMainWindow::closeWithChanges()
{
    s_FileManager.m_hasChanges = true;
    QCloseEvent l_Event;
    s_Window->closeEvent(&l_Event);
    QVERIFY(!l_Event.isAccepted());
    CloseWithoutSavingConfiguration* l_Config = opened<CloseWithoutSavingConfiguration>();
    QVERIFY(nullptr != l_Config);

    l_Config->closeAnywayPressed();
    QCOMPARE(s_Listener.m_closeCount, 1U);

    // Always asks for the file
    s_FileManager.m_FileName = "diagram.memoto";
    l_Config->savePressed();
    QVERIFY(nullptr != opened<SaveFileConfiguration>());
    QCOMPARE(s_Listener.m_closeCount, 1U);
}

// Drags then drops a file into the window
static bool dropFile(const QString& p_Path)
{
    QMimeData l_Data;
    l_Data.setUrls(QList<QUrl>() << QUrl::fromLocalFile(p_Path));
    const QLabel* l_DropLabel = nullptr;
    for( const QLabel* i_label: s_Window->findChildren<QLabel*>() )
    {
        l_DropLabel = i_label->text().startsWith("Drop file here") ? i_label : l_DropLabel;
    }

    QDragEnterEvent l_Enter(QPoint(10, 10), Qt::CopyAction, &l_Data, Qt::LeftButton, Qt::NoModifier);
    s_Window->dragEnterEvent(&l_Enter);
    const bool l_isDisplayed = l_Enter.isAccepted() && l_DropLabel->isVisible();

    QDragMoveEvent l_Move(QPoint(20, 20), Qt::CopyAction, &l_Data, Qt::LeftButton, Qt::NoModifier);
    s_Window->dragMoveEvent(&l_Move);

    QDropEvent l_Drop(QPointF(20, 20), Qt::CopyAction, &l_Data, Qt::LeftButton, Qt::NoModifier);
    s_Window->dropEvent(&l_Drop);
    return l_isDisplayed && l_Move.isAccepted() && l_Drop.isAccepted() && !l_DropLabel->isVisible();
}

void TestMainWindow::drop()
{
    QVERIFY(dropFile("/tmp/diagram.memoto"));
    QCOMPARE(InstanceLauncher_count, 1U);
    QCOMPARE(InstanceLauncher_lastArguments, QStringList("/tmp/diagram.memoto"));
    QCOMPARE(s_FileManager.m_loadCount, 0U);
}

void TestMainWindow::dropWithControl()
{
    QTemporaryFile l_File("XXXXXX.memoto");
    QVERIFY(l_File.open());

    QTest::keyPress(s_Window, Qt::Key_Control);
    QVERIFY(dropFile(l_File.fileName()));
    QTest::keyRelease(s_Window, Qt::Key_Control);

    QCOMPARE(InstanceLauncher_count, 0U);
    QCOMPARE(s_FileManager.m_loadCount, 1U);
    QCOMPARE(s_FileManager.m_FileName, l_File.fileName());
}

void TestMainWindow::dropAfterControl()
{
    QTemporaryFile l_File("XXXXXX.memoto");
    QVERIFY(l_File.open());

    QTest::keyClick(s_Window, Qt::Key_Control);
    QVERIFY(dropFile(l_File.fileName()));

    QCOMPARE(s_FileManager.m_loadCount, 0U);
}

void TestMainWindow::dropAnythingElse_data()
{
    QTest::addColumn<QList<QUrl>>("urls");
    QTest::newRow("text") << QList<QUrl>();
    QTest::newRow("other file") << (QList<QUrl>() << QUrl::fromLocalFile("/tmp/picture.png"));
    QTest::newRow("several files") << (QList<QUrl>() << QUrl::fromLocalFile("/tmp/a.memoto") << QUrl::fromLocalFile("/tmp/b.memoto"));
    QTest::newRow("web page") << (QList<QUrl>() << QUrl("http://localhost/a.memoto"));
}
void TestMainWindow::dropAnythingElse()
{
    QFETCH(QList<QUrl>, urls);
    QMimeData l_Data;
    l_Data.setText("text");
    if( !urls.isEmpty() )
    {
        l_Data.setUrls(urls);
    }

    QDragEnterEvent l_Enter(QPoint(10, 10), Qt::CopyAction, &l_Data, Qt::LeftButton, Qt::NoModifier);
    l_Enter.ignore();
    s_Window->dragEnterEvent(&l_Enter);
    QVERIFY(!l_Enter.isAccepted());
    QDragMoveEvent l_Move(QPoint(20, 20), Qt::CopyAction, &l_Data, Qt::LeftButton, Qt::NoModifier);
    l_Move.ignore();
    s_Window->dragMoveEvent(&l_Move);
    QVERIFY(!l_Move.isAccepted());
    QDropEvent l_Drop(QPointF(20, 20), Qt::CopyAction, &l_Data, Qt::LeftButton, Qt::NoModifier);
    l_Drop.ignore();
    s_Window->dropEvent(&l_Drop);
    QVERIFY(!l_Drop.isAccepted());

    QVERIFY(s_First->getView()->isVisible());
    QCOMPARE(InstanceLauncher_count, 0U);
    QCOMPARE(s_FileManager.m_loadCount, 0U);
}

void TestMainWindow::dragLeave()
{
    s_Window->displayDropView();
    QDragLeaveEvent l_Event;
    s_Window->dragLeaveEvent(&l_Event);
    QVERIFY(s_First->getView()->isVisible());
}

void TestMainWindow::importMermaid()
{
    QTemporaryDir l_Dir;
    const QString l_File = l_Dir.filePath("diagram.mmd");
    QVERIFY(QFile(l_File).open(QIODevice::WriteOnly));

    triggerMenu("Import mermaid...");
    ImportConfiguration* l_Config = opened<ImportConfiguration>();
    QVERIFY(nullptr != l_Config);
    findButton(*l_Config, "Cancel")->click();
    QVERIFY(nullptr == opened<QWidget>());
    QCOMPARE(s_FileManager.m_Imported, QStringList());

    // Nothing changes when it fails
    s_FileManager.m_isWorking = false;
    triggerMenu("Import mermaid...");
    l_Config->findChild<QLineEdit*>()->setText(l_File);
    findButton(*l_Config, "OK")->click();
    QVERIFY(nullptr == opened<ImportConfiguration>());
    QCOMPARE(s_FileManager.m_Imported, QStringList(l_File));
    QCOMPARE(s_Window->getCurrentDiagram(), static_cast<I_DiagramContainer*>(s_First));

    // Otherwise the imported diagram is displayed
    s_FileManager.m_isWorking = true;
    s_Window->fileSelectedForImport(l_File);
    QCOMPARE(int(s_FileManager.m_Imported.count()), 2);
    QCOMPARE(s_Window->getCurrentDiagram(), static_cast<I_DiagramContainer*>(s_Second));
    QVERIFY(s_Window->windowTitle().contains("(Second)"));
}
