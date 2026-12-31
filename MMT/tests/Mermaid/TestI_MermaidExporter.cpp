#include <TestI_MermaidExporter.h>

#include <QJsonArray>

#include <functional>

#include <Mermaid/I_MermaidExporter.h>
#include <Mermaid/MermaidData.h>
#include <Model/BoxModel.h>
#include <Model/ConnectorModel.h>
#include <Model/DiagramModel.h>
#include <Model/ItemTypes.h>
#include <Model/NoteModel.h>

QTEST_APPLESS_MAIN(TestI_MermaidExporter)

class FakeExporter: public I_MermaidExporter
{
public:
    using I_MermaidExporter::addComments;
    using I_MermaidExporter::addDirection;
    using I_MermaidExporter::addLine;
    using I_MermaidExporter::addStyle;
    using I_MermaidExporter::beginBlock;
    using I_MermaidExporter::createIdentifier;
    using I_MermaidExporter::endBlock;
    using I_MermaidExporter::escape;
    using I_MermaidExporter::getIdentifier;
    using I_MermaidExporter::getNoteTargets;
    using I_MermaidExporter::hasNote;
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
        l_Exporter.addStyle("A", ItemModel(), "red");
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
        l_Exporter.addStyle("A", ItemModel(), "#ff8800");
        l_Exporter.addStyle("B", ItemModel(), "");
        l_Exporter.addStyle("C", ItemModel(), "red,stroke:blue");
    };
    QCOMPARE(l_Exporter.toMermaid(DiagramModel()), QString("fake\n    style A fill:#ff8800,color:black\n"));
}

void TestI_MermaidExporter::keptStyle_data()
{
    QTest::addColumn<QJsonObject>("kept");
    QTest::addColumn<QString>("color");
    QTest::addColumn<QString>("style");
    const QJsonObject l_Style{{MermaidItemData::STYLE, "stroke:blue"}};
    const QJsonObject l_Fill{{MermaidItemData::STYLE, ""}, {MermaidItemData::FILL, "rgb(1,2,3)"}};
    const QJsonObject l_Class{{MermaidItemData::CSS_CLASSES, QJsonArray{"mine"}}};
    QTest::newRow("style only") << l_Style << "" << "    style A stroke:blue\n";
    QTest::newRow("style and color") << l_Style << "red" << "    style A fill:red,stroke:blue\n";
    QTest::newRow("color unknown by MeMoTo") << l_Fill << "" << "    style A fill:rgb(1,2,3)\n";
    QTest::newRow("other color chosen since") << l_Fill << "red" << "    style A fill:red\n";
    QTest::newRow("color of the class") << l_Class << "pink" << "";
    QTest::newRow("other color than the class") << l_Class << "red" << "    style A fill:red,color:black\n";
}
void TestI_MermaidExporter::keptStyle()
{
    QFETCH(QJsonObject, kept);
    QFETCH(QString, color);
    QFETCH(QString, style);
    ItemModel l_Item;
    l_Item.m_Mermaid = kept;
    DiagramModel l_Model;
    l_Model.m_Mermaid.insert(MermaidDiagramData::CSS_CLASSES, QJsonObject{{"mine", "fill:pink"}});
    FakeExporter l_Exporter;
    l_Exporter.m_Write = [&]()
    {
        l_Exporter.addStyle("A", l_Item, color);
    };
    const QString l_Class = kept.contains(MermaidItemData::CSS_CLASSES) ? "    cssClass \"A\" mine\n" : "";
    QCOMPARE(l_Exporter.toMermaid(l_Model), "fake\n    classDef mine fill:pink\n" + l_Class + style);
}

void TestI_MermaidExporter::keptData()
{
    ItemModel l_First;
    l_First.m_Mermaid = QJsonObject{{MermaidItemData::COMMENTS, QJsonArray{"%% one", "%% two"}},
                                    {MermaidItemData::DIRECTION, "direction LR"},
                                    {MermaidItemData::CSS_CLASSES, QJsonArray{"x", "y"}},
                                    {MermaidItemData::ACTIONS, QJsonArray{"click href \"url\" \"tip\""}}};
    ItemModel l_Second;
    l_Second.m_Mermaid = QJsonObject{{MermaidItemData::CSS_CLASSES, QJsonArray{"y"}}};
    DiagramModel l_Model;
    l_Model.m_Mermaid = QJsonObject{{MermaidDiagramData::FRONT_MATTER, "title: Mine"},
                                    {MermaidDiagramData::DIRECTIVES, QJsonArray{"%%{init: {}}%%"}},
                                    {MermaidDiagramData::COMMENTS, QJsonArray{"%% general"}},
                                    {MermaidDiagramData::OPTIONS, QJsonObject{{"direction", "direction TB"}}}};
    FakeExporter l_Exporter;
    l_Exporter.m_Write = [&]()
    {
        l_Exporter.addComments(l_First);
        l_Exporter.addDirection(l_First);
        l_Exporter.addStyle("A", l_First);
        l_Exporter.addComments(l_Second);
        l_Exporter.addDirection(l_Second);
        l_Exporter.addStyle("B", l_Second);
    };
    QCOMPARE(l_Exporter.toMermaid(l_Model), QString("---\ntitle: Mine\n---\n"
                                                    "%%{init: {}}%%\n"
                                                    "fake\n"
                                                    "    direction TB\n"
                                                    "    %% general\n"
                                                    "    %% one\n"
                                                    "    %% two\n"
                                                    "    direction LR\n"
                                                    "    cssClass \"A\" x\n"
                                                    "    cssClass \"A,B\" y\n"
                                                    "    click A href \"url\" \"tip\"\n"));
}

void TestI_MermaidExporter::keptIdentifiers()
{
    DiagramModel l_Model;
    const auto addBox = [](DiagramModel& p_rModel, const QString& p_Identifier)
    {
        std::shared_ptr<BoxModel> l_Box = std::make_shared<BoxModel>();
        l_Box->m_Mermaid.insert(MermaidItemData::IDENTIFIER, p_Identifier);
        p_rModel.add(ItemTypes::NAMESPACE, l_Box);
        return l_Box;
    };
    const QUuid l_Other = QUuid::createUuid();
    const std::shared_ptr<BoxModel> l_Box = addBox(l_Model, "Kept");
    const QUuid l_Inside = addBox(l_Box->m_Contained, "Inside")->m_ID;
    // Copied, and changed by hand
    const QUuid l_Copy = addBox(l_Model, "Kept")->m_ID;
    const QUuid l_Wrong = addBox(l_Model, "not valid")->m_ID;

    FakeExporter l_Exporter;
    QStringList l_Identifiers;
    l_Exporter.m_Write = [&]()
    {
        // The kept ones have priority, whatever the order
        l_Identifiers << l_Exporter.createIdentifier(l_Other, "Kept", "Item")
                      << l_Exporter.createIdentifier(l_Box->m_ID, "Name", "Item")
                      << l_Exporter.createIdentifier(l_Inside, "Name", "Item")
                      << l_Exporter.createIdentifier(l_Copy, "Name", "Item")
                      << l_Exporter.createIdentifier(l_Wrong, "Name", "Item");
    };
    l_Exporter.toMermaid(l_Model);
    QCOMPARE(l_Identifiers, QStringList() << "Kept_2" << "Kept" << "Inside" << "Name" << "Name_2");
}

void TestI_MermaidExporter::notes()
{
    DiagramModel l_Model;
    const auto addNote = [&l_Model]()
    {
        std::shared_ptr<NoteModel> l_Note = std::make_shared<NoteModel>();
        l_Model.add(ItemTypes::NOTE, l_Note);
        return l_Note->m_ID;
    };
    const auto addLink = [&l_Model](const QUuid& p_From, const QUuid& p_To)
    {
        std::shared_ptr<ConnectorModel> l_Link = std::make_shared<ConnectorModel>();
        l_Link->m_From.m_ItemID = p_From;
        l_Link->m_To.m_ItemID = p_To;
        l_Model.add(ItemTypes::NOTE_LINK, l_Link);
    };
    const QUuid l_First = addNote();
    const QUuid l_Second = addNote();
    const QUuid l_A = QUuid::createUuid();
    const QUuid l_B = QUuid::createUuid();
    addLink(l_First, l_A);
    addLink(l_B, l_First);
    // These ones mean nothing
    addLink(l_First, l_Second);
    addLink(l_A, l_B);

    FakeExporter l_Exporter;
    l_Exporter.toMermaid(l_Model);
    QCOMPARE(l_Exporter.getNoteTargets(l_First), QList<QUuid>() << l_A << l_B);
    QCOMPARE(l_Exporter.getNoteTargets(l_Second), QList<QUuid>());
    QVERIFY(l_Exporter.hasNote(l_A));
    QVERIFY(!l_Exporter.hasNote(l_Second));
}
