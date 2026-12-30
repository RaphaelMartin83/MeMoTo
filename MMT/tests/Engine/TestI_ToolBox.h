#include <QObject>
#include <QTest>

class TestI_ToolBox: public QObject
{
    Q_OBJECT
private slots:
    void selectByID();
    void useTool();
    void withoutListener();
};
