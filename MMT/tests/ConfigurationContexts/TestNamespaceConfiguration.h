#include <QObject>
#include <QTest>

class TestNamespaceConfiguration: public QObject
{
    Q_OBJECT
private slots:
    void fields();
    void focus();
    void staysAtTheTop();
    void okAndCancel();
    void noListener();
};
