#include <QObject>
#include <QTest>

#include <Engine/I_SaveFileConfigurationListener.h>

class TestSaveFileConfiguration: public QObject,
        public I_SaveFileConfigurationListener
{
    Q_OBJECT
private slots:
    void filePathAndName();
    void ok();
    void okWithMissingFolder();
    void cancel();
    void noListener();
    void writtenPath();
    void selectedPath();
    void focus();

public:
    virtual void fileSelectedForSaving(QString p_File) { m_Selected.append(p_File); }
    virtual void fileSavingCanceled() { m_cancelCount++; }

private:
    QStringList m_Selected;
    unsigned int m_cancelCount = 0U;
};
