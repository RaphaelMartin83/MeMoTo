#include <QObject>
#include <QTest>

class TestClassMermaidImporter: public QObject
{
    Q_OBJECT
private slots:
    void otherType();
    void classes_data();
    void classes();
    void members_data();
    void members();
    void relations_data();
    void relations();
    void remarks_data();
    void remarks();
    void namespaces();
    void contained();
    void impossibleContained_data();
    void impossibleContained();
    void colors();
    void roundTrip();
};
