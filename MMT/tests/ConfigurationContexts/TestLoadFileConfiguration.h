#include <QObject>
#include <QTemporaryDir>
#include <QTest>

#include <Engine/I_LoadFileConfigurationListener.h>

class TestLoadFileConfiguration: public QObject,
        public I_LoadFileConfigurationListener
{
    Q_OBJECT
private slots:
    void init();
    void ok();
    void okOnlyWithMemotoFiles_data();
    void okOnlyWithMemotoFiles();
    void cancel();
    void noListener();
    void writtenPath();
    void selectedPath();
    void focus();

public:
    virtual void fileSelectedForLoading(QString p_File) { m_Selected.append(p_File); }
    virtual void fileLoadingCanceled() { m_cancelCount++; }

private:
    // Creates an empty file into the temporary folder and returns its path
    QString createFile(const QString& p_Name);

    QTemporaryDir m_Dir;
    QStringList m_Selected;
    unsigned int m_cancelCount = 0U;
};
