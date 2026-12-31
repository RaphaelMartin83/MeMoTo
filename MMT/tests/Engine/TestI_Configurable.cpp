#include <TestI_Configurable.h>

#include <tests/stubs/Engine/ConfigurationDisplayerStub.h>

QTEST_MAIN(TestI_Configurable)


void TestI_Configurable::destructor()
{
    ConfigurationDisplayerStub l_Displayer;

    FakeConfigurable* fakeConfigurable = new FakeConfigurable();
    QCOMPARE(l_Displayer.m_closeCount, 0U);
    delete fakeConfigurable;

    QCOMPARE(l_Displayer.m_closeCount, 1U);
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
    ConfigurationDisplayerStub l_Displayer;
    FakeConfigurable l_Configurable;

    // Nothing to close as long as nothing has been configured
    l_Configurable.closeConfiguration();
    QCOMPARE(l_Displayer.m_closeCount, 0U);

    l_Configurable.getConfig<FakeConfigurationContent>().setVisible(true);
    l_Configurable.closeConfiguration();
    QCOMPARE(l_Displayer.m_closeCount, 1U);
    QVERIFY(!l_Configurable.getConfig<FakeConfigurationContent>().isVisible());
}

void TestI_Configurable::withoutDisplayer()
{
    // As when running without a window
    FakeConfigurable l_Configurable;
    I_ConfigurationDisplayer::open(&l_Configurable.getConfig<FakeConfigurationContent>());
    QVERIFY(!l_Configurable.getConfig<FakeConfigurationContent>().isVisible());
    l_Configurable.closeConfiguration();
}
