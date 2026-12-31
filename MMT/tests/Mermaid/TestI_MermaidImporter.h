#include <QObject>
#include <QTest>

class TestI_MermaidImporter: public QObject
{
    Q_OBJECT
private slots:
    void otherTypes_data();
    void otherTypes();
    void lines_data();
    void lines();
    void remarks();
    void itemsArePlaced();
    void colors_data();
    void colors();
    void unescape_data();
    void unescape();
    void keptByDiagram();
    void keptByItems();
    void notes();
};
