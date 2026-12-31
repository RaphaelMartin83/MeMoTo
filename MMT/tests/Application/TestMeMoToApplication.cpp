#include <TestMeMoToApplication.h>

#include <QProcess>
#include <QScrollBar>
#include <QTcpServer>
#include <QTemporaryDir>
#include <QWebSocket>

#include <Engine/ErrorDisplayer.h>
#include <Engine/MeMoToLoader.h>
#include <GraphicsItems/StateGraphicsItem.h>
#include <MeMoToApplication.h>
#include <Sharing/SharingManager.h>

static const char* s_ChildVariable = "MEMOTO_TEST_CHILD";
// Exit code of the children which had to be stopped, because they entered into the event loop
static const int s_StillRunning = 42;
// Same, when the application has no file to save into
static const int s_StillRunningWithoutFile = 43;

static QTemporaryDir* s_Dir = nullptr;
static MeMoToApplication* s_Application = nullptr;

// A file with two states: Idle (1000, 1000) and Running (3000, 2000)
static QJsonObject fileContent()
{
    QJsonArray l_States;
    for( const char* i_name: {"Idle", "Running"} )
    {
        QJsonObject l_State;
        l_State.insert("ID", QUuid::createUuid().toString());
        l_State.insert("PositionX", l_States.isEmpty() ? 1000 : 3000);
        l_State.insert("PositionY", l_States.isEmpty() ? 1000 : 2000);
        l_State.insert("Width", 200);
        l_State.insert("Height", 200);
        l_State.insert("Name", i_name);
        l_State.insert("Color", "red");
        l_State.insert("EntryAction", "");
        l_State.insert("ExitAction", "");
        l_State.insert("Stereotype", "");
        l_State.insert("Contained", QJsonObject());
        l_States.append(l_State);
    }
    QJsonObject l_Diagram;
    l_Diagram.insert("States", l_States);
    QJsonObject l_Ret;
    l_Ret.insert("StateMachine", l_Diagram);
    return l_Ret;
}

static QString filePath()
{
    return s_Dir->filePath("diagram.memoto");
}

static void tellVisibleErrors()
{
    for( QWidget* i_widget: QApplication::allWidgets() )
    {
        if( (nullptr != dynamic_cast<ErrorDisplayer*>(i_widget)) && i_widget->isVisible() )
        {
            qDebug() << "Error is visible";
        }
    }
}

static void tellIfDiagramIsVisible()
{
    for( QWidget* i_widget: QApplication::topLevelWidgets() )
    {
        MainWindow* l_Window = dynamic_cast<MainWindow*>(i_widget);
        if( nullptr != l_Window )
        {
            const QGraphicsView* l_View = l_Window->getCurrentDiagram()->getView();
            qDebug() << (l_View->items(l_View->viewport()->rect()).isEmpty() ? "Nothing is visible" : "Diagram is visible");
            for( const QGraphicsView* i_view: l_Window->findChildren<QGraphicsView*>() )
            {
                const QScrollBar* l_Bar = i_view->verticalScrollBar();
                if( (l_View != i_view) && (l_Bar->minimum() != l_Bar->value()) )
                {
                    qDebug() << "First tools are hidden";
                }
            }
        }
    }
}

// The application can only be created and executed once per process: this executable also behaves as
// the real application, with its own arguments, when asked by the variable
int main(int argc, char** argv)
{
    if( qEnvironmentVariableIsSet(s_ChildVariable) )
    {
        MeMoToApplication l_Application(argc, argv);
        bool l_isRunning = false;
        // Several times: when the server stops, the window opens and enters into its own event loop
        QTimer l_Timer;
        QObject::connect(&l_Timer, &QTimer::timeout, [&l_isRunning]()
        {
            l_isRunning = true;
            tellVisibleErrors();
            tellIfDiagramIsVisible();
            // Quitting would ask to save the changes first
            QCoreApplication::exit();
        });
        l_Timer.start(100);
        const int l_Ret = l_Application.exec();
        if( !l_isRunning )
        {
            return l_Ret;
        }
        return l_Application.getFileName().isEmpty() ? s_StillRunningWithoutFile : s_StillRunning;
    }

    QTemporaryDir l_Dir;
    s_Dir = &l_Dir;
    {
        QFile l_File(filePath());
        MeMoToLoader::saveToFile(l_File, fileContent());
    }

    QByteArrayList l_Arguments;
    l_Arguments << argv[0] << "--default-diagram" << "StateMachine" << "--focus-on" << "Running"
                << "--interface" << "127.0.0.1" << "--port" << "1234" << filePath().toLocal8Bit();
    QList<char*> l_Pointers;
    for( QByteArray& i_argument: l_Arguments )
    {
        l_Pointers.append(i_argument.data());
    }
    int l_count = l_Pointers.count();
    MeMoToApplication l_Application(l_count, l_Pointers.data());
    s_Application = &l_Application;

    TestMeMoToApplication l_Test;
    QTEST_SET_MAIN_SOURCE_PATH
    return QTest::qExec(&l_Test, argc, argv);
}

// Runs the application in another process
static int run(const QStringList& p_Arguments, QByteArray* p_Output = nullptr)
{
    QProcess l_Process;
    QProcessEnvironment l_Environment = QProcessEnvironment::systemEnvironment();
    l_Environment.insert(s_ChildVariable, "1");
    l_Process.setProcessEnvironment(l_Environment);
    l_Process.setProcessChannelMode(QProcess::MergedChannels);
    l_Process.start(QCoreApplication::applicationFilePath(), p_Arguments);
    if( !l_Process.waitForFinished() || (QProcess::NormalExit != l_Process.exitStatus()) )
    {
        return -1;
    }
    if( nullptr != p_Output )
    {
        *p_Output = l_Process.readAll();
    }
    return l_Process.exitCode();
}

static MainWindow* window()
{
    for( QWidget* i_widget: QApplication::topLevelWidgets() )
    {
        if( nullptr != dynamic_cast<MainWindow*>(i_widget) )
        {
            return static_cast<MainWindow*>(i_widget);
        }
    }
    return nullptr;
}

void TestMeMoToApplication::initTestCase()
{
    bool l_isVisible = false;
    QTimer::singleShot(0, s_Application, [&l_isVisible]()
    {
        l_isVisible = (nullptr != window()) && window()->isVisible();
        QCoreApplication::quit();
    });
    QCOMPARE(s_Application->exec(), 0);
    QVERIFY(l_isVisible);
}

void TestMeMoToApplication::init()
{
    s_Application->setFileName(filePath());
    s_Application->loadDiagrams();
}

void TestMeMoToApplication::arguments()
{
    QCOMPARE(MeMoToApplication::getDefaultDiagram(), QString("StateMachine"));
    QCOMPARE(MeMoToApplication::getServerIP(), QString("127.0.0.1"));
    QCOMPARE(MeMoToApplication::getServerPort(), quint16(1234));
    QCOMPARE(MeMoToApplication::getCollaborativePort(), quint16(11310));
    QCOMPARE(MeMoToApplication::getPNGToCreate(), QString());
    QCOMPARE(s_Application->getFileName(), filePath());
    QVERIFY(!MeMoToApplication::isServer());
    QVERIFY(!MeMoToApplication::isReadOnly());
    QCOMPARE(MeMoToApplication::FileExtension(), QString(".memoto"));
    QCOMPARE(MeMoToApplication::SharedFileExtension(), QString(".memos"));
}

void TestMeMoToApplication::defaultDiagram()
{
    QCOMPARE(MeMoToApplication::getDefaultDiagramID(), ushort(1));
    QCOMPARE(window()->getCurrentDiagram()->getDiagramString(), QString("StateMachine"));
    QVERIFY(window()->windowTitle().contains("(StateMachine)"));
}

void TestMeMoToApplication::focus()
{
    // Loading centers the view, so asks for it again in another process
    QCOMPARE(run(QStringList() << "--default-diagram" << "StateMachine" << "--focus-on" << "Running" << filePath()),
             s_StillRunning);
    QCOMPARE(run(QStringList() << "--focus-on" << "Unknown" << filePath()), s_StillRunning);
}

void TestMeMoToApplication::data()
{
    QJsonObject l_Data;
    MeMoToApplication::getApplicationData(l_Data);
    // Empty diagrams are left out
    QCOMPARE(l_Data.keys(), QStringList("StateMachine"));
    QCOMPARE(l_Data["StateMachine"].toObject()["States"].toArray().count(), 2);

    MeMoToApplication::setApplicationData(QJsonObject());
    QJsonObject l_Empty;
    MeMoToApplication::getApplicationData(l_Empty);
    QVERIFY(l_Empty.isEmpty());

    MeMoToApplication::setApplicationData(l_Data);
    QJsonObject l_Restored;
    MeMoToApplication::getApplicationData(l_Restored);
    QCOMPARE(l_Restored, l_Data);
}

void TestMeMoToApplication::saveAndLoad()
{
    QJsonObject l_Data;
    MeMoToApplication::getApplicationData(l_Data);

    s_Application->setFileName(s_Dir->filePath("copy.memoto"));
    s_Application->saveDiagrams();
    MeMoToApplication::setApplicationData(QJsonObject());
    s_Application->loadDiagrams();

    QJsonObject l_Loaded;
    MeMoToApplication::getApplicationData(l_Loaded);
    QCOMPARE(l_Loaded, l_Data);
}

void TestMeMoToApplication::saveFailure()
{
    window()->getCurrentDiagram()->changed(nullptr);
    s_Application->setFileName(s_Dir->filePath("missing/copy.memoto"));
    QVERIFY(!s_Application->saveDiagrams());
    QVERIFY(s_Application->hasChangesUnsaved());

    s_Application->setFileName(s_Dir->filePath("copy.memoto"));
    QVERIFY(s_Application->saveDiagrams());
    QVERIFY(!s_Application->hasChangesUnsaved());
}

// Files which can't be loaded
static void addInvalidFiles()
{
    QTest::addColumn<QByteArray>("content");
    QTest::newRow("merge conflict") << QByteArray("{\n<<<<<<< HEAD\n}");
    QTest::newRow("too recent") << QByteArray("{\"FormatVersion\": 1000}");
}
static QString writeInvalidFile(const QByteArray& p_Content)
{
    QFile l_File(s_Dir->filePath("invalid.memoto"));
    const bool l_isWritten = l_File.open(QIODevice::WriteOnly) && (p_Content.size() == l_File.write(p_Content));
    return l_isWritten ? l_File.fileName() : QString();
}

void TestMeMoToApplication::loadFailure_data()
{
    addInvalidFiles();
}
void TestMeMoToApplication::loadFailure()
{
    QFETCH(QByteArray, content);
    QJsonObject l_Before;
    MeMoToApplication::getApplicationData(l_Before);

    s_Application->setFileName(writeInvalidFile(content));
    QVERIFY(!s_Application->loadDiagrams());

    QJsonObject l_After;
    MeMoToApplication::getApplicationData(l_After);
    QVERIFY(!l_After.isEmpty());
    QCOMPARE(l_After, l_Before);
}

void TestMeMoToApplication::displayModeTick()
{
    // The file is loaded again
    MeMoToApplication::setApplicationData(QJsonObject());
    s_Application->displayModeFileUpdateTick();
    QJsonObject l_Data;
    MeMoToApplication::getApplicationData(l_Data);
    QVERIFY(!l_Data.isEmpty());
}

void TestMeMoToApplication::changes()
{
    QVERIFY(!s_Application->hasChangesUnsaved());

    window()->getCurrentDiagram()->changed(nullptr);
    QVERIFY(s_Application->hasChangesUnsaved());
    QVERIFY(window()->windowTitle().endsWith("*"));

    s_Application->setFileName(s_Dir->filePath("copy.memoto"));
    s_Application->saveDiagrams();
    QVERIFY(!s_Application->hasChangesUnsaved());
    QVERIFY(!window()->windowTitle().endsWith("*"));
}

void TestMeMoToApplication::changesAreShared()
{
    QTcpServer l_FreePort;
    QVERIFY(l_FreePort.listen(QHostAddress::LocalHost));
    const quint16 l_Port = l_FreePort.serverPort();
    l_FreePort.close();
    SharingManager::getInstance().start("127.0.0.1", l_Port);

    int l_receivedCount = 0;
    QWebSocket l_Client;
    QObject::connect(&l_Client, &QWebSocket::binaryMessageReceived, [&l_receivedCount]() { l_receivedCount++; });
    l_Client.open(QUrl(QString("ws://127.0.0.1:%1").arg(l_Port)));
    QTRY_COMPARE(l_receivedCount, 1);

    window()->getCurrentDiagram()->changed(nullptr);
    QTRY_COMPARE(l_receivedCount, 2);
    window()->getCurrentDiagram()->undo();
    QTRY_COMPARE(l_receivedCount, 3);
    window()->getCurrentDiagram()->redo();
    QTRY_COMPARE(l_receivedCount, 4);

    SharingManager::getInstance().sharingStopped();
}

void TestMeMoToApplication::closeAsked()
{
    QTimer::singleShot(0, s_Application, []() { s_Application->closeAsked(); });
    QCOMPARE(QApplication::exec(), 0);
}

void TestMeMoToApplication::outputSvg_data()
{
    QTest::addColumn<QString>("output");
    QTest::addColumn<bool>("success");
    QTest::newRow("valid") << "diagram.svg" << true;
    QTest::newRow("cannot be written") << "missing/diagram.svg" << false;
}
void TestMeMoToApplication::outputSvg()
{
    QFETCH(QString, output);
    QFETCH(bool, success);

    const int l_exitCode = run(QStringList() << "--default-diagram" << "StateMachine"
                               << "--output-svg" << s_Dir->filePath(output) << filePath());

    QFile l_File(s_Dir->filePath(output));
    QCOMPARE(l_File.open(QIODevice::ReadOnly), success);
    QCOMPARE(l_File.isOpen() && l_File.readAll().contains("Running"), success);
    QVERIFY(s_StillRunning != l_exitCode);
    QCOMPARE(0 == l_exitCode, success);
}

void TestMeMoToApplication::outputMermaid_data()
{
    QTest::addColumn<QString>("output");
    QTest::addColumn<bool>("success");
    QTest::newRow("valid") << "diagram.mmd" << true;
    QTest::newRow("cannot be written") << "missing/diagram.mmd" << false;
}
void TestMeMoToApplication::outputMermaid()
{
    QFETCH(QString, output);
    QFETCH(bool, success);

    QByteArray l_Text;
    const int l_exitCode = run(QStringList() << "--default-diagram" << "StateMachine"
                               << "--output-mermaid" << s_Dir->filePath(output) << filePath(), &l_Text);

    QFile l_File(s_Dir->filePath(output));
    QCOMPARE(l_File.open(QIODevice::ReadOnly), success);
    const QByteArray l_Content = l_File.isOpen() ? l_File.readAll() : "";
    QCOMPARE(l_Content.startsWith("stateDiagram-v2\n"), success);
    QCOMPARE(l_Content.contains("\"Running\""), success);
    QCOMPARE(l_exitCode, success ? EXIT_SUCCESS : EXIT_FAILURE);
    QCOMPARE(l_Text.contains("File not saved!"), !success);
}
void TestMeMoToApplication::outputMermaidAndSvg()
{
    const QString l_Mermaid = s_Dir->filePath("both.mmd");
    const QString l_Svg = s_Dir->filePath("both.svg");

    QCOMPARE(run(QStringList() << "--output-mermaid" << l_Mermaid << "--output-svg" << l_Svg << filePath()), EXIT_SUCCESS);
    QVERIFY(QFile::exists(l_Mermaid));
    QVERIFY(QFile::exists(l_Svg));

    // A failure is not hidden by the other output
    QCOMPARE(run(QStringList() << "--output-mermaid" << s_Dir->filePath("missing/both.mmd")
                 << "--output-svg" << l_Svg << filePath()), EXIT_FAILURE);
}

void TestMeMoToApplication::outputSvgWithoutDiagram_data()
{
    addInvalidFiles();
    QTest::newRow("missing") << QByteArray();
}
void TestMeMoToApplication::outputSvgWithoutDiagram()
{
    QFETCH(QByteArray, content);
    const QString l_Input = content.isEmpty() ? s_Dir->filePath("missing.memoto") : writeInvalidFile(content);
    const QString l_Output = s_Dir->filePath("nothing.svg");

    QByteArray l_Text;
    QCOMPARE(run(QStringList() << "--output-svg" << l_Output << l_Input, &l_Text), EXIT_FAILURE);
    QVERIFY(!QFile::exists(l_Output));
    // Told on the console, there is no window
    QVERIFY(l_Text.contains("JSON ERROR") || l_Text.contains("File too recent!") || l_Text.contains("File not found!"));
}

void TestMeMoToApplication::openInvalidFile_data()
{
    addInvalidFiles();
}
void TestMeMoToApplication::openInvalidFile()
{
    QFETCH(QByteArray, content);

    // Saving asks for another file
    QByteArray l_Output;
    QCOMPARE(run(QStringList(writeInvalidFile(content)), &l_Output), s_StillRunningWithoutFile);
    QVERIFY(l_Output.contains("Error is visible"));
    // A new file can be created from the command line
    QCOMPARE(run(QStringList(s_Dir->filePath("new.memoto"))), s_StillRunning);
}

void TestMeMoToApplication::server_data()
{
    QTest::addColumn<QStringList>("arguments");
    QTest::newRow("server") << (QStringList() << "--server");
    QTest::newRow("displayer") << (QStringList() << "--server" << "--displayer" << "10");
}
void TestMeMoToApplication::server()
{
    QFETCH(QStringList, arguments);
    QByteArray l_Output;
    // Any free port
    arguments << "--interface" << "127.0.0.1" << "--port" << "0" << filePath();

    QCOMPARE(run(arguments, &l_Output), s_StillRunning);
    QVERIFY(l_Output.contains("Will start server at 127.0.0.1"));
}

void TestMeMoToApplication::serverWithoutInterface()
{
    QByteArray l_Output;
    QVERIFY(0 != run(QStringList("--server"), &l_Output));
    QVERIFY(l_Output.contains("an interface IP address is needed"));
}

void TestMeMoToApplication::badPeriod()
{
    QByteArray l_Output;
    const int l_exitCode = run(QStringList() << "--displayer" << "often" << "--interface" << "127.0.0.1", &l_Output);

    QVERIFY(l_Output.contains("Bad period given"));
    QVERIFY(l_Output.contains("Usage:"));
    QVERIFY(0 != l_exitCode);
}

void TestMeMoToApplication::client()
{
    // Nobody listens to this port, but this is not fatal
    QCOMPARE(run(QStringList() << "--client" << "--interface" << "127.0.0.1" << "--port" << "1"), s_StillRunningWithoutFile);
}

static QString writeMermaid(const QByteArray& p_Content)
{
    QFile l_File(s_Dir->filePath("import.mmd"));
    l_File.open(QIODevice::WriteOnly | QIODevice::Truncate);
    l_File.write(p_Content);
    return l_File.fileName();
}

void TestMeMoToApplication::importMermaid()
{
    // Position of the diagram it has been added to
    QCOMPARE(s_Application->importMermaid(writeMermaid("classDiagram\nclass A")), 0);
    QCOMPARE(s_Application->importMermaid(writeMermaid("stateDiagram-v2\nA --> B")), 1);
    QVERIFY(s_Application->hasChangesUnsaved());

    QJsonObject l_Data;
    MeMoToApplication::getApplicationData(l_Data);
    QCOMPARE(int(l_Data["ClassDiagram"].toObject()["Classes"].toArray().count()), 1);
    QCOMPARE(int(l_Data["StateMachine"].toObject()["States"].toArray().count()), 4);

    QCOMPARE(s_Application->importMermaid(writeMermaid("gantt\nA")), -1);
    QCOMPARE(s_Application->importMermaid(s_Dir->filePath("missing.mmd")), -1);
    QJsonObject l_Unchanged;
    MeMoToApplication::getApplicationData(l_Unchanged);
    QCOMPARE(l_Unchanged, l_Data);
}

void TestMeMoToApplication::importMermaidAndExport_data()
{
    QTest::addColumn<QByteArray>("mermaid");
    QTest::addColumn<bool>("hasFile");
    QTest::addColumn<QStringList>("exported");
    QTest::newRow("alone") << QByteArray("stateDiagram-v2\n[*] --> Imported") << false
                           << (QStringList() << "stateDiagram-v2" << "[*] --> Imported");
    QTest::newRow("with a file") << QByteArray("stateDiagram-v2\n[*] --> Imported") << true
                                 << (QStringList() << "\"Running\"" << "[*] --> Imported");
    // The exported diagram is the imported one
    QTest::newRow("other type") << QByteArray("classDiagram\nclass Imported") << true
                                << (QStringList() << "classDiagram" << "class Imported");
}
void TestMeMoToApplication::importMermaidAndExport()
{
    QFETCH(QByteArray, mermaid);
    QFETCH(bool, hasFile);
    QFETCH(QStringList, exported);
    const QString l_Output = s_Dir->filePath("imported.mmd");
    const QString l_Svg = s_Dir->filePath("imported.svg");
    QFile::remove(l_Svg);

    QStringList l_Arguments;
    l_Arguments << "--import-mermaid" << writeMermaid(mermaid) << "--output-mermaid" << l_Output << "--output-svg" << l_Svg;
    if( hasFile )
    {
        l_Arguments << filePath();
    }
    QCOMPARE(run(l_Arguments), EXIT_SUCCESS);

    QFile l_File(l_Output);
    QVERIFY(l_File.open(QIODevice::ReadOnly));
    const QString l_Content = QString::fromUtf8(l_File.readAll());
    for( const QString& i_text: exported )
    {
        QVERIFY2(l_Content.contains(i_text), qPrintable(l_Content));
    }
    QVERIFY(QFile::exists(l_Svg));
}

void TestMeMoToApplication::importMermaidFailure_data()
{
    QTest::addColumn<QByteArray>("mermaid");
    QTest::addColumn<QByteArray>("error");
    QTest::newRow("not mermaid") << QByteArray("hello") << QByteArray("Not imported!");
    QTest::newRow("missing") << QByteArray() << QByteArray("File not found!");
}
void TestMeMoToApplication::importMermaidFailure()
{
    QFETCH(QByteArray, mermaid);
    QFETCH(QByteArray, error);
    const QString l_Input = mermaid.isEmpty() ? s_Dir->filePath("missing.mmd") : writeMermaid(mermaid);
    const QString l_Output = s_Dir->filePath("notImported.svg");

    QByteArray l_Text;
    QCOMPARE(run(QStringList() << "--import-mermaid" << l_Input << "--output-svg" << l_Output << filePath(), &l_Text), EXIT_FAILURE);
    QVERIFY2(l_Text.contains(error), l_Text);
    QVERIFY(!QFile::exists(l_Output));

    // The window opens anyway, and tells it
    QCOMPARE(run(QStringList() << "--import-mermaid" << l_Input << filePath(), &l_Text), s_StillRunning);
    QVERIFY(l_Text.contains("Error is visible"));
}

void TestMeMoToApplication::importMermaidAndOpen()
{
    QByteArray l_Text;
    QCOMPARE(run(QStringList() << "--import-mermaid" << writeMermaid("stateDiagram-v2\nA --> B"), &l_Text), s_StillRunningWithoutFile);
    QVERIFY(!l_Text.contains("Error is visible"));
    // What is not imported is told
    QCOMPARE(run(QStringList() << "--import-mermaid" << writeMermaid("stateDiagram-v2\nA == B"), &l_Text), s_StillRunningWithoutFile);
    QVERIFY(l_Text.contains("Error is visible"));
}

void TestMeMoToApplication::openMermaidFile_data()
{
    QTest::addColumn<QString>("name");
    QTest::addColumn<QByteArray>("mermaid");
    QTest::addColumn<QByteArray>("exported");
    QTest::newRow("state diagram") << "opened.mmd" << QByteArray("stateDiagram-v2\n[*] --> Imported") << QByteArray("[*] --> Imported");
    QTest::newRow("class diagram") << "opened.mmd" << QByteArray("classDiagram\nclass Imported") << QByteArray("class Imported");
    QTest::newRow("upper case") << "opened.MMD" << QByteArray("classDiagram\nclass Imported") << QByteArray("class Imported");
}
void TestMeMoToApplication::openMermaidFile()
{
    QFETCH(QString, name);
    QFETCH(QByteArray, mermaid);
    QFETCH(QByteArray, exported);
    const QString l_Input = s_Dir->filePath(name);
    QFile::remove(l_Input);
    QVERIFY(QFile::rename(writeMermaid(mermaid), l_Input));

    // Saving asks for another file, to keep the mermaid one
    QByteArray l_Text;
    QCOMPARE(run(QStringList(l_Input), &l_Text), s_StillRunningWithoutFile);
    QVERIFY2(!l_Text.contains("Error is visible"), l_Text);
    QVERIFY2(l_Text.contains("Diagram is visible"), l_Text);
    QVERIFY2(!l_Text.contains("First tools are hidden"), l_Text);

    // The exported diagram is the one of the file
    const QString l_Output = s_Dir->filePath("exported.mmd");
    QCOMPARE(run(QStringList() << "--output-mermaid" << l_Output << l_Input), EXIT_SUCCESS);
    QFile l_File(l_Output);
    QVERIFY(l_File.open(QIODevice::ReadOnly));
    QVERIFY(l_File.readAll().contains(exported));

    QFile l_Unchanged(l_Input);
    QVERIFY(l_Unchanged.open(QIODevice::ReadOnly));
    QCOMPARE(l_Unchanged.readAll(), mermaid);
}

void TestMeMoToApplication::openInvalidMermaidFile()
{
    for( const QString& i_input: {writeMermaid("hello"), s_Dir->filePath("missing.mmd")} )
    {
        QByteArray l_Text;
        QCOMPARE(run(QStringList(i_input), &l_Text), s_StillRunningWithoutFile);
        QVERIFY(l_Text.contains("Error is visible"));
        QCOMPARE(run(QStringList() << "--output-svg" << s_Dir->filePath("notOpened.svg") << i_input), EXIT_FAILURE);
    }
    QVERIFY(!QFile::exists(s_Dir->filePath("notOpened.svg")));
}

void TestMeMoToApplication::openMermaidFileAndImport()
{
    const QString l_Input = s_Dir->filePath("first.mmd");
    QVERIFY(QFile::rename(writeMermaid("classDiagram\nclass First"), l_Input));
    const QString l_Output = s_Dir->filePath("merged.mmd");

    QCOMPARE(run(QStringList() << "--import-mermaid" << writeMermaid("classDiagram\nclass Second")
                 << "--output-mermaid" << l_Output << l_Input), EXIT_SUCCESS);
    QFile l_File(l_Output);
    QVERIFY(l_File.open(QIODevice::ReadOnly));
    const QByteArray l_Content = l_File.readAll();
    QVERIFY(l_Content.contains("class First"));
    QVERIFY(l_Content.contains("class Second"));
}

void TestMeMoToApplication::displayMermaidFile()
{
    // The file is imported again and again, without any error
    QByteArray l_Text;
    QCOMPARE(run(QStringList() << "--server" << "--displayer" << "10" << "--interface" << "127.0.0.1" << "--port" << "0"
                 << writeMermaid("classDiagram\nclass A"), &l_Text), s_StillRunningWithoutFile);
    QVERIFY(l_Text.contains("Will start server at 127.0.0.1"));
    QVERIFY2(!l_Text.contains("File not found!"), l_Text);
}
