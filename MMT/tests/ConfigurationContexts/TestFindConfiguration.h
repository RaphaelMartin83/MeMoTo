#include <QObject>
#include <QTest>

#include <Engine/I_FindConfigurationListener.h>

class TestFindConfiguration: public QObject,
        public I_FindConfigurationListener
{
    Q_OBJECT
private slots:
    void init();
    void typesFillFieldsAndOccurences();
    void fieldFiltersOccurences();
    void searchIsCaseInsensitive();
    void selectionOffset();
    void ok();
    void okWithoutSelection();
    void cancel();
    void focus();

public:
    // The fake diagram contains classes only
    virtual QStringList getFieldsOfType(QString p_Type)
    {
        return ("Classes" == p_Type) ? (QStringList() << "Name" << "Methods") : QStringList("ID");
    }
    virtual QStringList getAllDataOfTypeAndField(QString p_Type, QString p_Field)
    {
        if( "Classes" != p_Type )
        {
            return QStringList();
        }
        return ("Name" == p_Field) ? (QStringList() << "Server" << "Client" << "Client" << "Observer")
                                   : (QStringList() << "start()");
    }
    virtual void findConfigurationValidated(QString p_Type, QString p_Field, QString p_Data,
                                            unsigned int p_selectionOffset)
    {
        m_Calls.append(QString("validated %1 %2 %3 %4").arg(p_Type, p_Field, p_Data).arg(p_selectionOffset));
    }
    virtual void findConfigurationCanceled() { m_Calls.append("canceled"); }
    virtual void focusOnItem(QString p_Type, QString p_Field, QString p_Data, unsigned short p_findOffset,
                             bool p_Select = false, bool p_CaseSensitive = true)
    {
        m_Calls.append(QString("focus %1 %2 %3 %4").arg(p_Type, p_Field, p_Data).arg(p_findOffset));
    }

private:
    QStringList m_Calls;
};
