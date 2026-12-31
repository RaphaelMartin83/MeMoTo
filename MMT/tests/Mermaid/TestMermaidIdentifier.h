#include <QObject>
#include <QTest>

class TestMermaidIdentifier: public QObject
{
    Q_OBJECT
private slots:
    void fromName_data();
    void fromName();
    void isValid_data();
    void isValid();
};
