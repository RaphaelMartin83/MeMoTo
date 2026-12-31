#include <QObject>
#include <QTest>

class TestNoteGraphicsItem: public QObject
{
    Q_OBJECT
private slots:
    void init();
    void textFits();
    void selection();
    void configuration();
    void search();
    void json();
};
