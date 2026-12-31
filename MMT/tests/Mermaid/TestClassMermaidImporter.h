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
    void contained();
    void impossibleContained_data();
    void impossibleContained();
    void colors();
    void roundTrip();
    void stereotypes_data();
    void stereotypes();
    void namespaces_data();
    void namespaces();
    void notes();
    void dashes();
    void nothingIsLost();
};
