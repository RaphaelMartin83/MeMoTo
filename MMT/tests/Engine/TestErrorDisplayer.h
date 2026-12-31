#include <QObject>
#include <QTest>

class TestErrorDisplayer: public QObject
{
    Q_OBJECT
private slots:
    void displayError();
    void okClosesConfiguration();
    void copyToClipboard();
};
