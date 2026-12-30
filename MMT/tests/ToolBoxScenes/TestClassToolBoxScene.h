#include <QObject>
#include <QTest>

class TestClassToolBoxScene: public QObject
{
    Q_OBJECT
private slots:
    void tools();
    void drawing();
    void clickSelectsTool_data();
    void clickSelectsTool();
    void selectByID();
};
