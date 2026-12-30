#include <QObject>
#include <QTest>

#include <Sharing/I_SharingConfigurationListener.h>

class TestSharingConfiguration: public QObject,
        public I_SharingConfigurationListener
{
    Q_OBJECT
private slots:
    void init();
    void fields();
    void running();
    void startClient();
    void startServer();
    void startServerUsesItsOwnPort();
    void stopAndCancel();
    void noListener();
    void focus();

public:
    virtual void sharingHostSelected(const QString& p_Place, const quint16& p_Port)
    {
        m_Calls.append(QString("client %1:%2").arg(p_Place).arg(p_Port));
    }
    virtual void sharingSessionCreationSelected(const quint16& p_Port)
    {
        m_Calls.append(QString("server %1").arg(p_Port));
    }
    virtual void sharingStopped() { m_Calls.append("stopped"); }
    virtual void sharingCanceled() { m_Calls.append("canceled"); }

private:
    QStringList m_Calls;
};
