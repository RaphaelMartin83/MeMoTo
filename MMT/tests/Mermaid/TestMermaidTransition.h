#include <QObject>
#include <QTest>

class TestMermaidTransition: public QObject
{
    Q_OBJECT
private slots:
    void labels_data();
    void labels();
    void changedLabel();
};
