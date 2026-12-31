#include <QObject>
#include <QTest>

class TestStateModel: public QObject
{
    Q_OBJECT
private slots:
    void json();
    void description();
};
