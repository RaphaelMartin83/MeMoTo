#include <QObject>
#include <QTest>

class TestNamespaceGraphicsItem: public QObject
{
    Q_OBJECT
private slots:
    void init();
    void selection();
    void configuration();
    void search();
    void json();
};
