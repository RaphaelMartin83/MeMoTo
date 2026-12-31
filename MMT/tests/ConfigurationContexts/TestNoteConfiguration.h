#include <QObject>
#include <QTest>

class TestNoteConfiguration: public QObject
{
    Q_OBJECT
private slots:
    void text();
    void focus();
    void okAndCancel();
    void noListener();
};
