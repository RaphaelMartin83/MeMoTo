#include <QScroller>
#include <QStandardPaths>

#include <CommonGraphics/ConfigLineEdit.h>
#include <ConfigurationContexts/I_FileDestinationConfiguration.h>

// Rows let empty after the context, for addFirstField
static const unsigned short FIRST_FIELD_ROWS = 2U;

I_FileDestinationConfiguration::I_FileDestinationConfiguration(const QString& p_Context, const QString& p_Extension):
    m_Extension(p_Extension)
{
    // Init widgets
    m_ContextLabel = new QLabel(p_Context);
    m_ContextLabel->setFixedHeight(30);

    m_FileNameLabel = new QLabel("Name: (without extension)");
    m_FileNameEdit = new ConfigLineEdit(this);
    m_FilePathLabel = new QLabel("Path:");
    m_FilePathEdit = new ConfigLineEdit(this);
    m_FilePathEdit->setText(QStandardPaths::writableLocation(QStandardPaths::HomeLocation) + QDir::separator());

    // File browsing mecanism
    m_FileSystemModel = new QFileSystemModel();
    m_FileIconProvider = new QFileIconProvider();
    m_FileSystemModel->setIconProvider(m_FileIconProvider);
    m_FileSystemModel->setRootPath(QStandardPaths::writableLocation(QStandardPaths::HomeLocation));
    m_FileSystemModel->setReadOnly(true);
    m_FileSystemModel->setOption(QFileSystemModel::DontUseCustomDirectoryIcons);
    m_FileSystemModel->setOption(QFileSystemModel::DontWatchForChanges);
    m_FileSystemModel->setFilter(QDir::Filter::Dirs);
    m_TreeView = new QTreeView();
    m_TreeView->setModel(m_FileSystemModel);
    m_TreeView->setIndentation(20);
    m_TreeView->setSortingEnabled(true);
    m_TreeView->hideColumn(1);
    m_TreeView->hideColumn(2);
    m_TreeView->hideColumn(3);
    m_TreeView->setColumnWidth(0, 2000);
    m_TreeView->setRootIndex(m_FileSystemModel->index(QStandardPaths::writableLocation(QStandardPaths::HomeLocation)));
    m_TreeView->setRootIsDecorated(true);
    QScroller::grabGesture(m_TreeView, QScroller::TouchGesture);
    QScroller::grabGesture(m_TreeView, QScroller::MiddleMouseButtonGesture);

    m_OKButton = new QPushButton("OK");
    m_CancelButton = new QPushButton("Cancel");

    // Layout
    m_Layout = new QGridLayout();
    unsigned short l_row = 0U;
    m_Layout->addWidget(m_ContextLabel, l_row++, 0, 1, -1, Qt::Alignment());
    l_row += FIRST_FIELD_ROWS;
    m_Layout->addWidget(m_FileNameLabel, l_row++, 0, 1, -1, Qt::Alignment());
    m_Layout->addWidget(m_FileNameEdit, l_row++, 0, 1, -1, Qt::Alignment());
    m_Layout->addWidget(m_FilePathLabel, l_row++, 0, 1, -1, Qt::Alignment());
    m_Layout->addWidget(m_FilePathEdit, l_row++, 0, 1, -1, Qt::Alignment());
    m_Layout->addWidget(m_TreeView, l_row++, 0, 1, -1, Qt::Alignment());
    m_Layout->addWidget(m_OKButton, l_row, 0, 1, 1, Qt::Alignment());
    m_Layout->addWidget(m_CancelButton, l_row++, 1, 1, 1, Qt::Alignment());

    this->setVisible(false);

    this->setLayout(m_Layout);

    // Setup events
    connect(m_OKButton, &QPushButton::clicked, this, &I_FileDestinationConfiguration::OKPressed);
    connect(m_CancelButton, &QPushButton::clicked, this, &I_FileDestinationConfiguration::CancelPressed);
    connect(m_TreeView, &QTreeView::clicked,
            this, &I_FileDestinationConfiguration::selectedPathChanged);
    connect(m_TreeView, &QTreeView::pressed,
            this, &I_FileDestinationConfiguration::selectedPathChanged);
    connect(m_TreeView, &QTreeView::doubleClicked,
            this, &I_FileDestinationConfiguration::OKPressed);
    connect(m_FilePathEdit, &QLineEdit::textEdited,
            this, &I_FileDestinationConfiguration::writtenPathChanged);
}

void I_FileDestinationConfiguration::addFirstField(const QString& p_Label, QWidget* p_Field)
{
    m_Layout->addWidget(new QLabel(p_Label), 1, 0, 1, -1, Qt::Alignment());
    m_Layout->addWidget(p_Field, 2, 0, 1, -1, Qt::Alignment());

    // It has been created last, but tab has to follow what is displayed
    const QList<QWidget*> l_Order = { p_Field, m_FileNameEdit, m_FilePathEdit, m_TreeView, m_OKButton, m_CancelButton };
    for( int i_widget = 1; i_widget < l_Order.count(); i_widget++ )
    {
        QWidget::setTabOrder(l_Order[i_widget - 1], l_Order[i_widget]);
    }
}
void I_FileDestinationConfiguration::setExtension(const QString& p_Extension)
{
    m_Extension = p_Extension;
}

QString I_FileDestinationConfiguration::getFilePathAndName()
{
    return m_FilePathEdit->text() + QDir::separator() + m_FileNameEdit->text() + m_Extension;
}
void I_FileDestinationConfiguration::setFileName(const QString& p_FileName)
{
    m_FileNameEdit->setText(p_FileName);
}
void I_FileDestinationConfiguration::setPath(const QString& p_Path)
{
    m_FilePathEdit->setText(p_Path);
}

void I_FileDestinationConfiguration::selectedPathChanged(const QModelIndex& p_Index)
{
    m_FilePathEdit->setText(m_FileSystemModel->filePath(p_Index));
}

void I_FileDestinationConfiguration::writtenPathChanged()
{
    QDir l_Dir(m_FilePathEdit->text());

    if( true == l_Dir.exists() )
    {
        m_FilePathEdit->setStyleSheet("");
        m_TreeView->setCurrentIndex(m_FileSystemModel->index(m_FilePathEdit->text()));
        m_TreeView->expand(m_TreeView->currentIndex());
    }
    else
    {
        m_FilePathEdit->setStyleSheet("color: red");
    }
}

// I_ConfigurationContent
void I_FileDestinationConfiguration::setFocusOnFirstZone()
{
    m_FileNameEdit->setFocus();
}

// I_ConfigLineEditListener
void I_FileDestinationConfiguration::enterPressed()
{
    this->OKPressed();
}
void I_FileDestinationConfiguration::escapePressed()
{
    this->CancelPressed();
}

void I_FileDestinationConfiguration::OKPressed()
{
    if( true == QDir(m_FilePathEdit->text()).exists() )
    {
        this->destinationSelected(this->getFilePathAndName());
    }
}
void I_FileDestinationConfiguration::CancelPressed()
{
    this->destinationCanceled();
}
