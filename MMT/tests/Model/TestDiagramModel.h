#include <QObject>
#include <QTest>

class TestDiagramModel: public QObject
{
    Q_OBJECT
private slots:
    void empty();
    void add();
    void json();
    void nestedJson();
    void unknownTypes();
    void createItem();
    void translate();
    void mermaid();
    void mergeMermaid();
};
