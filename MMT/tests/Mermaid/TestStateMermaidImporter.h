#include <QObject>
#include <QTest>

class TestStateMermaidImporter: public QObject
{
    Q_OBJECT
private slots:
    void otherType();
    void items_data();
    void items();
    void description_data();
    void description();
    void label_data();
    void label();
    void transitions();
    void remarks_data();
    void remarks();
    void colors();
    void roundTrip();
    void severalLines();
    void notes_data();
    void notes();
    void nothingIsLost();
};
