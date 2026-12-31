#include <QObject>
#include <QTest>

class TestAssociationConfiguration: public QObject
{
    Q_OBJECT
private slots:
    void style();
    void text();
    void okAndCancel();
    void noListener();
};
