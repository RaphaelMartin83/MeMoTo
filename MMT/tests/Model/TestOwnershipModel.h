#include <QObject>
#include <QTest>

class TestOwnershipModel: public QObject
{
    Q_OBJECT
private slots:
    void json();
    void text();
};
