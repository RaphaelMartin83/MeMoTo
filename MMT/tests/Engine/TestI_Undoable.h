#include <QObject>
#include <QTest>

class TestI_Undoable: public QObject
{
    Q_OBJECT
private slots:
    void undoRedo();
    void newChangeDropsRedo();
    void limitedHistory();
};
