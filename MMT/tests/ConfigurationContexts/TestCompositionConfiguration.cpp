#include <TestCompositionConfiguration.h>

#include <ConfigurationContexts/CompositionConfiguration.h>

#include <tests/stubs/CommonGraphics/ConfigListStub.h>
#include <tests/stubs/Engine/I_ConfigurationContentStub.h>
#include <tests/stubs/WidgetFinder.h>

QTEST_MAIN(TestCompositionConfiguration)

void TestCompositionConfiguration::autoRoute()
{
    CompositionConfiguration l_Config;
    l_Config.setAutoRoute(true);
    QVERIFY(l_Config.getAutoRoute());
    l_Config.setAutoRoute(false);
    QVERIFY(!l_Config.getAutoRoute());
}

void TestCompositionConfiguration::attributes()
{
    CompositionConfiguration l_Config;
    QVERIFY(l_Config.getAttributes().isEmpty());

    l_Config.setAttributes(QList<QString>() << "m_First" << "m_Second");
    QCOMPARE(l_Config.getAttributes(), QList<QString>() << "m_First" << "m_Second");

    // Replaces, does not append
    l_Config.setAttributes(QList<QString>() << "m_Third");
    QCOMPARE(l_Config.getAttributes(), QList<QString>() << "m_Third");
}

void TestCompositionConfiguration::emptyItemIsAlwaysAvailable()
{
    CompositionConfiguration l_Config;
    QListWidget* l_List = l_Config.findChild<QListWidget*>();
    QCOMPARE(l_List->count(), 1);

    // Filling the empty item gives another one
    l_List->item(0)->setText("m_First");
    QCOMPARE(l_List->count(), 2);
    QCOMPARE(l_List->item(1)->text(), QString(""));
    QVERIFY(l_List->item(1)->flags() & Qt::ItemIsEditable);

    // Clearing an item removes it
    l_Config.setAttributes(QList<QString>() << "m_First" << "m_Second");
    l_List->item(0)->setText("");
    QCOMPARE(l_List->item(0)->text(), QString("m_Second"));
    QCOMPARE(l_Config.getAttributes(), QList<QString>() << "m_Second");
    QCOMPARE(l_List->item(l_List->count() - 1)->text(), QString(""));
}

void TestCompositionConfiguration::focus()
{
    CompositionConfiguration l_Config;
    l_Config.setFocusOnFirstZone();
    QCOMPARE(l_Config.focusWidget(), l_Config.findChild<QListWidget*>());
}

void TestCompositionConfiguration::okAndCancel()
{
    CompositionConfiguration l_Config;
    ConfigurableSpy l_Spy;
    I_ConfigurationContent_listener = &l_Spy;

    findButton(l_Config, "OK")->click();
    QCOMPARE(l_Spy.m_applyCount, 1U);
    QCOMPARE(l_Spy.m_closeCount, 0U);

    findButton(l_Config, "Cancel")->click();
    QCOMPARE(l_Spy.m_applyCount, 1U);
    QCOMPARE(l_Spy.m_closeCount, 1U);

    // Same thing with the keyboard
    l_Config.enterPressed();
    QCOMPARE(l_Spy.m_applyCount, 2U);
    l_Config.escapePressed();
    QCOMPARE(l_Spy.m_closeCount, 2U);

    I_ConfigurationContent_listener = nullptr;
}

void TestCompositionConfiguration::noListener()
{
    // The configured item may have been deleted meanwhile
    CompositionConfiguration l_Config;
    I_ConfigurationContent_listener = nullptr;

    l_Config.OKPressed();
    l_Config.CancelPressed();
}
