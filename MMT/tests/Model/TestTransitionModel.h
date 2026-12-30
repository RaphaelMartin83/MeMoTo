#include <QObject>
#include <QTest>

class TestTransitionModel: public QObject
{
    Q_OBJECT
private slots:
    void json();
    void missingValues();
};
