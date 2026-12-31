#include <TestI_MermaidImporter.h>

#include <QJsonArray>
#include <QRegularExpression>

#include <Mermaid/I_MermaidImporter.h>
#include <Mermaid/MermaidData.h>
#include <Model/ConnectorModel.h>
#include <Model/ItemTypes.h>
#include <Model/NoteModel.h>
#include <Model/StateModel.h>

QTEST_APPLESS_MAIN(TestI_MermaidImporter)

// Every line is an item, except the ones which contain "unknown"
class FakeImporter: public I_MermaidImporter
{
public:
    using I_MermaidImporter::unescape;
    using I_MermaidImporter::fillComments;
    using I_MermaidImporter::fillItem;
    using I_MermaidImporter::takeComments;
    using I_MermaidImporter::addCssClass;

    QStringList m_Lines;
    QString m_OpenedBlock;

protected:
    QString getOpenedBlock() const { return m_OpenedBlock; }
    QStringList getHeaders() const { return QStringList() << "fake" << "fake-v2"; }
    void clear() { m_Lines.clear(); }
    bool readLine(const QString& p_Line)
    {
        if( p_Line.contains("unknown") || p_Line.contains(QRegularExpression("^(style|classDef|cssClass|class A,|click|link|direction|acc|hide) ?")) )
        {
            return false;
        }
        m_Lines.append(p_Line);
        this->takeComments(p_Line);
        m_OpenedBlock = p_Line.startsWith("block ") ? p_Line.section(' ', 1) : m_OpenedBlock;
        return true;
    }
    void build(DiagramModel& p_rModel)
    {
        for( const QString& i_line: m_Lines )
        {
            std::shared_ptr<StateModel> l_State = std::make_shared<StateModel>();
            l_State->m_Name = i_line;
            this->fillItem(i_line, i_line, *l_State);
            p_rModel.add(ItemTypes::STATE, l_State);
        }
    }
};

void TestI_MermaidImporter::otherTypes_data()
{
    QTest::addColumn<QString>("text");
    QTest::newRow("empty") << "";
    QTest::newRow("only a comment") << "%% fake";
    QTest::newRow("other diagram") << "gantt\nA";
    QTest::newRow("not mermaid") << "{ \"States\": [] }";
    QTest::newRow("front matter without end") << "---\nfake\nA";
}
void TestI_MermaidImporter::otherTypes()
{
    QFETCH(QString, text);
    DiagramModel l_Model;
    l_Model.add(ItemTypes::STATE, std::make_shared<StateModel>());
    QStringList l_Remarks("previous");

    // Nothing is changed
    QVERIFY(!FakeImporter().fromMermaid(text, l_Model, l_Remarks));
    QCOMPARE(int(l_Model.getItems(ItemTypes::STATE).count()), 1);
    QCOMPARE(l_Remarks, QStringList("previous"));
}

void TestI_MermaidImporter::lines_data()
{
    QTest::addColumn<QString>("text");
    QTest::addColumn<QStringList>("lines");
    QTest::newRow("header only") << "fake" << QStringList();
    QTest::newRow("simple") << "fake\n  A\n\n\tB  \n" << (QStringList() << "A" << "B");
    QTest::newRow("windows") << "fake-v2\r\nA\r\nB\r\n" << (QStringList() << "A" << "B");
    QTest::newRow("comments") << "%% first\nfake\n%% second\nA" << QStringList("A");
    QTest::newRow("front matter") << "---\ntitle: fake\n---\nfake\nA" << QStringList("A");
    QTest::newRow("options") << "%%{init: {}}%%\nfake\nA" << QStringList("A");
    QTest::newRow("options on several lines") << "%%{init: {\n'theme': 'dark'\n} }%%\nfake\nA" << QStringList("A");
    QTest::newRow("markdown") << "```mermaid\nfake\nA\n```\n" << QStringList("A");
    QTest::newRow("semicolons") << "fake;\nA;\nB ;" << (QStringList() << "A" << "B");
    QTest::newRow("escaped character") << "fake\nA : 1 #gt;" << QStringList("A : 1 #gt;");
    QTest::newRow("block on one line") << "fake\nstate A { B --> C }" << (QStringList() << "state A {" << "B --> C" << "}");
    QTest::newRow("empty block") << "fake\nclass A { }" << (QStringList() << "class A {" << "}");
    QTest::newRow("block") << "fake\nclass A {\nB\n}" << (QStringList() << "class A {" << "B" << "}");
    QTest::newRow("brace into a text") << "fake\nstate \"{a} b\" as A" << QStringList("state \"{a} b\" as A");
}
void TestI_MermaidImporter::lines()
{
    QFETCH(QString, text);
    QFETCH(QStringList, lines);
    FakeImporter l_Importer;
    DiagramModel l_Model;
    QStringList l_Remarks;

    QVERIFY(l_Importer.fromMermaid(text, l_Model, l_Remarks));
    QCOMPARE(l_Importer.m_Lines, lines);
    QCOMPARE(l_Remarks, QStringList());
    QCOMPARE(l_Model.getItems(ItemTypes::STATE).count(), lines.count());
}

void TestI_MermaidImporter::remarks()
{
    FakeImporter l_Importer;
    DiagramModel l_Model;
    QStringList l_Remarks;
    QVERIFY(l_Importer.fromMermaid("fake\n%% comment\nA\n  unknown 1\n\nunknown 2", l_Model, l_Remarks));
    QCOMPARE(l_Remarks, QStringList() << "Line 4 ignored: unknown 1" << "Line 6 ignored: unknown 2");

    // Nothing remains from the previous one
    QVERIFY(l_Importer.fromMermaid("fake\nB", l_Model, l_Remarks));
    QCOMPARE(l_Remarks, QStringList());
    QCOMPARE(int(l_Model.getItems(ItemTypes::STATE).count()), 1);
}

void TestI_MermaidImporter::itemsArePlaced()
{
    DiagramModel l_Model;
    QStringList l_Remarks;
    QVERIFY(FakeImporter().fromMermaid("fake\nA\nB", l_Model, l_Remarks));
    const QList<DiagramModel::Item> l_Items = l_Model.getItems(ItemTypes::STATE);
    QVERIFY(l_Items[0]->m_Position != l_Items[1]->m_Position);
}

void TestI_MermaidImporter::colors_data()
{
    QTest::addColumn<QString>("line");
    QTest::addColumn<QString>("color");
    QTest::newRow("name") << "style A fill:pink" << "pink";
    QTest::newRow("RGB") << "style A stroke:#333,fill:#ff9966,color:black" << "#ff9966";
    QTest::newRow("short RGB") << "style A fill: #f96, stroke:#333" << "#f96";
    QTest::newRow("several") << "style B,A fill:pink" << "pink";
    QTest::newRow("important") << "style A fill:pink !important" << "pink";
    QTest::newRow("no background") << "style A stroke:pink" << "";
    QTest::newRow("none") << "style A fill:none" << "";
    QTest::newRow("another item") << "style B fill:pink" << "";
    QTest::newRow("class") << "classDef mine fill:pink" << "pink";
    QTest::newRow("another class") << "classDef other fill:pink" << "";
    QTest::newRow("css class") << "classDef mine fill:red\nclassDef other fill:pink\ncssClass \"B, A\" other" << "pink";
    QTest::newRow("style before class") << "classDef mine fill:red\nstyle A fill:pink" << "pink";
}
void TestI_MermaidImporter::colors()
{
    QFETCH(QString, line);
    QFETCH(QString, color);
    FakeImporter l_Importer;
    DiagramModel l_Model;
    QStringList l_Remarks;
    QVERIFY(l_Importer.fromMermaid("fake\nA\nB\n" + line, l_Model, l_Remarks));
    QCOMPARE(l_Remarks, QStringList());
    if( !line.contains("cssClass") )
    {
        l_Importer.addCssClass("A", "mine");
    }
    StateModel l_State;
    l_Importer.fillItem("A", "A", l_State);
    QCOMPARE(l_State.m_Color, color);
}

void TestI_MermaidImporter::unescape_data()
{
    QTest::addColumn<QString>("text");
    QTest::addColumn<QString>("unescaped");
    QTest::newRow("nothing") << " a b " << "a b";
    QTest::newRow("numbers") << "#60;#60;a#62;#62;" << "<<a>>";
    QTest::newRow("names") << "#lt;#quot;#amp;#gt;" << "<\"&>";
    QTest::newRow("html") << "a &lt; b &#62; c" << "a < b > c";
    QTest::newRow("only once") << "#35;60;" << "#60;";
    QTest::newRow("unknown") << "#abc; #1" << "#abc; #1";
    QTest::newRow("line breaks") << "a<br/>b <br> c<BR />d\\ne" << "a\nb\nc\nd\ne";
    QTest::newRow("escaped line break") << "a#60;br/#62;b" << "a<br/>b";
}
void TestI_MermaidImporter::unescape()
{
    QFETCH(QString, text);
    QFETCH(QString, unescaped);
    QCOMPARE(FakeImporter::unescape(text), unescaped);
}

void TestI_MermaidImporter::keptByDiagram()
{
    FakeImporter l_Importer;
    DiagramModel l_Model;
    QStringList l_Remarks;
    QVERIFY(l_Importer.fromMermaid("---\ntitle: Mine\nconfig:\n  theme: dark\n---\n%%{init: {}}%%\nfake\n%% about A\nA\n"
                                   "direction LR\ndirection TB\naccTitle: Title\naccDescr {\nSeveral\nlines\n}\n"
                                   "classDef mine,other fill:pink\nclassDef mine stroke:red\n%% last", l_Model, l_Remarks));
    QCOMPARE(l_Remarks, QStringList());
    QCOMPARE(l_Importer.m_Lines, QStringList("A"));
    QCOMPARE(l_Model.m_Mermaid[MermaidDiagramData::FRONT_MATTER].toString(), QString("title: Mine\nconfig:\n  theme: dark"));
    QCOMPARE(l_Model.m_Mermaid[MermaidDiagramData::DIRECTIVES].toArray(), QJsonArray{"%%{init: {}}%%"});
    // The other one is about an item
    QCOMPARE(l_Model.m_Mermaid[MermaidDiagramData::COMMENTS].toArray(), QJsonArray{"%% last"});

    // The last direction wins
    QStringList l_Options;
    for( const QJsonValue& i_option: l_Model.m_Mermaid[MermaidDiagramData::OPTIONS].toObject() )
    {
        l_Options.append(i_option.toString());
    }
    l_Options.sort();
    QCOMPARE(l_Options, QStringList() << "accDescr: Several lines" << "accTitle: Title" << "direction TB");

    const QJsonObject l_Classes = l_Model.m_Mermaid[MermaidDiagramData::CSS_CLASSES].toObject();
    QCOMPARE(l_Classes["mine"].toString(), QString("fill:pink,stroke:red"));
    QCOMPARE(l_Classes["other"].toString(), QString("fill:pink"));

    // Nothing remains from the previous one
    DiagramModel l_Next;
    QVERIFY(l_Importer.fromMermaid("fake\nA", l_Next, l_Remarks));
    QVERIFY(l_Next.m_Mermaid.isEmpty());
}

void TestI_MermaidImporter::keptByItems()
{
    FakeImporter l_Importer;
    DiagramModel l_Model;
    QStringList l_Remarks;
    QVERIFY(l_Importer.fromMermaid("fake\n%% one\n%% two\nA\nB\nstyle A fill:rgb(1,2,3),stroke:red\n"
                                   "click A href \"url\" \"tip\"\nblock A\ndirection LR", l_Model, l_Remarks));
    QCOMPARE(l_Remarks, QStringList());
    l_Importer.addCssClass("A", "mine");

    StateModel l_A;
    l_Importer.fillItem("A", "Name", l_A);
    QCOMPARE(l_A.m_Color, QString());
    QCOMPARE(l_A.m_Mermaid, (QJsonObject{{MermaidItemData::IDENTIFIER, "A"},
                                         {MermaidItemData::FILL, "rgb(1,2,3)"},
                                         {MermaidItemData::STYLE, "stroke:red"},
                                         {MermaidItemData::CSS_CLASSES, QJsonArray{"mine"}},
                                         {MermaidItemData::ACTIONS, QJsonArray{"click href \"url\" \"tip\""}},
                                         {MermaidItemData::COMMENTS, QJsonArray{"%% one", "%% two"}},
                                         {MermaidItemData::DIRECTION, "direction LR"}}));

    // Nothing is kept when there is nothing special
    StateModel l_B;
    l_Importer.fillItem("B", "B", l_B);
    QCOMPARE(l_B.m_Mermaid, QJsonObject());
    // The exporter could not write this one
    l_Importer.fillItem("not valid", "B", l_B);
    QCOMPARE(l_B.m_Mermaid, QJsonObject());

    ItemModel l_Item;
    l_Importer.fillComments("A", l_Item);
    QCOMPARE(l_Item.m_Mermaid, (QJsonObject{{MermaidItemData::COMMENTS, QJsonArray{"%% one", "%% two"}}}));
}

void TestI_MermaidImporter::notes()
{
    // With and without target
    struct Importer: public FakeImporter
    {
        using I_MermaidImporter::addNote;
    };
    DiagramModel l_Model;
    DiagramModel l_Container;
    StateModel l_Target;
    ItemModel* l_Note = nullptr;
    Importer::addNote("a<br/>b #lt;c#gt;", &l_Target, ConnectableTypes::STATE, l_Container, l_Model, l_Note);
    QCOMPARE(int(l_Container.getItems(ItemTypes::NOTE).count()), 1);
    QCOMPARE(dynamic_cast<NoteModel&>(*l_Note).m_Text, QString("a\nb <c>"));
    QCOMPARE(int(l_Model.getItems(ItemTypes::NOTE_LINK).count()), 1);
    const ConnectorModel& l_Link = dynamic_cast<const ConnectorModel&>(*l_Model.getItems(ItemTypes::NOTE_LINK)[0]);
    QCOMPARE(l_Link.m_From.m_ItemID, l_Note->m_ID);
    QCOMPARE(l_Link.m_From.m_ItemType, QString(ConnectableTypes::NOTE));
    QCOMPARE(l_Link.m_To.m_ItemID, l_Target.m_ID);
    QCOMPARE(l_Link.m_To.m_ItemType, QString(ConnectableTypes::STATE));

    Importer::addNote("free", nullptr, "", l_Model, l_Model, l_Note);
    QCOMPARE(int(l_Model.getItems(ItemTypes::NOTE).count()), 1);
    QCOMPARE(int(l_Model.getItems(ItemTypes::NOTE_LINK).count()), 1);
}
