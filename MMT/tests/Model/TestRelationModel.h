#include <QObject>
#include <QTest>

class TestRelationModel: public QObject
{
    Q_OBJECT
private slots:
    void json();
    void missingValues();
};
