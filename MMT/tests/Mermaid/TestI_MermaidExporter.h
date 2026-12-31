#include <QObject>
#include <QTest>

class TestI_MermaidExporter: public QObject
{
    Q_OBJECT
private slots:
    void layout();
    void identifiers_data();
    void identifiers();
    void identifiersAreUnique();
    void escape_data();
    void escape();
    void quote();
    void style();
    void keptStyle_data();
    void keptStyle();
    void keptData();
    void keptIdentifiers();
    void notes();
};
