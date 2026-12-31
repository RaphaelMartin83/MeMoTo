#include <QObject>
#include <QTest>

class TestSMDiagramScene: public QObject
{
    Q_OBJECT
private slots:
    void properties();
    void toolBox();
    void startPosition();
    void roundTrip();
    void mermaid();
    void fromMermaid();
};
