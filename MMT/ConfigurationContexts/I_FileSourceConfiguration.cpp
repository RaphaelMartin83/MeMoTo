#include <QScroller>
#include <QStandardPaths>
#include <QFileInfo>

#include <CommonGraphics/ConfigLineEdit.h>
#include <ConfigurationContexts/I_FileSourceConfiguration.h>

I_FileSourceConfiguration::I_FileSourceConfiguration(const QString& p_Context, const QStringList& p_Extensions):
    m_Extensions(p_Extensions)
{
    // Init widgets
    m_ContextLabel = new QLabel(p_Context);
    m_ContextLabel->setFixedHeight(30);

    QStringList l_FilterTypes;
    for( const QString& i_extension: m_Extensions )
    {
        l_FilterTypes.append("*" + i_extension);
    }
    m_FileNameLabel = new QLabel("Path and name: (" + l_FilterTypes.join(", ") + ")");
    m_FileNameEdit = new ConfigLineEdit(this);
    m_FileNameEdit->setText(QStandardPaths::writableLocation(QStandardPaths::HomeLocation));

    // File browsing mecanism
    m_FileSystemModel = new QFileSystemModel();
    m_FileIconProvider = new QFileIconProvider();
    m_FileSystemModel->setIconProvider(m_FileIconProvider);
    m_FileSystemModel->setRootPath(QStandardPaths::writableLocation(QStandardPaths::HomeLocation));
    m_FileSystemModel->setReadOnly(true);
    m_FileSystemModel->setOption(QFileSystemModel::DontUseCustomDirectoryIcons);
    m_FileSystemModel->setOption(QFileSystemModel::DontWatchForChanges);
    m_FileSystemModel->setNameFilterDisables(false);
    m_FileSystemModel->setNameFilters(l_FilterTypes);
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
    m_Layout->addWidget(m_FileNameLabel, l_row++, 0, 1, -1, Qt::Alignment());
    m_Layout->addWidget(m_FileNameEdit, l_row++, 0, 1, -1, Qt::Alignment());
    m_Layout->addWidget(m_TreeView, l_row++, 0, 1, -1, Qt::Alignment());
    m_Layout->addWidget(m_OKButton, l_row, 0, 1, 1, Qt::Alignment());
    m_Layout->addWidget(m_CancelButton, l_row++, 1, 1, 1, Qt::Alignment());

    this->setVisible(false);

    this->setLayout(m_Layout);

    // Setup events
    connect(m_OKButton, &QPushButton::clicked, this, &I_FileSourceConfiguration::OKPressed);
    connect(m_CancelButton, &QPushButton::clicked, this, &I_FileSourceConfiguration::CancelPressed);
    connect(m_TreeView, &QTreeView::clicked,
            this, &I_FileSourceConfiguration::selectedPathChanged);
    connect(m_TreeView, &QTreeView::pressed,
            this, &I_FileSourceConfiguration::selectedPathChanged);
    connect(m_TreeView, &QTreeView::doubleClicked,
            this, &I_FileSourceConfiguration::OKPressed);
    connect(m_FileNameEdit, &QLineEdit::textEdited,
            this, &I_FileSourceConfiguration::writtenPathChanged);
}

QString I_FileSourceConfiguration::getFilePathAndName()
{
    return m_FileNameEdit->text();
}
void I_FileSourceConfiguration::setFilePathAndName(const QString& p_FileName)
{
    m_FileNameEdit->setText(p_FileName);
}

void I_FileSourceConfiguration::selectedPathChanged(const QModelIndex& p_Index)
{
    m_FileNameEdit->setText(m_FileSystemModel->filePath(p_Index));

    if( this->currentFileIsOK() )
    {
        m_FileNameEdit->setStyleSheet("");
    }
    else
    {
        m_FileNameEdit->setStyleSheet("color: red");
    }
}

void I_FileSourceConfiguration::writtenPathChanged()
{
    QFile l_File(m_FileNameEdit->text());
    if( l_File.exists() )
    {
        m_TreeView->setCurrentIndex(m_FileSystemModel->index(m_FileNameEdit->text()));
        m_TreeView->expand(m_TreeView->currentIndex());
    }
    if( this->currentFileIsOK() )
    {
        m_FileNameEdit->setStyleSheet("color: black");
    }
    else
    {
        m_FileNameEdit->setStyleSheet("color: red");
    }
}

bool I_FileSourceConfiguration::currentFileIsOK() const
{
    QFile l_File(m_FileNameEdit->text());
    QFileInfo l_FileInfo(m_FileNameEdit->text());

    return  (l_File.exists()) &&
            (l_FileInfo.isFile()) &&
            (l_FileInfo.isReadable()) &&
            m_Extensions.contains("." + l_FileInfo.suffix());
}

// I_ConfigurationContent
void I_FileSourceConfiguration::setFocusOnFirstZone()
{
    m_FileNameEdit->setFocus();
}

// I_ConfigLineEditListener
void I_FileSourceConfiguration::enterPressed()
{
    this->OKPressed();
}
void I_FileSourceConfiguration::escapePressed()
{
    this->CancelPressed();
}

void I_FileSourceConfiguration::OKPressed()
{
    if( this->currentFileIsOK() )
    {
        this->sourceSelected(this->getFilePathAndName());
    }
}
void I_FileSourceConfiguration::CancelPressed()
{
    this->sourceCanceled();
}
