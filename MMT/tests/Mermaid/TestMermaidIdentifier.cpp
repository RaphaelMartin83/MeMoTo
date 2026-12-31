#include <TestMermaidIdentifier.h>

#include <Mermaid/MermaidIdentifier.h>

QTEST_APPLESS_MAIN(TestMermaidIdentifier)

void TestMermaidIdentifier::fromName_data()
{
    QTest::addColumn<QString>("name");
    QTest::addColumn<QString>("identifier");
    QTest::newRow("simple") << "Idle" << "Idle";
    QTest::newRow("underscore") << "m_Idle2" << "m_Idle2";
    QTest::newRow("spaces") << "Slow mode" << "Slow_mode";
    QTest::newRow("template") << "List<int>" << "List_int_";
    QTest::newRow("empty") << "" << "Item_1";
    QTest::newRow("only symbols") << "?!" << "Item_1";
    QTest::newRow("not latin") << QString::fromUtf8("\xC3\xA9") << "Item_1";
    QTest::newRow("number") << "3D" << "Item_3D";
    QTest::newRow("keyword") << "end" << "Item_end_";
    QTest::newRow("begins with a keyword") << "Notebook" << "Item_Notebook";
    QTest::newRow("short keyword") << "o" << "Item_o";
    QTest::newRow("begins with a short keyword") << "ok" << "ok";
    QTest::newRow("reserved") << "Engine_start" << "Engine_start_";
}
void TestMermaidIdentifier::fromName()
{
    QFETCH(QString, name);
    const QString l_Identifier = MermaidIdentifier::fromName(name, "Item");
    QTEST(l_Identifier, "identifier");
    QVERIFY(MermaidIdentifier::isValid(l_Identifier));
}

void TestMermaidIdentifier::isValid_data()
{
    QTest::addColumn<QString>("identifier");
    QTest::addColumn<bool>("isValid");
    QTest::newRow("simple") << "Idle_1" << true;
    QTest::newRow("empty") << "" << false;
    QTest::newRow("space") << "a b" << false;
    QTest::newRow("line break") << "a\nb" << false;
    QTest::newRow("quote") << "a\"" << false;
    QTest::newRow("dash") << "a-b" << false;
    QTest::newRow("dot") << "a.b" << false;
    QTest::newRow("arrow") << "a-->b" << false;
}
void TestMermaidIdentifier::isValid()
{
    QFETCH(QString, identifier);
    QTEST(MermaidIdentifier::isValid(identifier), "isValid");
}
