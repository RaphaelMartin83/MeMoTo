#include <QObject>
#include <QTest>

class TestInitialStateGraphicsItem: public QObject
{
    Q_OBJECT
private slots:
    void init();
    void fullSelection();
    void resize_data();
    void resize();
    void translate();
    void search();
    void json();
};
