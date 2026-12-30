#include <TestI_MermaidImporter.h>

#include <QRegularExpression>

#include <Mermaid/I_MermaidImporter.h>
#include <Model/ItemTypes.h>
#include <Model/StateModel.h>

QTEST_APPLESS_MAIN(TestI_MermaidImporter)

// Every line is an item, except the ones which contain "unknown"
class FakeImporter: public I_MermaidImporter
{
public:
    using I_MermaidImporter::unescape;
    using I_MermaidImporter::getColor;
    using I_MermaidImporter::addCssClass;

    QStringList m_Lines;

protected:
    QStringList getHeaders() const { return QStringList() << "fake" << "fake-v2"; }
    void clear() { m_Lines.clear(); }
    bool readLine(const QString& p_Line)
    {
        if( p_Line.contains("unknown") || p_Line.contains(QRegularExpression("^(style|classDef|cssClass) ")) )
        {
            return false;
        }
        m_Lines.append(p_Line);
        return true;
    }
    void build(DiagramModel& p_rModel)
    {
        for( const QString& i_line: m_Lines )
        {
            std::shared_ptr<StateModel> l_State = std::make_shared<StateModel>();
            l_State->m_Name = i_line;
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
    QVERIFY(l_Importer.fromMermaid("fake\n" + line, l_Model, l_Remarks));
    QCOMPARE(l_Remarks, QStringList());
    if( !line.contains("cssClass") )
    {
        l_Importer.addCssClass("A", "mine");
    }
    QCOMPARE(l_Importer.getColor("A"), color);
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
