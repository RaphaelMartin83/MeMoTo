#include <TestClassMermaidImporter.h>

#include <Mermaid/ClassMermaidExporter.h>
#include <Mermaid/ClassMermaidImporter.h>
#include <Model/ClassModel.h>
#include <Model/ItemTypes.h>
#include <Model/NoteModel.h>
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
        for( const DiagramModel::Item& i_item: p_Model.getItems(ItemTypes::NAMESPACE) )
        {
            this->readClasses(dynamic_cast<const ContainerModel&>(*i_item).m_Contained);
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
                const RelationModel* l_Relation = dynamic_cast<const RelationModel*>(l_Connector);
                const OwnershipModel* l_Ownership = dynamic_cast<const OwnershipModel*>(l_Connector);
                if( nullptr != l_Ownership )
                {
                    l_Text += " " + l_Ownership->m_AttributeNames.join("|");
                }
                else if( nullptr != l_Relation )
                {
                    l_Text += " " + l_Relation->getText();
                }
                if( (nullptr != l_Relation) && !(l_Relation->m_FromCardinality + l_Relation->m_ToCardinality).isEmpty() )
                {
                    l_Text += " " + l_Relation->m_FromCardinality + "/" + l_Relation->m_ToCardinality;
                }
                l_Text = l_Text.simplified();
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
    QTest::newRow("name beginning with o") << "A --other" << "Associations A->other";
    QTest::newRow("association") << "A --> B : uses" << "Associations A->B uses";
    QTest::newRow("association, left") << "A <-- B" << "Associations A->B";
    QTest::newRow("dependency") << "A ..> B" << "Associations A->B";
    QTest::newRow("link") << "A -- B" << "Associations A->B";
    QTest::newRow("two tips") << "A <|--|> B" << "Associations A->B";
    QTest::newRow("dashed aggregation") << "A o.. B" << "Associations A->B";
    QTest::newRow("text") << "A <|-- B : is a" << "Generalizations B->A is a";
    QTest::newRow("cardinalities") << "A \"1\" *-- \"0..*\" B" << "Compositions A->B 1/0..*";
    QTest::newRow("cardinalities, right") << "A \"1\" --* \"0..*\" B" << "Compositions B->A 0..*/1";
    QTest::newRow("to itself") << "A *-- A" << "Compositions A->A";
}
void TestClassMermaidImporter::relations()
{
    QFETCH(QString, line);
    QFETCH(QString, relation);
    const Imported l_Imported(line);
    QCOMPARE(l_Imported.relations(), QStringList(relation));
    QCOMPARE(l_Imported.m_Remarks, QStringList());
}

void TestClassMermaidImporter::remarks_data()
{
    QTest::addColumn<QString>("line");
    QTest::addColumn<QString>("remark");
    QTest::newRow("not mermaid") << "A == B" << "ignored";
    QTest::newRow("action without class") << "}" << "ignored";
}
void TestClassMermaidImporter::remarks()
{
    QFETCH(QString, line);
    QFETCH(QString, remark);
    const Imported l_Imported(line);
    QCOMPARE(l_Imported.m_Remarks, QStringList("Line 2 " + remark + ": " + line));
}

void TestClassMermaidImporter::stereotypes_data()
{
    QTest::addColumn<QString>("lines");
    QTest::addColumn<QString>("stereotype");
    QTest::newRow("none") << "class A" << "";
    QTest::newRow("line") << "<<interface>> A" << "<<interface>>";
    QTest::newRow("inline") << "class A <<interface>>" << "<<interface>>";
    QTest::newRow("body") << "class A {\n<<interface>>\n}" << "<<interface>>";
    QTest::newRow("several") << "class A {\n<<a>>\n<<b>>\n}\n<<a>> A" << "<<a>> <<b>>";
}
void TestClassMermaidImporter::stereotypes()
{
    QFETCH(QString, lines);
    const Imported l_Imported(lines);
    QCOMPARE(l_Imported.names(), QStringList("A"));
    QTEST(l_Imported.m_Classes[0]->m_Stereotype, "stereotype");
    QCOMPARE(l_Imported.m_Classes[0]->m_Attributes, QStringList());
    QCOMPARE(l_Imported.m_Remarks, QStringList());
}

// Name(classes, other namespaces)
static QString toString(const DiagramModel& p_Model)
{
    QStringList l_Ret;
    for( const DiagramModel::Item& i_item: p_Model.getItems(ItemTypes::CLASS) )
    {
        l_Ret.append(dynamic_cast<const ClassModel&>(*i_item).m_Name);
    }
    for( const DiagramModel::Item& i_item: p_Model.getItems(ItemTypes::NAMESPACE) )
    {
        const BoxModel& l_Box = dynamic_cast<const BoxModel&>(*i_item);
        l_Ret.append(l_Box.m_Name + "(" + toString(l_Box.m_Contained) + ")");
    }
    return l_Ret.join(",");
}
void TestClassMermaidImporter::namespaces_data()
{
    QTest::addColumn<QString>("lines");
    QTest::addColumn<QString>("content");
    QTest::newRow("simple") << "namespace N {\nclass A {\nint x\n}\nclass B\n}\nclass C" << "C,N(A,B)";
    QTest::newRow("path") << "namespace N.M {\nclass A\n}\nnamespace N {\nclass B\n}" << "N(B,M(A))";
    QTest::newRow("into another one") << "namespace N {\nnamespace M {\nclass A\n}\nclass B\n}" << "N(B,M(A))";
    QTest::newRow("label") << "namespace N[\"My #lt;own#gt;\"] {\nclass A\n}" << "My <own>(A)";
    QTest::newRow("same name twice") << "namespace N.X {\nclass A\n}\nnamespace M.X {\nclass B\n}" << "N(X(A)),M(X(B))";
    QTest::newRow("known before") << "A --> B\nnamespace N {\nclass A\n}" << "B,N(A)";
    QTest::newRow("contained has priority") << "namespace N {\nclass A\nclass B\n}\nA -- B : contains" << "N(A)";
}
void TestClassMermaidImporter::namespaces()
{
    QFETCH(QString, lines);
    const Imported l_Imported(lines);
    QTEST(toString(l_Imported.m_Model), "content");
    QCOMPARE(l_Imported.m_Remarks, QStringList());
}

void TestClassMermaidImporter::notes()
{
    const Imported l_Imported("note \"General\"\nnamespace N {\nclass A\n}\nnote for A \"one<br/>two\"");
    QCOMPARE(l_Imported.m_Remarks, QStringList());
    QCOMPARE(int(l_Imported.m_Model.getItems(ItemTypes::NOTE).count()), 1);
    QCOMPARE(dynamic_cast<const NoteModel&>(*l_Imported.m_Model.getItems(ItemTypes::NOTE)[0]).m_Text, QString("General"));
    // Next to its class
    const BoxModel& l_Namespace = dynamic_cast<const BoxModel&>(*l_Imported.m_Model.getItems(ItemTypes::NAMESPACE)[0]);
    QCOMPARE(int(l_Namespace.m_Contained.getItems(ItemTypes::NOTE).count()), 1);
    QCOMPARE(dynamic_cast<const NoteModel&>(*l_Namespace.m_Contained.getItems(ItemTypes::NOTE)[0]).m_Text, QString("one\ntwo"));
    QCOMPARE(int(l_Imported.m_Model.getItems(ItemTypes::NOTE_LINK).count()), 1);
    QCOMPARE(dynamic_cast<const ConnectorModel&>(*l_Imported.m_Model.getItems(ItemTypes::NOTE_LINK)[0]).m_To.m_ItemID,
             l_Imported.m_Classes[0]->m_ID);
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
    // It remains a relation, with its text
    QCOMPARE(l_Imported.m_Remarks, QStringList());
    QVERIFY(l_Imported.relations()[0].endsWith(" contains"));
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

void TestClassMermaidImporter::dashes()
{
    // Mermaid does not take the identifiers with a dash or a dot everywhere, for instance to give a style
    const Imported l_Imported("class my-class\nmy-class --> `an.other`\ncssClass \"my-class\" red\nclassDef red fill:#ff0000\n"
                              "class my_class\nmy_class --> my-class");
    QCOMPARE(l_Imported.m_Remarks, QStringList());
    const QString l_Exported = ClassMermaidExporter().toMermaid(l_Imported.m_Model);
    for( const char* i_line: {"class my_class[\"my-class\"]", "class an_other[\"an.other\"]", "class my_class_2[\"my_class\"]",
                              "my_class --> an_other", "my_class_2 --> my_class", "cssClass \"my_class\" red"} )
    {
        QVERIFY2(l_Exported.contains(QString("    ") + i_line + '\n'), qPrintable(l_Exported));
    }
}

void TestClassMermaidImporter::nothingIsLost()
{
    // Exported exactly as it was written
    const QString l_Mermaid("---\ntitle: My title\n---\n"
                            "%%{init: {'theme':'forest'}}%%\n"
                            "classDiagram\n"
                            "    accTitle: Accessible\n"
                            "    direction LR\n"
                            "    %% about the farm\n"
                            "    namespace Farm[\"The farm\"] {\n"
                            "        namespace Birds.Water[\"Water birds\"] {\n"
                            "            class D[\"Wild duck\"] {\n"
                            "                <<abstract>>\n"
                            "                +List~int~ eggs\n"
                            "                +swim()*\n"
                            "                +count() int$\n"
                            "            }\n"
                            "        }\n"
                            "        class Barn~T~\n"
                            "    }\n"
                            "    %% about the goose\n"
                            "    class Goose {\n"
                            "        <<service>>\n"
                            "        <<singleton>>\n"
                            "        +fly(int height, List~string~ where) bool\n"
                            "    }\n"
                            "    Goose --|> Barn : lives in\n"
                            "    Barn \"1\" o-- \"many\" D : ducks\n"
                            "    %% about the relation\n"
                            "    D <..> Goose : follows#58; closely\n"
                            "    note for Goose \"a<br/>b #34;c#34;\"\n"
                            "    note \"General\"\n"
                            "    classDef big fill:#ffcc00,stroke:#333\n"
                            "    classDef default fill:#eeeeee\n"
                            "    cssClass \"D,Barn\" big\n"
                            "    style Goose fill:rgb(1,2,3),stroke-width:4px\n"
                            "    link D \"https://example.com/duck\"\n"
                            "    click Goose href \"https://example.com\" \"tip\" _blank\n");
    DiagramModel l_Model;
    QStringList l_Remarks;
    QVERIFY(ClassMermaidImporter().fromMermaid(l_Mermaid, l_Model, l_Remarks));
    QCOMPARE(l_Remarks, QStringList());
    // Also once it has been saved
    DiagramModel l_Saved;
    l_Saved.fromJson(l_Model.toJson());
    QCOMPARE(ClassMermaidExporter().toMermaid(l_Saved).split('\n'), l_Mermaid.split('\n'));
}
