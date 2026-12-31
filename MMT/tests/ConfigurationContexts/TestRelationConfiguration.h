#include <QObject>
#include <QTest>

class TestRelationConfiguration: public QObject
{
    Q_OBJECT
private slots:
    void fields();
    void withoutText();
    void tabOrder();
    void okAndCancel();
    void noListener();
};
