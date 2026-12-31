#include <QObject>
#include <QTest>

class TestExternalClassGraphicsItem: public QObject
{
    Q_OBJECT
private slots:
    void init();
    void loadsContentFromFile();
    void keepsContentOnInvalidFile();
    void unknownClass();
    void selection();
    void configuration();
    void json();
    void jsonWithoutPath();
};
