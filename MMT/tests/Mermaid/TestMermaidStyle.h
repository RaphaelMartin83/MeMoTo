#include <QObject>
#include <QTest>

class TestMermaidStyle: public QObject
{
    Q_OBJECT
private slots:
    void fill_data();
    void fill();
    void merge();
    void inheritedColor();
};
