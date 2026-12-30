#include <QObject>
#include <QTest>

#include <Engine/I_CloseWithoutSavingConfigurationListener.h>

class TestCloseWithoutSavingConfiguration: public QObject,
        public I_CloseWithoutSavingConfigurationListener
{
    Q_OBJECT
private slots:
    void save();
    void closeAnyway();
    void noListener();

public:
    virtual void saveBeforeClosing() { m_saveCount++; }
    virtual void closeAndDropChanges() { m_dropCount++; }

private:
    unsigned int m_saveCount = 0U;
    unsigned int m_dropCount = 0U;
};
