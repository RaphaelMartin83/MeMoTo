#include <QObject>
#include <QTest>

class TestChoiceConfiguration: public QObject
{
    Q_OBJECT
private slots:
    void name();
    void focus();
    void okAndCancel();
    void noListener();
};
