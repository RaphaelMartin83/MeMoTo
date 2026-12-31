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
    void arrayIsNotAnObject();
    void fileRoundTrip();
    void saveContent();
    void missingFile();
    void unreadableFile();
    void invalidFile();
    void saveFailure();
    void versionIsWritten();
    void versionIsChecked_data();
    void versionIsChecked();
    void textFile();
};
