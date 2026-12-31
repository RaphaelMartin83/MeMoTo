#include <QObject>
#include <QTest>

class TestMeMoToApplication: public QObject
{
    Q_OBJECT
private slots:
    void initTestCase();
    void init();
    void arguments();
    void defaultDiagram();
    void focus();
    void data();
    void saveAndLoad();
    void saveFailure();
    void loadFailure_data();
    void loadFailure();
    void displayModeTick();
    void changes();
    void changesAreShared();
    void closeAsked();
    void outputSvg_data();
    void outputSvg();
    void outputMermaid_data();
    void outputMermaid();
    void outputMermaidAndSvg();
    void outputSvgWithoutDiagram_data();
    void outputSvgWithoutDiagram();
    void openInvalidFile_data();
    void openInvalidFile();
    void server_data();
    void server();
    void serverWithoutInterface();
    void badPeriod();
    void client();
    void importMermaid();
    void importMermaidAndExport_data();
    void importMermaidAndExport();
    void importMermaidFailure_data();
    void importMermaidFailure();
    void importMermaidAndOpen();
    void openMermaidFile_data();
    void openMermaidFile();
    void openInvalidMermaidFile();
    void openMermaidFileAndImport();
    void displayMermaidFile();
};
