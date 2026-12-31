#include <QObject>
#include <QTest>

class TestClassGraphicsItem: public QObject
{
    Q_OBJECT
private slots:
    void init();
    void content();
    void hideContent();
    void selection();
    void configuration();
    void search();
    void json();
    void jsonWithoutContent();
    void stereotype();
};
