#include <QObject>
#include <QTest>

class TestMermaidDependencies: public QObject
{
    Q_OBJECT
private slots:
    void includesOnlyModel();
};
