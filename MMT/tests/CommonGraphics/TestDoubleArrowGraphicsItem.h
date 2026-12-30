#include <QObject>
#include <QTest>

class TestDoubleArrowGraphicsItem: public QObject
{
    Q_OBJECT
private slots:
    void defaultValues();
    void horizontal();
    void vertical();
    void setters();
};
