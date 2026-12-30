#include <QObject>
#include <QTest>

class TestMouseTool: public QObject
{
    Q_OBJECT
private slots:
    void properties();
    void leftClickSelects();
    void leftClickWithControlAddsToSelection();
    void rightClickMovesSelection();
    void rightClickTranslatesMultipleSelection();
    void rightClickWithoutSelection();
};
