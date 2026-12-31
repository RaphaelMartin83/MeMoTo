#include <QObject>
#include <QTest>

class TestStateConfiguration: public QObject
{
    Q_OBJECT
private slots:
    void fields();
    void color();
    void focus();
    void okAndCancel();
    void noListener();
    void colorWithoutName();
};
