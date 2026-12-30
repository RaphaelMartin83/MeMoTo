#include <QGridLayout>
#include <QWidget>

#include <Engine/I_ConfigurationContent.h>
#include <Engine/I_ConfigurationDisplayer.h>

#include "ConfigWidget.h"

QWidget* ConfigWidget::m_Me = nullptr;
QGridLayout* ConfigWidget::m_Layout = nullptr;
QList<I_ConfigurationContent*>* ConfigWidget::m_ContentsStack = new QList<I_ConfigurationContent*>();
bool ConfigWidget::m_isInit = false;

// What Engine sees of this widget
class ConfigWidgetDisplayer: public I_ConfigurationDisplayer
{
public:
    virtual void openContent(I_ConfigurationContent* p_Content) { ConfigWidget::open(p_Content); }
    virtual void closeContent() { ConfigWidget::close(); }
};
static ConfigWidgetDisplayer s_Displayer;

ConfigWidget::ConfigWidget()
{
}

ConfigWidget::~ConfigWidget()
{
}

QWidget& ConfigWidget::getInstance()
{
    if(false == m_isInit)
    {
        m_Layout = new QGridLayout();
        Q_ASSERT(nullptr != m_Layout);
        m_Me = new QWidget();
        Q_ASSERT(nullptr != m_Me);
        m_Me->setLayout(m_Layout);
        m_Me->setVisible(false);

        if( nullptr == m_ContentsStack )
        {
            // Has been removed by deleteInstance
            m_ContentsStack = new QList<I_ConfigurationContent*>();
        }

        m_isInit = true;

        I_ConfigurationDisplayer::registerDisplayer(&s_Displayer);
    }
    return *m_Me;
}
void ConfigWidget::deleteInstance()
{
    if( m_isInit )
    {
        I_ConfigurationDisplayer::registerDisplayer(nullptr);

        Q_ASSERT(nullptr != m_ContentsStack);
        delete m_ContentsStack;
        m_ContentsStack = nullptr;

        Q_ASSERT(nullptr != m_Layout);
        delete m_Layout;
        m_Layout = nullptr;

        // Belongs to the window which displays it
        m_Me = nullptr;

        m_isInit = false;
    }
}

void ConfigWidget::open(I_ConfigurationContent* p_Widget)
{
    // Errors can be displayed before the window is created
    ConfigWidget::getInstance();

    Q_ASSERT(nullptr != m_Layout);
    Q_ASSERT(nullptr != p_Widget);
    Q_ASSERT(nullptr != m_ContentsStack);

    if( m_ContentsStack->isEmpty() || (m_ContentsStack->last() != p_Widget) )
    {
        if( 0 != m_ContentsStack->count() )
        {
            ConfigWidget::hideTopWidget();
        }

        ConfigWidget::getInstance().resize(p_Widget->getWidth(),
                                           ConfigWidget::getInstance().height());
        Q_ASSERT(nullptr != m_ContentsStack);
        m_ContentsStack->append(p_Widget);

        ConfigWidget::displayTopWidget();
    }
}

void ConfigWidget::displayTopWidget()
{
    Q_ASSERT(nullptr != m_Layout);
    Q_ASSERT(0 == m_Layout->count());
    Q_ASSERT(nullptr != m_ContentsStack);
    Q_ASSERT(nullptr != m_ContentsStack->last());
    Q_ASSERT(0 < m_ContentsStack->count());

    m_Layout->addWidget(m_ContentsStack->last());

    m_ContentsStack->last()->setVisible(true);
    m_ContentsStack->last()->setFocusOnFirstZone();

    Q_ASSERT(nullptr != m_Me);
    m_Me->setVisible(true);
}

void ConfigWidget::hideTopWidget()
{
    Q_ASSERT(nullptr != m_ContentsStack->last());
    Q_ASSERT(nullptr != m_Layout);
    Q_ASSERT(0 != m_Layout->count());
    Q_ASSERT(0 < m_ContentsStack->count());

	m_ContentsStack->last()->setVisible(false);
	m_Layout->removeWidget(m_ContentsStack->last());
}

void ConfigWidget::close()
{
    if( nullptr == m_ContentsStack )
    {
        // Instance has been deleted, nothing can be opened
        return;
    }

    if( 0 != m_ContentsStack->count() )
    {
        ConfigWidget::hideTopWidget();

        Q_ASSERT(nullptr != m_ContentsStack->last());
        m_ContentsStack->pop_back();
    }

    if( 0 != m_ContentsStack->count() )
    {
        ConfigWidget::displayTopWidget();
    }
    else
    {
        if( nullptr != m_Me )
        {
            m_Me->setVisible(false);
        }
    }
}
