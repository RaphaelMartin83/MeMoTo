#include <QCommandLineParser>
#include <QFile>

#include <Engine/ErrorDisplayer.h>
#include <Engine/MeMoToLoader.h>
#include <CommonGraphics/ConfigWidget.h>
#include <Sharing/SharingManager.h>

#include <DiagramScenes/ClassDiagramScene.h>
#include <DiagramScenes/SMDiagramScene.h>

#include "MeMoToApplication.h"

QString MeMoToApplication::sm_DefaultDiagram("");
QString MeMoToApplication::sm_OutputString("");
QString MeMoToApplication::sm_MermaidOutput("");
QStringList MeMoToApplication::sm_MermaidInputs;
QString MeMoToApplication::sm_FocusOn("");
quint32 MeMoToApplication::sm_Period(60000);
QString MeMoToApplication::sm_ServerIP("");
quint16 MeMoToApplication::sm_ServerPort = 0U; // Given port in headless mode
quint16 MeMoToApplication::sm_CollaborativePort(11310); // Default port on GUI
QList<I_DiagramContainer*> MeMoToApplication::sm_Diagrams;
bool MeMoToApplication::sm_isServer = false;
bool MeMoToApplication::sm_isInDisplayMode = false;
bool MeMoToApplication::sm_isReadOnly = false;
bool MeMoToApplication::sm_isAutoconnect = false;
QTimer* MeMoToApplication::sm_Timer = nullptr;

MainWindow* MeMoToApplication::sm_MW = nullptr;

MeMoToApplication::MeMoToApplication(int& argc, char** argv):
    QApplication(argc, argv)
    , m_hasChangesUnsaved(false)
{
    QCoreApplication::setApplicationName("MeMoTo");
    QCoreApplication::setApplicationVersion(MEMOTO_VERSION_FULL);

    m_FileName = "";

    this->createAndHandleArguments();

    sm_Timer = new QTimer(this);
    connect(sm_Timer, &QTimer::timeout, this, &MeMoToApplication::displayModeFileUpdateTick);
}

int MeMoToApplication::exec()
{
    if( !isExportAsked() && !isServer() )
    {
        // Loading may have errors to display, before the window is created
        ConfigWidget::getInstance();
    }

    createDiagrams();
    const bool l_isLoaded = loadFileIfNeeded();
    const bool l_isImported = importMermaidIfNeeded();

    if( isExportAsked() )
    {
        return (l_isLoaded && l_isImported) ? runExports() : EXIT_FAILURE;
    }
    if( isServer() )
    {
        return runAsServer();
    }
    if( !l_isLoaded && QFile::exists(m_FileName) )
    {
        // Saving must not overwrite a file which could not be read
        m_FileName = "";
    }
    return runAsGUI();
}

QString MeMoToApplication::FileExtension()
{
    return QString(".memoto");
}
QString MeMoToApplication::SharedFileExtension()
{
    return QString(".memos");
}
QString MeMoToApplication::MermaidFileExtension()
{
    return QString(".mmd");
}

bool MeMoToApplication::isServer()
{
    bool l_Ret = false;

    if( sm_isServer )
    {
        l_Ret = true;
    }

    return l_Ret;
}

bool MeMoToApplication::isReadOnly()
{
    return sm_isReadOnly;
}

const QString& MeMoToApplication::getDefaultDiagram()
{
    return sm_DefaultDiagram;
}

unsigned short MeMoToApplication::getDefaultDiagramID()
{
    // Switch to the default diagram
    bool l_Found = false;
    unsigned short l_defaultDiagram = 0U;
    for(unsigned short i_diagrams = 0U;
        (i_diagrams < sm_Diagrams.count()) && (false == l_Found);
        i_diagrams++ )
    {
        if( getDefaultDiagram() == sm_Diagrams[i_diagrams]->getSerializableName() )
        {
            l_defaultDiagram = i_diagrams;
            l_Found = true;
        }
    }

    return l_defaultDiagram;
}

const QString& MeMoToApplication::getPNGToCreate()
{
    return sm_OutputString;
}

const QString& MeMoToApplication::getMermaidToCreate()
{
    return sm_MermaidOutput;
}

bool MeMoToApplication::isExportAsked()
{
    return ("" != getPNGToCreate()) || ("" != getMermaidToCreate());
}

const QStringList& MeMoToApplication::getMermaidToImport()
{
    return sm_MermaidInputs;
}

const QString& MeMoToApplication::getServerIP()
{
    return sm_ServerIP;
}

const quint16& MeMoToApplication::getServerPort()
{
    return sm_ServerPort;
}

const quint16& MeMoToApplication::getCollaborativePort()
{
    return sm_CollaborativePort;
}

QIcon MeMoToApplication::getLogo()
{
    QIcon l_Ret = QIcon(QApplication::applicationDirPath() + "/MeMoTo-icon.png");

    return l_Ret;
}

void MeMoToApplication::getApplicationData(QJsonObject& p_rData)
{
    p_rData = QJsonObject();
    QJsonObject l_JsonDiag;
    for( unsigned short i_diagrams = 0U; i_diagrams < sm_Diagrams.count(); i_diagrams++ )
    {
        l_JsonDiag = sm_Diagrams[i_diagrams]->toJson();
        if( l_JsonDiag.count() != 0 )
        {
            p_rData.insert(sm_Diagrams[i_diagrams]->getSerializableName(),
            l_JsonDiag);
        }
    }
}
void MeMoToApplication::setApplicationData(const QJsonObject& p_Data)
{
    for( unsigned short i_diagrams = 0U; i_diagrams < sm_Diagrams.count(); i_diagrams++ )
    {
        QJsonObject::const_iterator l_foundDiagramJson = p_Data.find(sm_Diagrams[i_diagrams]->getSerializableName());
        if( p_Data.end() != l_foundDiagramJson )
        {
            sm_Diagrams[i_diagrams]->clearAll();
            sm_Diagrams[i_diagrams]->fromJson(l_foundDiagramJson->toObject());
        }
        else
        {
            sm_Diagrams[i_diagrams]->clearAll();
        }
        sm_Diagrams[i_diagrams]->saveUndoState();
    }
}

void MeMoToApplication::diagramChanged()
{
    m_hasChangesUnsaved = true;
    // There is none yet when a file is imported at startup
    if( nullptr != sm_MW )
    {
        sm_MW->updateTitle();
    }
    SharingManager::getInstance().pushModifications();
}

void MeMoToApplication::diagramRestored()
{
    SharingManager::getInstance().pushModifications();
}

bool MeMoToApplication::hasChangesUnsaved() const
{
    return m_hasChangesUnsaved;
}

bool MeMoToApplication::saveDiagrams()
{
    QJsonObject l_JSonGlobal;
    MeMoToApplication::getApplicationData(l_JSonGlobal);

    QFile l_File(m_FileName);
    if( !MeMoToLoader::saveToFile(l_File, l_JSonGlobal) )
    {
        return false;
    }

    m_hasChangesUnsaved = false;

    sm_MW->updateTitle();
    return true;
}

bool MeMoToApplication::loadDiagrams()
{
    QFile l_File(m_FileName);

    QJsonObject l_JsonObject;
    if( !MeMoToLoader::loadFromFile(l_File, l_JsonObject) )
    {
        return false;
    }

    setApplicationData(l_JsonObject);

    // After loading from a file, reset position of each diagram
    for( unsigned short i_diagrams = 0U; i_diagrams < sm_Diagrams.count(); i_diagrams++ )
    {
        sm_Diagrams[i_diagrams]->setCurrentPosition(
            sm_Diagrams[i_diagrams]->getStartPosition());
    }

    SharingManager::getInstance().pushModifications();
    return true;
}

int MeMoToApplication::importMermaid(const QString& p_FileName)
{
    QByteArray l_Content;
    if( !MeMoToLoader::loadFromFile(QFile(p_FileName), l_Content) )
    {
        return -1;
    }

    for( int i_diagram = 0; i_diagram < sm_Diagrams.count(); i_diagram++ )
    {
        QStringList l_Remarks;
        if( sm_Diagrams[i_diagram]->importMermaid(QString::fromUtf8(l_Content), l_Remarks) )
        {
            if( !l_Remarks.isEmpty() )
            {
                ErrorDisplayer::displayError("Some lines are not fully imported", l_Remarks.join('\n'));
            }
            return i_diagram;
        }
    }

    ErrorDisplayer::displayError("Not imported!", p_FileName + " is not a mermaid class diagram or state diagram");
    return -1;
}

void MeMoToApplication::setFileName(const QString& p_FileName)
{
    m_FileName = p_FileName;
}
const QString& MeMoToApplication::getFileName() const
{
    return m_FileName;
}

void MeMoToApplication::displayModeFileUpdateTick()
{
    if( "" == m_MermaidFileName )
    {
        MeMoToApplication::loadDiagrams();
        return;
    }

    // Importing adds to what is already there
    QJsonObject l_Before;
    MeMoToApplication::getApplicationData(l_Before);
    MeMoToApplication::setApplicationData(QJsonObject());
    if( -1 == importMermaid(m_MermaidFileName) )
    {
        MeMoToApplication::setApplicationData(l_Before);
    }
}

void MeMoToApplication::closeAsked()
{
    exit(0);
}

void MeMoToApplication::createAndHandleArguments()
{
    QCommandLineParser l_Parser;
    l_Parser.setApplicationDescription("MErgeable MOdeling TOol: A DevOps oriented modeling tool (v" +
                                       QCoreApplication::applicationVersion() + ")");
    l_Parser.addHelpOption();
    l_Parser.addVersionOption();

    // The file to open
    l_Parser.addPositionalArgument("file", "File to open. A mermaid file (" + MermaidFileExtension() + ") is imported, it will not be modified");

    // The options
    QCommandLineOption l_SvgOutputOption("output-svg",
                                        "MeMoTo will output a svg file from the given memoto file, use default-diagram option to output needed diagram",
                                        "Output svg file",
                                        "");
    l_Parser.addOption(l_SvgOutputOption);

    QCommandLineOption l_MermaidOutputOption("output-mermaid",
                                             "MeMoTo will output a mermaid file from the given memoto file, use default-diagram option to output needed diagram",
                                             "Output mermaid file",
                                             "");
    l_Parser.addOption(l_MermaidOutputOption);

    QCommandLineOption l_MermaidInputOption("import-mermaid",
                                            "MeMoTo will add the class diagram or the state diagram of the given mermaid file to the opened diagrams, and open on it. Can be used with the output options",
                                            "Mermaid file to import",
                                            "");
    l_Parser.addOption(l_MermaidInputOption);

    QCommandLineOption l_DefaultDiagram("default-diagram",
                                        "MeMoTo will open on the given diagram, can be ClassDiagram or StateMachine",
                                        "Default diagram",
                                        "ClassDiagram");
    l_Parser.addOption(l_DefaultDiagram);

    QCommandLineOption l_FocusOption("focus-on",
                                     "MeMoTo will open the application on the first occurence of given value in default diagram displayed (see default-diagram option)",
                                     "Focus on item",
                                     "");
    l_Parser.addOption(l_FocusOption);

    QCommandLineOption l_HeadlessOption("server",
                                        "MeMoTo will run headless and automatically open a session on given IP:PORT");
    l_Parser.addOption(l_HeadlessOption);

    QCommandLineOption l_DisplayerOption("displayer",
                                         "MeMoTo will run headless as for server, but read only and will refresh from the given file at the given period in milliseconds",
                                         "Activate displayer mode with refresh period, default is " + QString::number(sm_Period),
                                         "Period");
    l_Parser.addOption(l_DisplayerOption);

    QCommandLineOption l_ServerInterfaceOption("interface",
                                               "Mandatory if server is selected, will listen on the given IP address",
                                               "The IP address to listen to",
                                               "");
    l_Parser.addOption(l_ServerInterfaceOption);

    QCommandLineOption l_ServerPortOption("port",
                                          "If server is selected, will listen on the given port",
                                          "The port to listen to, default is " + QString::number(sm_CollaborativePort),
                                          QString::number(sm_CollaborativePort));
    l_Parser.addOption(l_ServerPortOption);

    QCommandLineOption l_ClientOption("client",
                                      "MeMoTo will open the GUI and automatically connect to the given IP:PORT"
                                      "Activate client autoconnect");
    l_Parser.addOption(l_ClientOption);

    l_Parser.process(*this);

    // Retrieve value arguments
    sm_OutputString = l_Parser.value(l_SvgOutputOption);
    sm_MermaidOutput = l_Parser.value(l_MermaidOutputOption);
    sm_DefaultDiagram = l_Parser.value(l_DefaultDiagram);
    sm_FocusOn = l_Parser.value(l_FocusOption);

    sm_isServer = l_Parser.isSet(l_HeadlessOption);
    sm_isInDisplayMode = l_Parser.isSet(l_DisplayerOption);
    sm_isAutoconnect = l_Parser.isSet(l_ClientOption);

    // Optionnal values
    sm_ServerIP = l_Parser.value(l_ServerInterfaceOption);
    sm_ServerPort = l_Parser.value(l_ServerPortOption).toInt();

    // Retrieve positionnal arguments
    QStringList l_PositionalArguments = l_Parser.positionalArguments();
    if( l_PositionalArguments.count() >= 1 )
    {
        if( l_PositionalArguments[0].endsWith(MermaidFileExtension(), Qt::CaseInsensitive) )
        {
            m_MermaidFileName = l_PositionalArguments[0];
            sm_MermaidInputs.append(m_MermaidFileName);
        }
        else
        {
            m_FileName = l_PositionalArguments[0];
        }
    }
    if( "" != l_Parser.value(l_MermaidInputOption) )
    {
        sm_MermaidInputs.append(l_Parser.value(l_MermaidInputOption));
    }

    // Check if optionnal values have been given depending on context
    if( sm_isServer || sm_isInDisplayMode || sm_isAutoconnect )
    {
        if( "" == sm_ServerIP )
        {
            qCritical("\nWhen activating server or client option, an interface IP address is needed");
            l_Parser.showHelp(EXIT_FAILURE);
        }
    }

    if( sm_isInDisplayMode )
    {
        bool l_isPeriodOK = false;
        sm_Period = l_Parser.value(l_DisplayerOption).toUInt(&l_isPeriodOK);
        if(!l_isPeriodOK)
        {
            qCritical("Bad period given");
            l_Parser.showHelp(EXIT_FAILURE);
        }
    }
}

bool MeMoToApplication::loadFileIfNeeded()
{
    return ("" == m_FileName) || loadDiagrams();
}

bool MeMoToApplication::importMermaidIfNeeded()
{
    bool l_Ret = true;
    for( const QString& i_file: getMermaidToImport() )
    {
        const int l_diagram = importMermaid(i_file);
        if( -1 == l_diagram )
        {
            l_Ret = false;
        }
        else
        {
            // What has been imported is what has to be displayed or exported
            sm_DefaultDiagram = sm_Diagrams[l_diagram]->getSerializableName();
        }
    }
    return l_Ret;
}

void MeMoToApplication::focusItemIfAsked()
{
    if( "" == sm_FocusOn )
    {
        return;
    }

    Q_ASSERT(sm_MW);
    sm_MW->getCurrentDiagram();

    I_DiagramContainer* currentDiagram = sm_MW->getCurrentDiagram();
    Q_ASSERT(nullptr != currentDiagram);

    currentDiagram->focusOnItem("", "", sm_FocusOn, 0U, false, true);
}

void MeMoToApplication::autoConnectIfAsked()
{
    if(!sm_isAutoconnect)
    {
        return;
    }

    SharingManager::getInstance().sharingHostSelected(sm_ServerIP, sm_ServerPort);
}

int MeMoToApplication::runAsServer()
{
    // Run the server mode
    QString l_debugString("Will start server at " + QString(sm_ServerIP) + " on server port " + QString::number(sm_ServerPort));
    qDebug() << l_debugString;
    SharingManager::getInstance().start(sm_ServerIP, sm_ServerPort);

    if( sm_isInDisplayMode )
    {
        Q_ASSERT(nullptr != sm_Timer);
        sm_Timer->start(sm_Period);
    }

    return QApplication::exec();
}

int MeMoToApplication::runAsGUI()
{
    // Fusion style is system style sensitive (dark or light)
    QApplication::setStyle("Fusion");

    initWindow();

    Q_ASSERT(nullptr != sm_MW);
    sm_MW->switchToContext(getDefaultDiagramID(), true);

    focusItemIfAsked();

    autoConnectIfAsked();

    // Regular run
    sm_MW->show();

    return QApplication::exec();
}

int MeMoToApplication::runExports()
{
    I_DiagramContainer* l_Diagram = sm_Diagrams.at(getDefaultDiagramID());
    int l_Ret = EXIT_SUCCESS;

    if( "" != getMermaidToCreate() )
    {
        l_Ret = l_Diagram->exportToMermaid(getMermaidToCreate()) ? EXIT_SUCCESS : EXIT_FAILURE;
    }
    if( "" != getPNGToCreate() )
    {
        // Need to generate PNG file
        const int l_Printed = l_Diagram->printPressed(getPNGToCreate());
        l_Ret = (EXIT_SUCCESS != l_Printed) ? l_Printed : l_Ret;
    }

    return l_Ret;
}

void MeMoToApplication::createDiagrams()
{
    // Creates the diagrams
    sm_Diagrams.append(new ClassDiagramScene());
    sm_Diagrams.last()->registerDiagramListener(this);
    sm_Diagrams.append(new SMDiagramScene());
    sm_Diagrams.last()->registerDiagramListener(this);
}

void MeMoToApplication::initWindow()
{
    Q_ASSERT(nullptr == sm_MW);

    // Initialize the main window
    sm_MW = new MainWindow();
    sm_MW->initGUI(MeMoToApplication::getLogo());
    sm_MW->registerFileManager(this);
    sm_MW->registerListener(this);
    for(unsigned short i_diagrams = 0U; i_diagrams < sm_Diagrams.count(); i_diagrams++)
    {
        sm_MW->addDiagram(sm_Diagrams[i_diagrams]);
    }
}
