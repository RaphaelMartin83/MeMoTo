#include <QObject>
#include <QTest>

class TestTools: public QObject
{
    Q_OBJECT
private slots:
    void properties();
    void clickCreatesItem();
    void jsonCreatesItem();
    void pasteCreatesItemAtCursor_data();
    void pasteCreatesItemAtCursor();
    void pasteNeedsDiagram();
    void connectorAutoRoute();
    void connectorForcedPath();
    void connectorCancelled();
    void connectorFromJson();
};
