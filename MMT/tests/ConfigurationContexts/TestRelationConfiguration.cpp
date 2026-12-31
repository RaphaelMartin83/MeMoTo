#include <TestRelationConfiguration.h>

#include <ConfigurationContexts/RelationConfiguration.h>

#include <tests/stubs/CommonGraphics/ConfigLineEditStub.h>
#include <tests/stubs/Engine/I_ConfigurationContentStub.h>
#include <tests/stubs/WidgetFinder.h>

QTEST_MAIN(TestRelationConfiguration)

void TestRelationConfiguration::fields()
{
    RelationConfiguration l_Config;
    l_Config.setText("uses");
    l_Config.setCardinalities("1", "0..*");
    QCOMPARE(l_Config.getText(), QString("uses"));
    QCOMPARE(l_Config.getFromCardinality(), QString("1"));
    QCOMPARE(l_Config.getToCardinality(), QString("0..*"));

    // Each value is next to the right label
    QCOMPARE(findNextToLabel<QLineEdit>(l_Config, "Text:")->text(), QString("uses"));
    QCOMPARE(findNextToLabel<QLineEdit>(l_Config, "Origin cardinality:")->text(), QString("1"));
    QCOMPARE(findNextToLabel<QLineEdit>(l_Config, "Destination cardinality:")->text(), QString("0..*"));
}

void TestRelationConfiguration::withoutText()
{
    RelationConfiguration l_Config(false);
    QCOMPARE(int(l_Config.findChildren<QLineEdit*>().count()), 2);
    l_Config.setText("uses");
    QCOMPARE(l_Config.getText(), QString());
}

void TestRelationConfiguration::tabOrder()
{
    // From top to bottom
    RelationConfiguration l_Config;
    QStringList l_Order;
    const QWidget* l_Widget = nextWithTab(&l_Config);
    for( int i_widget = 0; i_widget < 6; i_widget++ )
    {
        l_Order.append((l_Widget == l_Config.findChild<QCheckBox*>()) ? "Auto" :
                       (l_Widget == findNextToLabel<QLineEdit>(l_Config, "Text:")) ? "Text" :
                       (l_Widget == findNextToLabel<QLineEdit>(l_Config, "Origin cardinality:")) ? "From" :
                       (l_Widget == findNextToLabel<QLineEdit>(l_Config, "Destination cardinality:")) ? "To" :
                       (l_Widget == findButton(l_Config, "Cancel")) ? "Cancel" :
                       (l_Widget == findButton(l_Config, "OK")) ? "OK" : "?");
        l_Widget = nextWithTab(l_Widget);
    }
    QCOMPARE(l_Order, QStringList() << "Auto" << "Text" << "From" << "To" << "Cancel" << "OK");
}

void TestRelationConfiguration::okAndCancel()
{
    RelationConfiguration l_Config;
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

void TestRelationConfiguration::noListener()
{
    // The configured item may have been deleted meanwhile
    RelationConfiguration l_Config;
    I_ConfigurationContent_listener = nullptr;

    l_Config.OKPressed();
    l_Config.CancelPressed();
}
