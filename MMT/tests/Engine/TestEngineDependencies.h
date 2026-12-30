#include <QObject>
#include <QTest>

class TestEngineDependencies: public QObject
{
    Q_OBJECT
private slots:
    void includesOnlyEngine();
};
