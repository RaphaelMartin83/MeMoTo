#ifndef I_FILEDESTINATIONCONFIGURATION_H
#define I_FILEDESTINATIONCONFIGURATION_H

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

// A form which asks where a file has to be written
class I_FileDestinationConfiguration:
        public I_ConfigurationContent,
        public I_ConfigLineEditListener
{
    Q_OBJECT

public:
    I_FileDestinationConfiguration(const QString& p_Context, const QString& p_Extension);

    QString getFilePathAndName();
    void setFileName(const QString& p_FileName);
    void setPath(const QString& p_Path);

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
    // Adds a field before the name and the path
    void addFirstField(const QString& p_Label, QWidget* p_Field);
    void setExtension(const QString& p_Extension);

    virtual void destinationSelected(const QString& p_File) = 0;
    virtual void destinationCanceled() = 0;

private:
    QString m_Extension;

    QGridLayout* m_Layout;

    QLabel* m_ContextLabel;
    QLabel* m_FilePathLabel;
    ConfigLineEdit* m_FilePathEdit;
    QLabel* m_FileNameLabel;
    ConfigLineEdit* m_FileNameEdit;

    QPushButton* m_OKButton;
    QPushButton* m_CancelButton;

    // File browsing mecanism
    QFileSystemModel* m_FileSystemModel;
    QFileIconProvider* m_FileIconProvider;
    QTreeView* m_TreeView;
};

#endif // I_FILEDESTINATIONCONFIGURATION_H
