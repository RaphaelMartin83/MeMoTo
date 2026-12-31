#include <QObject>
#include <QTest>

class TestItemModel: public QObject
{
    Q_OBJECT
private slots:
    void newItem();
    void json();
    void missingValues();
    void mermaid();
};
