#include <QObject>
#include <QTemporaryDir>
#include <QTest>

#include <Engine/I_ImportConfigurationListener.h>

class TestImportConfiguration: public QObject,
        public I_ImportConfigurationListener
{
    Q_OBJECT
private slots:
    void init();
    void ok();
    void okOnlyWithMermaidFiles_data();
    void okOnlyWithMermaidFiles();
    void cancel();
    void noListener();
    void writtenPath();
    void selectedPath();
    void focus();

public:
    virtual void fileSelectedForImport(QString p_File) { m_Selected.append(p_File); }
    virtual void importCanceled() { m_cancelCount++; }

private:
    // Creates an empty file into the temporary folder and returns its path
    QString createFile(const QString& p_Name);

    QTemporaryDir m_Dir;
    QStringList m_Selected;
    unsigned int m_cancelCount = 0U;
};
