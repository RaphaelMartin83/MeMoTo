#include <QObject>
#include <QTest>

class TestStateGraphicsItem: public QObject
{
    Q_OBJECT
private slots:
    void init();
    void actions();
    void selection();
    void configuration();
    void search();
    void json();
    void description();
};
