#include <QObject>
#include <QTest>

class TestHumanReadableColor: public QObject
{
    Q_OBJECT
private slots:
    void knownColor();
    void unknownColor();
};
