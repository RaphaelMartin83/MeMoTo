#include "NoteConfiguration.h"

NoteConfiguration::NoteConfiguration()
{
    // Init widgets
    QLabel* l_TextLabel = new QLabel("Text:");
    l_TextLabel->setFixedHeight(30);
    m_TextEdit = new QPlainTextEdit();
    // The enter key adds a line, so only the tab key can leave the text
    m_TextEdit->setTabChangesFocus(true);

    QPushButton* l_CancelButton = new QPushButton("Cancel");
    QPushButton* l_OKButton = new QPushButton("OK");

    // Setup layout
    QGridLayout* l_Layout = new QGridLayout();
    l_Layout->addWidget(l_TextLabel, 0, 0, 1, -1, Qt::Alignment());
    l_Layout->addWidget(m_TextEdit, 1, 0, 1, -1, Qt::Alignment());
    l_Layout->addWidget(l_CancelButton, 2, 0, 1, 1, Qt::Alignment());
    l_Layout->addWidget(l_OKButton, 2, 1, 1, 1, Qt::Alignment());

    this->setVisible(false);

    this->setLayout(l_Layout);

    // Setup events
    connect(l_OKButton, &QPushButton::clicked, this, &NoteConfiguration::OKPressed);
    connect(l_CancelButton, &QPushButton::clicked, this, &NoteConfiguration::CancelPressed);
}

QString NoteConfiguration::getText() const
{
    return m_TextEdit->toPlainText();
}
void NoteConfiguration::setText(const QString& p_Text)
{
    m_TextEdit->setPlainText(p_Text);
}

void NoteConfiguration::setFocusOnFirstZone()
{
    m_TextEdit->setFocus();
    m_TextEdit->selectAll();
}

// Slots
void NoteConfiguration::OKPressed()
{
    I_Configurable* l_Listener = this->getListener();
    if( nullptr != l_Listener)
    {
        l_Listener->applyConfiguration();
    }
}
void NoteConfiguration::CancelPressed()
{
    I_Configurable* l_Listener = this->getListener();
    if( nullptr != l_Listener)
    {
        l_Listener->closeConfiguration();
    }
}
