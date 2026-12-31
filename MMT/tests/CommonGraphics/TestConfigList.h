#include <QObject>
#include <QTest>

#include <Engine/I_ConfigLineEditListener.h>

class TestConfigList: public QObject, public I_ConfigLineEditListener
{
    Q_OBJECT
private slots:
    void dragAndDrop();
    void escape();
    void enterIsNotForwarded();
    void deleteIsIgnored();
    void regularKeys();

public:
    virtual void enterPressed() { m_enterCount++; }
    virtual void escapePressed() { m_escapeCount++; }

private:
    unsigned int m_enterCount = 0U;
    unsigned int m_escapeCount = 0U;
};
