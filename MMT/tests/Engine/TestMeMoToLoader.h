#include <QObject>
#include <QTest>

class TestMeMoToLoader: public QObject
{
    Q_OBJECT
private slots:
    void init();
    void arrayRoundTrip();
    void windowsEndOfLines();
    void invalidArray();
    void fileRoundTrip();
    void missingFile();
};
