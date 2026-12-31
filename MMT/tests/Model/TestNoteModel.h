#include <QObject>
#include <QTest>

class TestNoteModel: public QObject
{
    Q_OBJECT
private slots:
    void json();
};
