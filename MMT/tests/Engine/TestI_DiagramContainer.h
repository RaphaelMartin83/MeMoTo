#include <QObject>
#include <QTest>

class TestI_DiagramContainer: public QObject
{
    Q_OBJECT
private slots:
    void init();
    void tools();
    void mouse();
    void content();
    void deleteSelected_data();
    void deleteSelected();
    void deleteSeveral_data();
    void deleteSeveral();
    void deleteConnections();
    void deleteContainerConnections();
    void escape();
    void copyPaste();
    void copyPasteContainer();
    void pasteInvalid_data();
    void pasteInvalid();
    void json();
    void jsonContainer();
    void contentModel();
    void addContent();
    void undoRedo();
    void undoRedoAreNotified();
    void connectorWithoutEnds();
    void deleteSeveralChildren();
    void print();
    void view();
    void findClosesConfiguration();
    void findData();
    void focusOnItem_data();
    void focusOnItem();
    void focusAnywhere();
    void exportToMermaid_data();
    void exportToMermaid();
    void clear();
    void importMermaid();
    void importMermaidWithoutEffect_data();
    void importMermaidWithoutEffect();
    void importMermaidBelow();
    void importedMermaidIsKept();
};
