#include <QObject>
#include <QTest>

class TestExternalClassConfiguration: public QObject
{
    Q_OBJECT
private slots:
    void fields();
    void resolvedPath_data();
    void resolvedPath();
    void openStartsNewInstance();
    void focus();
    void okAndCancel();
    void noListener();
    void colorWithoutName();
};
