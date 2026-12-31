#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsScene>
#include <QGraphicsRectItem>
#include <QGridLayout>
#include <QLabel>
#include <QMimeData>
#include <QPushButton>
#include <QMenuBar>
#include <QSplitter>

#include <I_MainWindowListener.h>

#include <Engine/I_DiagramContainer.h>
#include <Engine/DiagramGraphicsView.h>
#include <Engine/I_SaveFileConfigurationListener.h>
#include <Engine/I_LoadFileConfigurationListener.h>
#include <Engine/I_CloseWithoutSavingConfigurationListener.h>
#include <Engine/I_ExportConfigurationListener.h>
#include <Engine/I_ImportConfigurationListener.h>
#include <Engine/I_FileManager.h>


class MainWindow : public QMainWindow,
        public I_SaveFileConfigurationListener,
        public I_LoadFileConfigurationListener,
        public I_CloseWithoutSavingConfigurationListener,
        public I_ExportConfigurationListener,
        public I_ImportConfigurationListener
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    MainWindow(const char* argv, QWidget *parent = nullptr);
    ~MainWindow();

    void dragMoveEvent(QDragMoveEvent* event) override;
    void dragEnterEvent(QDragEnterEvent* event) override;
    void dragLeaveEvent(QDragLeaveEvent* event) override;
    void dropEvent(QDropEvent* event) override;

    void show();
    void updateTitle();

    I_DiagramContainer* getCurrentDiagram();
    void addDiagram(I_DiagramContainer* p_Diagram);

    void switchToContext(unsigned short p_ContextID, bool p_Force = false);
    void registerFileManager(I_FileManager* fileManager);
    void registerDiagramListener(I_DiagramListener* diagramListener);
    void registerListener(I_MainWindowListener* listener);
    void initGUI(const QIcon& logo);

    void displayDropView();
    void hideDropView();

    // I_SaveFileConfigurationListener
    virtual void fileSelectedForSaving(QString p_File) override;
    virtual void fileSavingCanceled() override;

    // I_LoadFileConfigurationListener
    void fileSelectedForLoading(QString p_File) override;
    void fileLoadingCanceled() override;

    // I_CloseWithoutSavingConfigurationListener
    void saveBeforeClosing() override;
    void closeAndDropChanges() override;

    // I_ExportConfigurationListener
    void fileSelectedForExport(ExportFormat p_Format, QString p_File) override;
    void exportCanceled() override;

    // I_ImportConfigurationListener
    void fileSelectedForImport(QString p_File) override;
    void importCanceled() override;

private slots:
    void NextButtonPressed();
    void PrevButtonPressed();

    void newMenuClicked();
    void openMenuClicked();
    void openNewMenuClicked();
    void saveMenuClicked();
    void saveAsMenuClicked();

    void undoMenuClicked();
    void redoMenuClicked();
    void copyMenuClicked();
    void pasteMenuClicked();
    void shareMenuClicked();
    void findMenuClicked();
    void exportMenuClicked();
    void importMenuClicked();

public slots:
    void closeEvent(QCloseEvent* p_event) override;

private:
    // Path of the diagram file being dragged, empty if it is anything else
    static QString getDraggedFile(const QMimeData* p_Data);

    void keyPressEvent(QKeyEvent* p_Event) override;
    void keyReleaseEvent(QKeyEvent* p_Event) override;
    void changeEvent(QEvent* p_Event) override;
    void showEvent(QShowEvent* p_Event) override;
    void showFirstTools();
    void savePressed(bool p_alwaysOpen=false);
    void loadPressed(bool p_alwaysOpen=false);
    void findPressed();

    QLabel* m_DropFileLabel;

    QMenuBar* m_MenuBar;
    QMenu* m_FileMenu;
    QMenu* m_EditMenu;

    QGridLayout* m_mainLayout;
    QSplitter* m_splitter;
    QWidget* m_centralWidget;

    QPushButton* m_PrevDiagButton;
    QPushButton* m_NextDiagButton;

    QGraphicsView* m_ToolBoxView;
    DiagramGraphicsView* m_DiagramView;

    QList<I_DiagramContainer*> m_Diagrams;
    unsigned short m_CurrentDiagramID;

    I_FileManager* m_FileManager;
    I_MainWindowListener* m_Listener;

    bool m_isControlBeingPressed;
};
#endif // MAINWINDOW_H
