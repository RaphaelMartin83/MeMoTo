#include <QObject>
#include <QTest>

#include <Engine/I_ExportConfigurationListener.h>

class TestExportConfiguration: public QObject,
        public I_ExportConfigurationListener
{
    Q_OBJECT
private slots:
    void filePathAndName();
    void formats_data();
    void formats();
    void ok();
    void okWithMissingFolder();
    void cancel();
    void noListener();
    void writtenPath();
    void selectedPath();
    void focus();
    void tabOrder();

public:
    virtual void fileSelectedForExport(ExportFormat p_Format, QString p_File)
    {
        m_Selected.append(p_File);
        m_Format = p_Format;
    }
    virtual void exportCanceled() { m_cancelCount++; }

private:
    QStringList m_Selected;
    ExportFormat m_Format = ExportFormat::SVG;
    unsigned int m_cancelCount = 0U;
};
