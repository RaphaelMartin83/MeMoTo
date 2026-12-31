#include <QObject>
#include <QTest>

class TestNamespaceConfiguration: public QObject
{
    Q_OBJECT
private slots:
    void fields();
    void focus();
    void okAndCancel();
    void noListener();
};
