#include <QObject>
#include <QTest>

class TestModelDependencies: public QObject
{
    Q_OBJECT
private slots:
    void includesOnlyModel();
};
