#include <TestI_Configurable.h>

QTEST_MAIN(TestI_Configurable)


void TestI_Configurable::destructor()
{
    QVERIFY(false == ConfigWidget_isCloseCalled);

    FakeConfigurable* fakeConfigurable = new FakeConfigurable();
    delete fakeConfigurable;

    QVERIFY(true == ConfigWidget_isCloseCalled);
}

void TestI_Configurable::configIsCreatedOnce()
{
    FakeConfigurable l_First;
    FakeConfigurable l_Second;

    FakeConfigurationContent& l_Content = l_First.getConfig<FakeConfigurationContent>();
    QCOMPARE(&l_First.getConfig<FakeConfigurationContent>(), &l_Content);
    QVERIFY(&l_Second.getConfig<FakeConfigurationContent>() != &l_Content);
}

void TestI_Configurable::closeConfiguration()
{
    FakeConfigurable l_Configurable;

    // Nothing to close as long as nothing has been configured
    ConfigWidget_isCloseCalled = false;
    l_Configurable.closeConfiguration();
    QVERIFY(false == ConfigWidget_isCloseCalled);

    l_Configurable.getConfig<FakeConfigurationContent>().setVisible(true);
    l_Configurable.closeConfiguration();
    QVERIFY(true == ConfigWidget_isCloseCalled);
    QVERIFY(!l_Configurable.getConfig<FakeConfigurationContent>().isVisible());
}
