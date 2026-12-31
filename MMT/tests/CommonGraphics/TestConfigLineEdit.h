#include <QObject>
#include <QTest>

#include <Engine/I_ConfigLineEditListener.h>

class TestConfigLineEdit: public QObject, public I_ConfigLineEditListener
{
    Q_OBJECT
private slots:
    void init();
    void enter_data();
    void enter();
    void escape();
    void ignoredKeys_data();
    void ignoredKeys();
    void regularKeys();
    void noListener();

public:
    virtual void enterPressed() { m_enterCount++; }
    virtual void escapePressed() { m_escapeCount++; }

private:
    unsigned int m_enterCount = 0U;
    unsigned int m_escapeCount = 0U;
};
