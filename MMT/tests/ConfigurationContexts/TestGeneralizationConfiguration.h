#include <QObject>
#include <QTest>

class TestGeneralizationConfiguration: public QObject
{
    Q_OBJECT
private slots:
    void autoRoute();
    void curved();
    void focus();
    void okAndCancel();
    void noListener();
};
