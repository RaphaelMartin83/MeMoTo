#include "OwnershipConfiguration.h"

OwnershipConfiguration::OwnershipConfiguration():
    RouteConfiguration(false)
{
    QLabel* l_AttributesLabel = new QLabel("Attributes:");
    l_AttributesLabel->setFixedHeight(30);
    m_AttributesList = new ConfigList(this);
    m_AttributesList->setMinimumHeight(200);
    this->attributesChanged();

    this->addAboveRoute(l_AttributesLabel, m_AttributesList);

    connect(m_AttributesList, &QListWidget::itemChanged, this,
            &OwnershipConfiguration::attributesChanged);
}

QList<QString> OwnershipConfiguration::getAttributes() const
{
    QList<QString> l_Attributes;

    for( unsigned short i_methods = 0U; i_methods < m_AttributesList->count(); i_methods++ )
    {
        if( "" != m_AttributesList->item(i_methods)->text() )
        {
            l_Attributes.append(m_AttributesList->item(i_methods)->text());
        }
    }

    return l_Attributes;
}

void OwnershipConfiguration::setAttributes(const QList<QString>& p_Attributes)
{
    m_AttributesList->clear();

    QListWidgetItem* l_item;
    for( unsigned short i_methods = 0U; i_methods < p_Attributes.count(); i_methods++ )
    {
        l_item = new QListWidgetItem(p_Attributes[i_methods]);
        l_item->setFlags(l_item->flags() | Qt::ItemIsEditable);
        m_AttributesList->addItem(l_item);
    }
    l_item = new QListWidgetItem("");
    l_item->setFlags(l_item->flags() | Qt::ItemIsEditable);
    m_AttributesList->addItem(l_item);
}

// I_ConfigurationContent
void OwnershipConfiguration::setFocusOnFirstZone()
{
    m_AttributesList->setFocus();
}

// I_ConfigLineEditListener
void OwnershipConfiguration::enterPressed()
{
    this->OKPressed();
}
void OwnershipConfiguration::escapePressed()
{
    this->CancelPressed();
}

// Slots
void OwnershipConfiguration::attributesChanged()
{
    // Check if an item has to be removed
    for( unsigned short i_items=0U; i_items<m_AttributesList->count(); )
    {
        if( m_AttributesList->item(i_items)->text() == "" )
        {
            delete m_AttributesList->item(i_items);
        }
        else
        {
            i_items++;
        }
    }

    // If needed, add an empty item in the end
    if( (0 == m_AttributesList->count()) ||
            ("" != m_AttributesList->item(m_AttributesList->count() - 1)->text()) )
    {
        // AttributesList will handle the memory
        QListWidgetItem* l_item = new QListWidgetItem(QString(""));
        l_item->setFlags(l_item->flags() | Qt::ItemIsEditable);
        m_AttributesList->addItem(l_item);
    }
}
