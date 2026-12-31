#include <QObject>
#include <QTest>

class TestClassModel: public QObject
{
    Q_OBJECT
private slots:
    void json();
    void missingValues();
    void stereotype();
};
