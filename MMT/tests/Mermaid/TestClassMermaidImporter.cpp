#include <TestClassMermaidImporter.h>

#include <Mermaid/ClassMermaidExporter.h>
#include <Mermaid/ClassMermaidImporter.h>
#include <Model/ClassModel.h>
#include <Model/ItemTypes.h>
#include <Model/OwnershipModel.h>

QTEST_APPLESS_MAIN(TestClassMermaidImporter)

struct Imported
{
    Imported(const QString& p_Lines)
    {
        m_isRead = ClassMermaidImporter().fromMermaid("classDiagram\n" + p_Lines, m_Model, m_Remarks);
        this->readClasses(m_Model);
    }
    void readClasses(const DiagramModel& p_Model)
    {
        for( const DiagramModel::Item& i_item: p_Model.getItems(ItemTypes::CLASS) )
        {
            std::shared_ptr<ClassModel> l_Class = std::dynamic_pointer_cast<ClassModel>(i_item);
            m_Classes.append(l_Class);
            this->readClasses(l_Class->m_Contained);
        }
    }
    QStringList names() const
    {
        QStringList l_Ret;
        for( const std::shared_ptr<ClassModel>& i_class: m_Classes )
        {
            l_Ret.append(i_class->m_Name);
        }
        return l_Ret;
    }
    QString getName(const QUuid& p_ID) const
    {
        for( const std::shared_ptr<ClassModel>& i_class: m_Classes )
        {
            if( p_ID == i_class->m_ID )
            {
                return i_class->m_Name;
            }
        }
        return "?";
    }
    // Type From->To attributes
    QStringList relations() const
    {
        QStringList l_Ret;
        for( const QString& i_type: m_Model.getTypes() )
        {
            for( const DiagramModel::Item& i_item: m_Model.getItems(i_type) )
            {
                const ConnectorModel* l_Connector = dynamic_cast<const ConnectorModel*>(i_item.get());
                if( nullptr == l_Connector )
                {
                    continue;
                }
                QString l_Text = i_type + " " + this->getName(l_Connector->m_From.m_ItemID) + "->" + this->getName(l_Connector->m_To.m_ItemID);
                const OwnershipModel* l_Ownership = dynamic_cast<const OwnershipModel*>(l_Connector);
                if( (nullptr != l_Ownership) && !l_Ownership->m_AttributeNames.join("").isEmpty() )
                {
                    l_Text += " " + l_Ownership->m_AttributeNames.join("|");
                }
                l_Ret.append(l_Text);
            }
        }
        return l_Ret;
    }

    bool m_isRead = false;
    DiagramModel m_Model;
    QStringList m_Remarks;
    QList<std::shared_ptr<ClassModel>> m_Classes;
};

void TestClassMermaidImporter::otherType()
{
    DiagramModel l_Model;
    QStringList l_Remarks;
    QVERIFY(!ClassMermaidImporter().fromMermaid("stateDiagram-v2\nA", l_Model, l_Remarks));
    QVERIFY(ClassMermaidImporter().fromMermaid("classDiagram-v2\nclass A", l_Model, l_Remarks));
    QVERIFY(!l_Model.isEmpty());
}

void TestClassMermaidImporter::classes_data()
{
    QTest::addColumn<QString>("lines");
    QTest::addColumn<QStringList>("names");
    QTest::newRow("none") << "" << QStringList();
    QTest::newRow("simple") << "class A\nclass B" << (QStringList() << "A" << "B");
    QTest::newRow("twice") << "class A\nclass A" << QStringList("A");
    QTest::newRow("label") << "class A[\"My #lt;class#gt;\"]" << QStringList("My <class>");
    QTest::newRow("template") << "class List~T~\nList : x" << QStringList("List<T>");
    QTest::newRow("quoted") << "class `My class`" << QStringList("My class");
    QTest::newRow("accents") << QString::fromUtf8("class \xC3\x89t\xC3\xA9") << QStringList(QString::fromUtf8("\xC3\x89t\xC3\xA9"));
    QTest::newRow("from a member") << "A : int x" << QStringList("A");
    QTest::newRow("from a relation") << "A <|-- B" << (QStringList() << "A" << "B");
    QTest::newRow("css class") << "class A:::mine" << QStringList("A");
}
void TestClassMermaidImporter::classes()
{
    QFETCH(QString, lines);
    QFETCH(QStringList, names);
    const Imported l_Imported(lines);
    QVERIFY(l_Imported.m_isRead);
    QCOMPARE(l_Imported.names(), names);
    QCOMPARE(l_Imported.m_Remarks, QStringList());
}

void TestClassMermaidImporter::members_data()
{
    QTest::addColumn<QString>("member");
    QTest::addColumn<QString>("method");
    QTest::addColumn<QString>("attribute");
    QTest::newRow("attribute") << "-int m_x" << "" << "-int m_x";
    QTest::newRow("static attribute") << "+int s_x$" << "" << "+static int s_x";
    QTest::newRow("method") << "+run()" << "+run()" << "";
    QTest::newRow("returned type") << "#size(int p_x) int" << "#size(int p_x) : int" << "";
    QTest::newRow("abstract") << "+stop()*" << "+abstract stop()" << "";
    QTest::newRow("abstract with type") << "+stop() bool*" << "+abstract stop() : bool" << "";
    QTest::newRow("static") << "create()$ A" << "static create() : A" << "";
    QTest::newRow("const") << "isEmpty() const" << "isEmpty() const" << "";
    QTest::newRow("pure") << "virtual void run() = 0" << "virtual void run() = 0" << "";
    QTest::newRow("template") << "List~int~ m_List" << "" << "List<int> m_List";
    QTest::newRow("package") << "~int x" << "" << "~int x";
    QTest::newRow("escaped") << "f(int #amp;x)" << "f(int &x)" << "";
}
void TestClassMermaidImporter::members()
{
    QFETCH(QString, member);
    QFETCH(QString, method);
    QFETCH(QString, attribute);
    // Both ways to write it
    for( const QString& i_lines: {"class A {\n" + member + "\n}", "A : " + member} )
    {
        const Imported l_Imported(i_lines);
        QCOMPARE(l_Imported.names(), QStringList("A"));
        QCOMPARE(l_Imported.m_Classes[0]->m_Methods.join("|"), method);
        QCOMPARE(l_Imported.m_Classes[0]->m_Attributes.join("|"), attribute);
        QCOMPARE(l_Imported.m_Remarks, QStringList());
    }
}

void TestClassMermaidImporter::relations_data()
{
    QTest::addColumn<QString>("line");
    QTest::addColumn<QString>("relation");
    QTest::newRow("generalization") << "A <|-- B" << "Generalizations B->A";
    QTest::newRow("generalization, right") << "A --|> B" << "Generalizations A->B";
    QTest::newRow("implementation") << "A <|.. B" << "Implementations B->A";
    QTest::newRow("implementation, right") << "A ..|> B" << "Implementations A->B";
    QTest::newRow("composition") << "A *-- B : m_x, m_y" << "Compositions A->B m_x|m_y";
    QTest::newRow("composition, right") << "A --* B" << "Compositions B->A";
    QTest::newRow("aggregation") << "A o-- B : m_x" << "Aggregations A->B m_x";
    QTest::newRow("aggregation, right") << "A --o B" << "Aggregations B->A";
    QTest::newRow("without spaces") << "A<|--B" << "Generalizations B->A";
    QTest::newRow("name beginning with o") << "A --other" << "Aggregations A->other";
    QTest::newRow("to itself") << "A *-- A" << "Compositions A->A";
}
void TestClassMermaidImporter::relations()
{
    QFETCH(QString, line);
    QFETCH(QString, relation);
    const Imported l_Imported(line);
    QCOMPARE(l_Imported.relations(), QStringList(relation));
    // Relations without tip are not exactly aggregations
    QCOMPARE(int(l_Imported.m_Remarks.count()), line.contains("other") ? 1 : 0);
}

void TestClassMermaidImporter::remarks_data()
{
    QTest::addColumn<QString>("line");
    QTest::addColumn<QString>("remark");
    QTest::addColumn<QString>("relation");
    QTest::newRow("association") << "A --> B : uses" << "imported as an aggregation" << "Aggregations A->B uses";
    QTest::newRow("association, left") << "A <-- B" << "imported as an aggregation" << "Aggregations B->A";
    QTest::newRow("dependency") << "A ..> B" << "imported as an aggregation" << "Aggregations A->B";
    QTest::newRow("link") << "A -- B" << "imported as an aggregation" << "Aggregations A->B";
    QTest::newRow("cardinalities") << "A \"1\" *-- \"0..*\" B" << "has cardinalities, which are ignored" << "Compositions A->B";
    QTest::newRow("text") << "A <|-- B : is a" << "has a text, which is ignored" << "Generalizations B->A";
    QTest::newRow("stereotype") << "class A <<interface>>" << "has a stereotype, which is ignored" << "";
    QTest::newRow("note") << "note for A \"text\"" << "ignored" << "";
    QTest::newRow("direction") << "direction LR" << "ignored" << "";
    QTest::newRow("not mermaid") << "A == B" << "ignored" << "";
}
void TestClassMermaidImporter::remarks()
{
    QFETCH(QString, line);
    QFETCH(QString, remark);
    QFETCH(QString, relation);
    const Imported l_Imported(line);
    QCOMPARE(l_Imported.m_Remarks, QStringList("Line 2 " + remark + ": " + line));
    QCOMPARE(l_Imported.relations().join("|"), relation);
}

void TestClassMermaidImporter::namespaces()
{
    const Imported l_Imported("namespace Shapes {\nclass A {\n<<abstract>>\nint x\n}\nclass B\n}\nclass C");
    QCOMPARE(l_Imported.names(), QStringList() << "A" << "B" << "C");
    QCOMPARE(l_Imported.m_Classes[0]->m_Attributes, QStringList("int x"));
    QCOMPARE(l_Imported.m_Remarks, QStringList() << "Line 2 ignored: namespace Shapes {"
                                                 << "Line 4 is a stereotype, which is ignored: <<abstract>>");
}

void TestClassMermaidImporter::contained()
{
    const Imported l_Imported("A -- B : contains\nB -- C : contains\nC *-- A");
    QCOMPARE(int(l_Imported.m_Model.getItems(ItemTypes::CLASS).count()), 1);
    QCOMPARE(l_Imported.names(), QStringList() << "A" << "B" << "C");
    QCOMPARE(int(l_Imported.m_Classes[0]->m_Contained.getItems(ItemTypes::CLASS).count()), 1);
    QCOMPARE(int(l_Imported.m_Classes[1]->m_Contained.getItems(ItemTypes::CLASS).count()), 1);
    QCOMPARE(l_Imported.relations(), QStringList("Compositions C->A"));
    QCOMPARE(l_Imported.m_Remarks, QStringList());
}
void TestClassMermaidImporter::impossibleContained_data()
{
    QTest::addColumn<QString>("line");
    QTest::newRow("itself") << "A -- A : contains";
    QTest::newRow("loop") << "B -- A : contains";
    QTest::newRow("two containers") << "C -- B : contains";
}
void TestClassMermaidImporter::impossibleContained()
{
    QFETCH(QString, line);
    const Imported l_Imported("class C\nA -- B : contains\n" + line);
    // No class is lost
    QCOMPARE(int(l_Imported.names().count()), 3);
    QCOMPARE(int(l_Imported.relations().count()), 1);
    QCOMPARE(int(l_Imported.m_Remarks.count()), 1);
}

void TestClassMermaidImporter::colors()
{
    const Imported l_Imported("class A\nclass B:::mine\nclass C\nA *-- D:::mine\nstyle A fill:#f96\nclassDef mine fill:pink");
    QStringList l_Colors;
    for( const std::shared_ptr<ClassModel>& i_class: l_Imported.m_Classes )
    {
        l_Colors.append(i_class->m_Color);
    }
    QCOMPARE(l_Colors, QStringList() << "#f96" << "pink" << "" << "pink");
}

void TestClassMermaidImporter::roundTrip()
{
    // Names and texts which are difficult to write in mermaid
    Imported l_Imported("class A[\"My #lt;class#gt; #quot;1#quot;\"]\n"
                        "A : +List~int~ m_List\nA : +run(int #amp;x) const\nA : -int s_x$\nA : +stop()*\n"
                        "class B~T~\nA -- C : contains\nC *-- B : m_x, m_y\nB <|-- D\nB <|.. E\nD o-- D\n"
                        "style A fill:pink\nstyle C fill:#ff9966");
    l_Imported.m_Classes[0]->m_Methods.append("operator~()");
    l_Imported.m_Classes[0]->m_Methods.append("__init__(self) : None");
    const QString l_Exported = ClassMermaidExporter().toMermaid(l_Imported.m_Model);

    DiagramModel l_Model;
    QStringList l_Remarks;
    QVERIFY(ClassMermaidImporter().fromMermaid(l_Exported, l_Model, l_Remarks));
    QCOMPARE(l_Remarks, QStringList());
    QCOMPARE(ClassMermaidExporter().toMermaid(l_Model), l_Exported);
}
