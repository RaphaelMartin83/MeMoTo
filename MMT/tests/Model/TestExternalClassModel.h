#include <QObject>
#include <QTest>

class TestExternalClassModel: public QObject
{
    Q_OBJECT
private slots:
    void json();
    void contentIsNotSaved();
};
