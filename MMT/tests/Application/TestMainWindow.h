#include <QObject>
#include <QTest>

class TestMainWindow: public QObject
{
    Q_OBJECT
private slots:
    void initTestCase();
    void init();
    void cleanupTestCase();
    void drop();
    void title();
    void exportToSvg();
    void exportKnownFile();
    void exportToMermaid();
    void switchDiagram();
    void toolsAreVisible();
    void toolsStartAtTheTop();
    void selectedToolIsVisible();
    void switchDiagramKeys_data();
    void switchDiagramKeys();
    void toolKeys_data();
    void toolKeys();
    void saveNewFile();
    void saveKnownFile();
    void saveAs();
    void saveFailure();
    void cancelSave();
    void load();
    void loadKnownFile();
    void loadNew();
    void loadMissingFile();
    void loadFailure();
    void newInstance();
    void copyPasteDelete();
    void undoRedo();
    void redoNothing();
    void find();
    void share();
    void escape();
    void closeWithoutChanges();
    void closeWithChanges();
    void dropWithControl();
    void dropAfterControl();
    void dropAnythingElse_data();
    void dropAnythingElse();
    void dragLeave();
    void importMermaid();
};
