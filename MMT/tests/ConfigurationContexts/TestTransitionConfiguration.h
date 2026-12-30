#include <QObject>
#include <QTest>

class TestTransitionConfiguration: public QObject
{
    Q_OBJECT
private slots:
    void fields();
    void checkBoxes();
    void connectionInfo();
    void focus();
    void okAndCancel();
    void noListener();
};
