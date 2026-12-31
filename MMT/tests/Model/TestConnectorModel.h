#include <QObject>
#include <QTest>

class TestConnectorModel: public QObject
{
    Q_OBJECT
private slots:
    void json();
    void forcedPath();
};
