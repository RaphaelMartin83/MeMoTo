#include <QObject>
#include <QTest>

class TestClassConfiguration: public QObject
{
    Q_OBJECT
private slots:
    void fields();
    void lists();
    void emptyItemIsAlwaysAvailable_data();
    void emptyItemIsAlwaysAvailable();
    void focus();
    void okAndCancel();
    void noListener();
    void colorWithoutName();
};
