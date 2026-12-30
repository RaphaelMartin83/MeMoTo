#ifndef I_FILESOURCECONFIGURATION_H
#define I_FILESOURCECONFIGURATION_H

#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QFileSystemModel>
#include <QFileIconProvider>
#include <QTreeView>
#include <QTreeWidgetItem>

#include <Engine/I_ConfigurationContent.h>
#include <Engine/I_ConfigLineEditListener.h>

#include <CommonGraphics/ConfigLineEdit.h>

// A form which asks which file has to be read
class I_FileSourceConfiguration:
        public I_ConfigurationContent,
        public I_ConfigLineEditListener
{
    Q_OBJECT

public:
    // Extensions are the ones of the files which can be chosen, with their dot
    I_FileSourceConfiguration(const QString& p_Context, const QStringList& p_Extensions);

    QString getFilePathAndName();
    void setFilePathAndName(const QString& p_File);

    // I_ConfigurationContent
    void setFocusOnFirstZone();

    // I_ConfigLineEditListener
    void enterPressed();
    void escapePressed();

public slots:
    void OKPressed();
    void CancelPressed();
    void selectedPathChanged(const QModelIndex& p_Index);
    void writtenPathChanged();

protected:
    virtual void sourceSelected(const QString& p_File) = 0;
    virtual void sourceCanceled() = 0;

private:
    bool currentFileIsOK() const;

    QStringList m_Extensions;

    QGridLayout* m_Layout;

    QLabel* m_ContextLabel;
    QLabel* m_FileNameLabel;
    ConfigLineEdit* m_FileNameEdit;

    QPushButton* m_OKButton;
    QPushButton* m_CancelButton;

    // File browsing mecanism
    QFileSystemModel* m_FileSystemModel;
    QFileIconProvider* m_FileIconProvider;
    QTreeView* m_TreeView;
};

#endif // I_FILESOURCECONFIGURATION_H
