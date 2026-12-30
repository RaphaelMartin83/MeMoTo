#include <QObject>
#include <QTest>

class TestHandleGraphicsItem: public QObject
{
    Q_OBJECT
private slots:
    void init();
    void selection();
    void selectForConnection();
    void isItYou();
    void move();
    void notSearchable();
};
