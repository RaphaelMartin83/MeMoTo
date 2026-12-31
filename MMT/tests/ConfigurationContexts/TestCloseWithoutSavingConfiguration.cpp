#include <TestCloseWithoutSavingConfiguration.h>

#include <ConfigurationContexts/CloseWithoutSavingConfiguration.h>

#include <tests/stubs/WidgetFinder.h>

QTEST_MAIN(TestCloseWithoutSavingConfiguration)

void TestCloseWithoutSavingConfiguration::save()
{
    CloseWithoutSavingConfiguration l_Config;
    l_Config.registerListener(this);
    m_saveCount = 0U;
    m_dropCount = 0U;

    l_Config.setFocusOnFirstZone();
    QCOMPARE(l_Config.focusWidget(), findButton(l_Config, "Save"));

    findButton(l_Config, "Save")->click();
    QCOMPARE(m_saveCount, 1U);

    // Enter shall be the safe choice
    l_Config.OKPressed();
    QCOMPARE(m_saveCount, 2U);
    QCOMPARE(m_dropCount, 0U);
}

void TestCloseWithoutSavingConfiguration::closeAnyway()
{
    CloseWithoutSavingConfiguration l_Config;
    l_Config.registerListener(this);
    m_saveCount = 0U;
    m_dropCount = 0U;

    findButton(l_Config, "Close anyway")->click();

    QCOMPARE(m_saveCount, 0U);
    QCOMPARE(m_dropCount, 1U);
}

void TestCloseWithoutSavingConfiguration::noListener()
{
    CloseWithoutSavingConfiguration l_Config;
    l_Config.registerListener(nullptr);

    l_Config.savePressed();
    l_Config.closeAnywayPressed();
}
