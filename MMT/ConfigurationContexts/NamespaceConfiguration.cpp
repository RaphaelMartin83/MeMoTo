#include "NamespaceConfiguration.h"

NamespaceConfiguration::NamespaceConfiguration()
{
    // Init widgets
    QLabel* l_NameLabel = new QLabel("Name:");
    l_NameLabel->setFixedHeight(30);
    m_NameEdit = new ConfigLineEdit(static_cast<I_ConfigLineEditListener*>(this));

    // Without a fixed height, it would share the free space with the empty widget
    QLabel* l_ColorLabel = new QLabel("Color:");
    l_ColorLabel->setFixedHeight(30);
    m_ColorSelection = new QComboBox();
    m_ColorSelection->addItems(QColor::colorNames());

    QPushButton* l_CancelButton = new QPushButton("Cancel");
    QPushButton* l_OKButton = new QPushButton("OK");

    // Setup layout
    QGridLayout* l_Layout = new QGridLayout();
    l_Layout->addWidget(l_NameLabel, 0, 0, 1, -1, Qt::Alignment());
    l_Layout->addWidget(m_NameEdit, 1, 0, 1, -1, Qt::Alignment());
    l_Layout->addWidget(l_ColorLabel, 2, 0, 1, -1, Qt::Alignment());
    l_Layout->addWidget(m_ColorSelection, 3, 0, 1, -1, Qt::Alignment());
    l_Layout->addWidget(l_CancelButton, 4, 0, 1, 1, Qt::Alignment());
    l_Layout->addWidget(l_OKButton, 4, 1, 1, 1, Qt::Alignment());
    l_Layout->addWidget(new QWidget(), 5, 0, -1, -1, Qt::Alignment());

    this->setVisible(false);

    this->setLayout(l_Layout);

    // Setup events
    connect(l_OKButton, &QPushButton::clicked, this, &NamespaceConfiguration::OKPressed);
    connect(l_CancelButton, &QPushButton::clicked, this, &NamespaceConfiguration::CancelPressed);
}

QString NamespaceConfiguration::getName() const
{
    return m_NameEdit->text();
}
void NamespaceConfiguration::setName(const QString& p_Name)
{
    m_NameEdit->setText(p_Name);
}

QColor NamespaceConfiguration::getColor() const
{
    return QColor(m_ColorSelection->currentText());
}
void NamespaceConfiguration::setColor(const QString& p_Color)
{
    // It may be a color without name
    if( QColor(p_Color).isValid() && (-1 == m_ColorSelection->findText(p_Color)) )
    {
        m_ColorSelection->addItem(p_Color);
    }
    m_ColorSelection->setCurrentText(p_Color);
}

void NamespaceConfiguration::setFocusOnFirstZone()
{
    m_NameEdit->setFocus();
    m_NameEdit->selectAll();
}

void NamespaceConfiguration::enterPressed()
{
    this->OKPressed();
}
void NamespaceConfiguration::escapePressed()
{
    this->CancelPressed();
}

// Slots
void NamespaceConfiguration::OKPressed()
{
    I_Configurable* l_Listener = this->getListener();
    if( nullptr != l_Listener)
    {
        l_Listener->applyConfiguration();
    }
}
void NamespaceConfiguration::CancelPressed()
{
    I_Configurable* l_Listener = this->getListener();
    if( nullptr != l_Listener)
    {
        l_Listener->closeConfiguration();
    }
}
