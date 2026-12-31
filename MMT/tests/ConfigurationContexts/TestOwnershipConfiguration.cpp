#include <TestOwnershipConfiguration.h>

#include <ConfigurationContexts/OwnershipConfiguration.h>

#include <tests/stubs/CommonGraphics/ConfigLineEditStub.h>
#include <tests/stubs/CommonGraphics/ConfigListStub.h>
#include <tests/stubs/Engine/I_ConfigurationContentStub.h>
#include <tests/stubs/WidgetFinder.h>

QTEST_MAIN(TestOwnershipConfiguration)

void TestOwnershipConfiguration::autoRoute()
{
    OwnershipConfiguration l_Config;
    l_Config.setAutoRoute(true);
    QVERIFY(l_Config.getAutoRoute());
    l_Config.setAutoRoute(false);
    QVERIFY(!l_Config.getAutoRoute());
}

void TestOwnershipConfiguration::attributes()
{
    OwnershipConfiguration l_Config;
    QVERIFY(l_Config.getAttributes().isEmpty());

    l_Config.setAttributes(QList<QString>() << "m_First" << "m_Second");
    QCOMPARE(l_Config.getAttributes(), QList<QString>() << "m_First" << "m_Second");

    // Replaces, does not append
    l_Config.setAttributes(QList<QString>() << "m_Third");
    QCOMPARE(l_Config.getAttributes(), QList<QString>() << "m_Third");
}

void TestOwnershipConfiguration::emptyItemIsAlwaysAvailable()
{
    OwnershipConfiguration l_Config;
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

void TestOwnershipConfiguration::focus()
{
    OwnershipConfiguration l_Config;
    l_Config.setFocusOnFirstZone();
    QCOMPARE(l_Config.focusWidget(), l_Config.findChild<QListWidget*>());
}

void TestOwnershipConfiguration::tabOrder()
{
    OwnershipConfiguration l_Config;

    // The attributes are displayed above the auto route
    QCheckBox* l_AutoRoute = l_Config.findChild<QCheckBox*>();
    QCOMPARE(nextWithTab(&l_Config), l_Config.findChild<QListWidget*>());
    QCOMPARE(nextWithTab(l_Config.findChild<QListWidget*>()), l_AutoRoute);
    const QList<QLineEdit*> l_Cardinalities = l_Config.findChildren<QLineEdit*>();
    QCOMPARE(int(l_Cardinalities.count()), 2);
    QCOMPARE(nextWithTab(l_AutoRoute), l_Cardinalities[0]);
    QCOMPARE(nextWithTab(l_Cardinalities[0]), l_Cardinalities[1]);
    QCOMPARE(nextWithTab(l_Cardinalities[1]), findButton(l_Config, "Cancel"));
    QCOMPARE(nextWithTab(findButton(l_Config, "Cancel")), findButton(l_Config, "OK"));
}

void TestOwnershipConfiguration::okAndCancel()
{
    OwnershipConfiguration l_Config;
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

void TestOwnershipConfiguration::noListener()
{
    // The configured item may have been deleted meanwhile
    OwnershipConfiguration l_Config;
    I_ConfigurationContent_listener = nullptr;

    l_Config.OKPressed();
    l_Config.CancelPressed();
}
