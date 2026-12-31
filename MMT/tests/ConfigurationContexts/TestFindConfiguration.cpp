#include <TestFindConfiguration.h>

#include <ConfigurationContexts/FindConfiguration.h>

#include <tests/stubs/CommonGraphics/ConfigLineEditStub.h>
#include <tests/stubs/CommonGraphics/ConfigListStub.h>
#include <tests/stubs/WidgetFinder.h>

QTEST_MAIN(TestFindConfiguration)

static QStringList occurences(const FindConfiguration& p_Config)
{
    QStringList l_Ret;
    QListWidget* l_List = p_Config.findChild<QListWidget*>();
    for( int i_items = 0; i_items < l_List->count(); i_items++ )
    {
        l_Ret.append(l_List->item(i_items)->text());
    }
    return l_Ret;
}

void TestFindConfiguration::init()
{
    m_Calls.clear();
}

void TestFindConfiguration::typesFillFieldsAndOccurences()
{
    FindConfiguration l_Config;
    l_Config.registerConfigListener(this);
    l_Config.setSelectableTypes(QStringList() << "Classes" << "Generalizations");

    QCOMPARE(l_Config.getCurentType(), QString("Classes"));
    QCOMPARE(l_Config.getCurrentField(), QString("Name"));
    QCOMPARE(occurences(l_Config), QStringList() << "Client" << "Client" << "Observer" << "Server");

    findUnderLabel<QComboBox>(l_Config, "Item type:")->setCurrentText("Generalizations");
    QCOMPARE(l_Config.getCurrentField(), QString("ID"));
    QVERIFY(occurences(l_Config).isEmpty());
}

void TestFindConfiguration::fieldFiltersOccurences()
{
    FindConfiguration l_Config;
    l_Config.registerConfigListener(this);
    l_Config.setSelectableTypes(QStringList("Classes"));

    findUnderLabel<QComboBox>(l_Config, "Item attribute:")->setCurrentText("Methods");

    QCOMPARE(l_Config.getCurrentField(), QString("Methods"));
    QCOMPARE(occurences(l_Config), QStringList("start()"));
}

void TestFindConfiguration::searchIsCaseInsensitive()
{
    FindConfiguration l_Config;
    l_Config.registerConfigListener(this);
    l_Config.setSelectableTypes(QStringList("Classes"));

    QTest::keyClicks(findUnderLabel<QLineEdit>(l_Config, "Find in diagram:"), "SERVE");

    QCOMPARE(occurences(l_Config), QStringList() << "Observer" << "Server");
}

void TestFindConfiguration::selectionOffset()
{
    FindConfiguration l_Config;
    l_Config.registerConfigListener(this);
    l_Config.setSelectableTypes(QStringList("Classes"));
    QListWidget* l_List = l_Config.findChild<QListWidget*>();

    // Items sharing the same text are distinguished by their offset
    for( int i_row = 0; i_row < l_List->count(); i_row++ )
    {
        l_List->setCurrentRow(i_row);
        emit l_List->clicked(l_List->currentIndex());
    }

    QCOMPARE(m_Calls, QStringList() << "focus Classes Name Client 0" << "focus Classes Name Client 1"
             << "focus Classes Name Observer 0" << "focus Classes Name Server 0");
}

void TestFindConfiguration::ok()
{
    FindConfiguration l_Config;
    l_Config.registerConfigListener(this);
    l_Config.setSelectableTypes(QStringList("Classes"));
    l_Config.findChild<QListWidget*>()->setCurrentRow(1);
    QCOMPARE(l_Config.getCurrentData(), QString("Client"));

    findButton(l_Config, "OK")->click();
    l_Config.enterPressed();

    QCOMPARE(m_Calls, QStringList() << "validated Classes Name Client 1" << "validated Classes Name Client 1");
}

void TestFindConfiguration::okWithoutSelection()
{
    FindConfiguration l_Config;
    l_Config.registerConfigListener(this);
    l_Config.setSelectableTypes(QStringList("Classes"));

    l_Config.OKPressed();
    l_Config.selectedItemChanged();

    QVERIFY(m_Calls.isEmpty());
}

void TestFindConfiguration::cancel()
{
    FindConfiguration l_Config;
    l_Config.registerConfigListener(this);

    findButton(l_Config, "Cancel")->click();
    l_Config.escapePressed();

    QCOMPARE(m_Calls, QStringList() << "canceled" << "canceled");
}

void TestFindConfiguration::focus()
{
    FindConfiguration l_Config;
    l_Config.registerConfigListener(this);
    QTest::keyClicks(findUnderLabel<QLineEdit>(l_Config, "Find in diagram:"), "text");

    l_Config.setFocusOnFirstZone();

    QCOMPARE(findUnderLabel<QLineEdit>(l_Config, "Find in diagram:")->selectedText(), QString("text"));
}
