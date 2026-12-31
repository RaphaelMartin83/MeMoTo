#include <QObject>
#include <QTest>

class TestI_ConfigurationContent: public QObject
{
    Q_OBJECT
private slots:
    void keyboard();
    void listener();
    void width();
};
