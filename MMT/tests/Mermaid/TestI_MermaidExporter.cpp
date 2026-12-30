#include <TestI_MermaidExporter.h>

#include <functional>

#include <Mermaid/I_MermaidExporter.h>
#include <Model/DiagramModel.h>

QTEST_APPLESS_MAIN(TestI_MermaidExporter)

class FakeExporter: public I_MermaidExporter
{
public:
    using I_MermaidExporter::addLine;
    using I_MermaidExporter::addStyle;
    using I_MermaidExporter::beginBlock;
    using I_MermaidExporter::createIdentifier;
    using I_MermaidExporter::endBlock;
    using I_MermaidExporter::escape;
    using I_MermaidExporter::getIdentifier;
    using I_MermaidExporter::quote;

    std::function<void()> m_Write = []() {};

protected:
    virtual QString getHeader() const { return "fake"; }
    virtual void write(const DiagramModel& p_Model) { m_Write(); }
};

void TestI_MermaidExporter::layout()
{
    FakeExporter l_Exporter;
    l_Exporter.m_Write = [&l_Exporter]()
    {
        l_Exporter.addStyle("A", "red");
        l_Exporter.beginBlock("block {");
        l_Exporter.addLine("inside");
        l_Exporter.endBlock();
        l_Exporter.addLine("after");
    };

    const QString l_Expected = "fake\n"
                               "    block {\n"
                               "        inside\n"
                               "    }\n"
                               "    after\n"
                               "    style A fill:red,color:black\n";
    QCOMPARE(l_Exporter.toMermaid(DiagramModel()), l_Expected);
    // Nothing remains from the previous export
    QCOMPARE(l_Exporter.toMermaid(DiagramModel()), l_Expected);
}

void TestI_MermaidExporter::identifiers_data()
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
void TestI_MermaidExporter::identifiers()
{
    QFETCH(QString, name);
    QFETCH(QString, identifier);
    FakeExporter l_Exporter;
    const QUuid l_ID = QUuid::createUuid();

    QCOMPARE(l_Exporter.getIdentifier(l_ID), QString());
    QCOMPARE(l_Exporter.createIdentifier(l_ID, name, "Item"), identifier);
    QCOMPARE(l_Exporter.getIdentifier(l_ID), identifier);
}

void TestI_MermaidExporter::identifiersAreUnique()
{
    FakeExporter l_Exporter;
    QCOMPARE(l_Exporter.createIdentifier(QUuid::createUuid(), "A b", "Item"), QString("A_b"));
    QCOMPARE(l_Exporter.createIdentifier(QUuid::createUuid(), "A_b_2", "Item"), QString("A_b_2"));
    QCOMPARE(l_Exporter.createIdentifier(QUuid::createUuid(), "A-b", "Item"), QString("A_b_3"));
}

void TestI_MermaidExporter::escape_data()
{
    QTest::addColumn<QString>("text");
    QTest::addColumn<QString>("escaped");
    // What is usual remains readable
    QTest::newRow("nothing") << "void start(const QString& p_Name, char* p_Host)" << "void start(const QString& p_Name, char* p_Host)";
    QTest::newRow("template") << "QList<Wheel*> m_Wheels" << "QList#60;Wheel*#62; m_Wheels";
    QTest::newRow("quotes") << "a \"b\"" << "a #34;b#34;";
    QTest::newRow("entity") << "#35;" << "#35;35#59;";
    QTest::newRow("html entity") << "&lt;" << "#38;lt#59;";
    QTest::newRow("comment") << "a %% b % c" << "a #37;#37; b % c";
    QTest::newRow("braces") << "operator{}" << "operator#123;#125;";
    QTest::newRow("bold") << "__init__" << "#95;#95;init#95;#95;";
    QTest::newRow("italic") << "_a_ *b*" << "#95;a_ #42;b#42;";
    QTest::newRow("pointer to pointer") << "char **argv" << "char #42;#42;argv";
    QTest::newRow("code") << "`a` \\n ~b~ $c$" << "#96;a#96; #92;n #126;b#126; #36;c#36;";
    QTest::newRow("list") << "- a - b" << "#45; a - b";
    QTest::newRow("numbered list") << "1. a 2. b" << "1#46; a 2. b";
    QTest::newRow("spaces") << "  a\n b\t" << "a b";
}
void TestI_MermaidExporter::escape()
{
    QFETCH(QString, text);
    QTEST(FakeExporter::escape(text), "escaped");
}

void TestI_MermaidExporter::quote()
{
    QCOMPARE(FakeExporter::quote(QStringList() << "" << "a\nb" << " " << "<c>"), QString("\"a<br/>b<br/>#60;c#62;\""));
}

void TestI_MermaidExporter::style()
{
    FakeExporter l_Exporter;
    l_Exporter.m_Write = [&l_Exporter]()
    {
        l_Exporter.addStyle("A", "#ff8800");
        l_Exporter.addStyle("B", "");
        l_Exporter.addStyle("C", "red,stroke:blue");
    };
    QCOMPARE(l_Exporter.toMermaid(DiagramModel()), QString("fake\n    style A fill:#ff8800,color:black\n"));
}
