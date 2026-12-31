#include <QObject>
#include <QTest>

class TestI_SquarishGraphicsItem: public QObject
{
    Q_OBJECT
private slots:
    void init();
    void select_data();
    void select();
    void fullSelection();
    void translate();
    void resize_data();
    void resize();
    void resizeTooSmall();
    void child();
    void fitContent_data();
    void fitContent();
    void handles();
    void isItYou();
    void color();
    void json();
    void savedColor_data();
    void savedColor();
    void defaultColor();
};
