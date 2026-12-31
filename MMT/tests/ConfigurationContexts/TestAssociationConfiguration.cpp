#include <TestAssociationConfiguration.h>

#include <ConfigurationContexts/AssociationConfiguration.h>

#include <tests/stubs/CommonGraphics/ConfigLineEditStub.h>
#include <tests/stubs/Engine/I_ConfigurationContentStub.h>
#include <tests/stubs/WidgetFinder.h>

QTEST_MAIN(TestAssociationConfiguration)

void TestAssociationConfiguration::style()
{
    AssociationConfiguration l_Config;
    for( int i_tip = 0; i_tip < eRelationTip_Max; i_tip++ )
    {
        const eRelationTip l_Tip = static_cast<eRelationTip>(i_tip);
        for( const RelationStyle& i_style: {RelationStyle{l_Tip, eRelationTip_None, false}, RelationStyle{eRelationTip_Arrow, l_Tip, true}} )
        {
            l_Config.setStyle(i_style);
            QVERIFY(l_Config.getStyle() == i_style);
        }
    }

    // Each value is next to the right label
    l_Config.setStyle(RelationStyle{eRelationTip_Circle, eRelationTip_Triangle, true});
    QCOMPARE(findNextToLabel<QComboBox>(l_Config, "Origin tip:")->currentText(), QString("Circle"));
    QCOMPARE(findNextToLabel<QComboBox>(l_Config, "Destination tip:")->currentText(), QString("Triangle"));
    QVERIFY(findNextToLabel<QCheckBox>(l_Config, "Dashed:")->isChecked());
    // Not mixed up with the other check box
    QVERIFY(!l_Config.getAutoRoute());
}

void TestAssociationConfiguration::text()
{
    AssociationConfiguration l_Config;
    l_Config.setText("uses");
    QCOMPARE(l_Config.getText(), QString("uses"));
}

void TestAssociationConfiguration::okAndCancel()
{
    AssociationConfiguration l_Config;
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

void TestAssociationConfiguration::noListener()
{
    // The configured item may have been deleted meanwhile
    AssociationConfiguration l_Config;
    I_ConfigurationContent_listener = nullptr;

    l_Config.OKPressed();
    l_Config.CancelPressed();
}
