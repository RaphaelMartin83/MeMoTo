#include <TestClassConfiguration.h>

#include <ConfigurationContexts/ClassConfiguration.h>

#include <tests/stubs/CommonGraphics/ConfigLineEditStub.h>
#include <tests/stubs/CommonGraphics/ConfigListStub.h>
#include <tests/stubs/Engine/I_ConfigurationContentStub.h>
#include <tests/stubs/WidgetFinder.h>

QTEST_MAIN(TestClassConfiguration)

void TestClassConfiguration::fields()
{
    ClassConfiguration l_Config;
    QCOMPARE(l_Config.getWidth(), 400U);

    l_Config.setName("MyClass");
    QCOMPARE(l_Config.getName(), QString("MyClass"));

    l_Config.setStereotype("<<interface>>");
    QCOMPARE(l_Config.getStereotype(), QString("<<interface>>"));
    QCOMPARE(findUnderLabel<QLineEdit>(l_Config, "Stereotype:")->text(), QString("<<interface>>"));

    l_Config.setColor("red");
    QCOMPARE(l_Config.getColor(), QColor(Qt::red));

    l_Config.setContentToHide(true);
    QVERIFY(l_Config.isContentToHide());
    l_Config.setContentToHide(false);
    QVERIFY(!l_Config.isContentToHide());
}

void TestClassConfiguration::lists()
{
    ClassConfiguration l_Config;
    QVERIFY(l_Config.getMethods().isEmpty());
    QVERIFY(l_Config.getAttributes().isEmpty());

    l_Config.setMethods(QList<QString>() << "start()" << "stop()");
    l_Config.setAttributes(QList<QString>() << "m_Count");
    QCOMPARE(l_Config.getMethods(), QList<QString>() << "start()" << "stop()");
    QCOMPARE(l_Config.getAttributes(), QList<QString>() << "m_Count");

    // Replaces, does not append
    l_Config.setMethods(QList<QString>());
    QVERIFY(l_Config.getMethods().isEmpty());
    QCOMPARE(l_Config.getAttributes(), QList<QString>() << "m_Count");
}

void TestClassConfiguration::emptyItemIsAlwaysAvailable_data()
{
    QTest::addColumn<QString>("label");
    QTest::newRow("methods") << "Methods:";
    QTest::newRow("attributes") << "Attributes:";
}
void TestClassConfiguration::emptyItemIsAlwaysAvailable()
{
    QFETCH(QString, label);

    ClassConfiguration l_Config;
    QListWidget* l_List = findUnderLabel<QListWidget>(l_Config, label);
    QCOMPARE(l_List->count(), 1);

    // Filling the empty item gives another one
    l_List->item(0)->setText("first");
    QCOMPARE(l_List->count(), 2);
    QCOMPARE(l_List->item(1)->text(), QString(""));
    QVERIFY(l_List->item(1)->flags() & Qt::ItemIsEditable);

    // Clearing an item removes it
    l_List->item(1)->setText("second");
    l_List->item(0)->setText("");
    QCOMPARE(l_List->item(0)->text(), QString("second"));
    QCOMPARE(l_List->item(l_List->count() - 1)->text(), QString(""));
}

void TestClassConfiguration::focus()
{
    ClassConfiguration l_Config;
    l_Config.setName("MyClass");
    l_Config.setFocusOnFirstZone();
    QCOMPARE(findUnderLabel<QLineEdit>(l_Config, "Name:")->selectedText(), QString("MyClass"));
}

void TestClassConfiguration::okAndCancel()
{
    ClassConfiguration l_Config;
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

void TestClassConfiguration::noListener()
{
    // The configured item may have been deleted meanwhile
    ClassConfiguration l_Config;
    I_ConfigurationContent_listener = nullptr;

    l_Config.OKPressed();
    l_Config.CancelPressed();
}

void TestClassConfiguration::colorWithoutName()
{
    ClassConfiguration l_Config;
    l_Config.setColor("#ff9966");
    QCOMPARE(l_Config.getColor(), QColor(255, 153, 102));
}
