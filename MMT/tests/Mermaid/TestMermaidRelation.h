#include <QObject>
#include <QTest>

class TestMermaidRelation: public QObject
{
    Q_OBJECT
private slots:
    void relations_data();
    void relations();
    void expression();
};
