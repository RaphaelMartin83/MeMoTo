#include <QObject>
#include <QTest>

class TestMermaidMember: public QObject
{
    Q_OBJECT
private slots:
    void members_data();
    void members();
    void onlyExported_data();
    void onlyExported();
    void templates_data();
    void templates();
    void withoutTemplate();
};
