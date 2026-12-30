#include <TestConfigWidget.h>

#include <CommonGraphics/ConfigWidget.h>

QTEST_MAIN(TestConfigWidget)


void TestConfigWidget::open()
{
    ConfigWidget::getInstance();

    m_isFocusOnFirstZoneCalled = false;
    ConfigWidget::open(this);

    QVERIFY(m_isFocusOnFirstZoneCalled);

    ConfigWidget::deleteInstance();
}

void TestConfigWidget::init()
{
    // deleteInstance leaves no stack behind it, see reuseAfterDelete
    if( nullptr == ConfigWidget::m_ContentsStack )
    {
        ConfigWidget::m_ContentsStack = new QList<I_ConfigurationContent*>();
    }
}

void TestConfigWidget::openStacksContents()
{
    FakeContent l_First;
    FakeContent l_Second;
    QWidget& l_Widget = ConfigWidget::getInstance();
    QVERIFY(!l_Widget.isVisible());

    ConfigWidget::open(&l_First);
    QVERIFY(l_Widget.isVisible());
    QVERIFY(l_First.isVisible());
    QCOMPARE(l_First.m_focusCount, 1U);

    // The last one opened hides the previous one
    ConfigWidget::open(&l_Second);
    QVERIFY(!l_First.isVisible());
    QVERIFY(l_Second.isVisible());

    // Which comes back on close
    ConfigWidget::close();
    QVERIFY(l_First.isVisible());
    QVERIFY(!l_Second.isVisible());
    QCOMPARE(l_First.m_focusCount, 2U);

    ConfigWidget::close();
    QVERIFY(!l_First.isVisible());
    QVERIFY(!l_Widget.isVisible());

    ConfigWidget::deleteInstance();
}

void TestConfigWidget::openResizesToContent()
{
    FakeContent l_Content;
    l_Content.setWidth(400U);

    ConfigWidget::getInstance();
    ConfigWidget::open(&l_Content);
    QCOMPARE(ConfigWidget::getInstance().width(), 400);

    ConfigWidget::close();
    ConfigWidget::deleteInstance();
}

void TestConfigWidget::openTwice()
{
    FakeContent l_Content;

    ConfigWidget::getInstance();
    ConfigWidget::open(&l_Content);
    ConfigWidget::open(&l_Content);

    QEXPECT_FAIL("", "Known issue: QLayout::widget() is always null, the content is stacked twice", Continue);
    QCOMPARE(ConfigWidget::m_ContentsStack->count(), 1);

    while( 0 != ConfigWidget::m_ContentsStack->count() )
    {
        ConfigWidget::close();
    }
    ConfigWidget::deleteInstance();
}

void TestConfigWidget::closeWithoutContent()
{
    // Without instance
    ConfigWidget::close();

    // Without content
    QWidget& l_Widget = ConfigWidget::getInstance();
    ConfigWidget::close();
    QVERIFY(!l_Widget.isVisible());

    ConfigWidget::deleteInstance();
    // Nothing left to delete
    ConfigWidget::deleteInstance();
}

void TestConfigWidget::reuseAfterDelete()
{
    ConfigWidget::getInstance();
    ConfigWidget::deleteInstance();
    ConfigWidget::getInstance();

    QEXPECT_FAIL("", "Known issue: getInstance does not create the stack again, next open would crash", Continue);
    QVERIFY(nullptr != ConfigWidget::m_ContentsStack);
}
