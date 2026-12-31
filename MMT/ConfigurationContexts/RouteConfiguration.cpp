#include "RouteConfiguration.h"

// Rows of the layout. Those which stay empty do not take any place.
enum eRouteConfigurationRow
{
    eRouteConfigurationRow_AboveLabel = 0,
    eRouteConfigurationRow_AboveField,
    eRouteConfigurationRow_AutoRoute,
    eRouteConfigurationRow_Under,
    // Several fields can be under the auto route
    eRouteConfigurationRow_Buttons = eRouteConfigurationRow_Under + 20,
    eRouteConfigurationRow_EmptySpace
};

RouteConfiguration::RouteConfiguration(bool p_isBottomFilled):
    m_underCount(0)
{
    // Init widgets
    m_AutoRouteLabel = new QLabel("Auto route:");
    m_AutoRouteCheckBox = new QCheckBox();
    m_OKButton = new QPushButton("OK");
    m_CancelButton = new QPushButton("Cancel");
    m_LastField = m_AutoRouteCheckBox;

    m_Layout = new QGridLayout();

    // Setup layout
    m_Layout->addWidget(m_AutoRouteLabel, eRouteConfigurationRow_AutoRoute, 0, 1, 1, Qt::Alignment());
    m_Layout->addWidget(m_AutoRouteCheckBox, eRouteConfigurationRow_AutoRoute, 1, 1, 1, Qt::Alignment());

    m_Layout->addWidget(m_CancelButton, eRouteConfigurationRow_Buttons, 0, 1, 1, Qt::Alignment());
    m_Layout->addWidget(m_OKButton, eRouteConfigurationRow_Buttons, 1, 1, 1, Qt::Alignment());

    if( true == p_isBottomFilled )
    {
        m_Layout->addWidget(new QWidget(), eRouteConfigurationRow_EmptySpace, 1, 1, 1, Qt::Alignment());
    }

    this->setVisible(false);

    this->setLayout(m_Layout);

    // Setup events
    connect(m_OKButton, &QPushButton::clicked, this,
            &RouteConfiguration::OKPressed);
    connect(m_CancelButton, &QPushButton::clicked, this,
            &RouteConfiguration::CancelPressed);
}

void RouteConfiguration::addAboveRoute(QLabel* p_Label, QWidget* p_Field)
{
    m_Layout->addWidget(p_Label, eRouteConfigurationRow_AboveLabel, 0, 1, -1, Qt::Alignment());
    m_Layout->addWidget(p_Field, eRouteConfigurationRow_AboveField, 0, 1, -1, Qt::Alignment());

    // The tab key follows the display, not the order of creation.
    // Created last, the field is already before the auto route for Qt, as the order is a loop:
    // it has to be moved after it first, to really become the first one of the form.
    QWidget::setTabOrder(m_AutoRouteCheckBox, p_Field);
    QWidget::setTabOrder(p_Field, m_AutoRouteCheckBox);
}

void RouteConfiguration::addUnderRoute(QLabel* p_Label, QWidget* p_Field)
{
    const int l_row = eRouteConfigurationRow_Under + m_underCount;
    Q_ASSERT(l_row < eRouteConfigurationRow_Buttons);
    m_underCount++;

    m_Layout->addWidget(p_Label, l_row, 0, 1, 1, Qt::Alignment());
    m_Layout->addWidget(p_Field, l_row, 1, 1, 1, Qt::Alignment());

    // The tab key follows the display, not the order of creation
    QWidget::setTabOrder(m_LastField, p_Field);
    m_LastField = p_Field;
}

bool RouteConfiguration::getAutoRoute() const
{
    return m_AutoRouteCheckBox->isChecked();
}
void RouteConfiguration::setAutoRoute(bool p_isAutoRoute)
{
    m_AutoRouteCheckBox->setChecked(p_isAutoRoute);
}

// I_ConfigurationContent
void RouteConfiguration::setFocusOnFirstZone()
{
    m_AutoRouteCheckBox->setFocus();
}

// Slots
void RouteConfiguration::OKPressed()
{
    I_Configurable* l_Listener = this->getListener();
    if( nullptr != l_Listener)
    {
        l_Listener->applyConfiguration();
    }
}
void RouteConfiguration::CancelPressed()
{
    I_Configurable* l_Listener = this->getListener();
    if( nullptr != l_Listener)
    {
        l_Listener->closeConfiguration();
    }
}
