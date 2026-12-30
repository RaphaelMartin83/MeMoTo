#include <QObject>
#include <QTest>

class TestClassMermaidExporter: public QObject
{
    Q_OBJECT
private slots:
    void empty();
    void classes();
    void members_data();
    void members();
    void hiddenContent();
    void contained();
    void connectors();
    void unknownEnds();
};
