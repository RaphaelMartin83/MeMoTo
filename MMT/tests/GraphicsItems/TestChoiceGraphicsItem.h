#include <QObject>
#include <QTest>

class TestChoiceGraphicsItem: public QObject
{
    Q_OBJECT
private slots:
    void init();
    void fullSelection();
    void corners_data();
    void corners();
    void handles();
    void resize_data();
    void resize();
    void translate();
    void configuration();
    void search();
    void json();
};
