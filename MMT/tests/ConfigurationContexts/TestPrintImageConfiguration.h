#include <QObject>
#include <QTest>

#include <Engine/I_PrintImageConfigurationListener.h>

class TestPrintImageConfiguration: public QObject,
        public I_PrintImageConfigurationListener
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
    virtual void imageSelectedForPrinting(QString p_File) { m_Selected.append(p_File); }
    virtual void imagePrintingCanceled() { m_cancelCount++; }

private:
    QStringList m_Selected;
    unsigned int m_cancelCount = 0U;
};
