#include <TestStateMermaidImporter.h>

#include <Mermaid/StateMermaidExporter.h>
#include <Mermaid/StateMermaidImporter.h>
#include <Model/ChoiceModel.h>
#include <Model/ItemTypes.h>
#include <Model/StateModel.h>
#include <Model/TransitionModel.h>

QTEST_APPLESS_MAIN(TestStateMermaidImporter)

struct Imported
{
    Imported(const QString& p_Lines)
    {
        m_isRead = StateMermaidImporter().fromMermaid("stateDiagram-v2\n" + p_Lines, m_Model, m_Remarks);
        this->readItems(m_Model, "");
    }
    // Items are named Container/Name
    void readItems(const DiagramModel& p_Model, const QString& p_Container)
    {
        for( const DiagramModel::Item& i_item: p_Model.getItems(ItemTypes::INITIAL_STATE) )
        {
            m_Names.insert(i_item->m_ID, p_Container + "initial");
        }
        for( const DiagramModel::Item& i_item: p_Model.getItems(ItemTypes::CHOICE) )
        {
            m_Names.insert(i_item->m_ID, p_Container + "<" + dynamic_cast<const ChoiceModel&>(*i_item).m_Name + ">");
        }
        for( const DiagramModel::Item& i_item: p_Model.getItems(ItemTypes::STATE) )
        {
            std::shared_ptr<StateModel> l_State = std::dynamic_pointer_cast<StateModel>(i_item);
            m_States.append(l_State);
            m_Names.insert(i_item->m_ID, p_Container + l_State->m_Name);
            this->readItems(l_State->m_Contained, p_Container + l_State->m_Name + "/");
        }
    }
    QStringList names() const
    {
        QStringList l_Ret = m_Names.values();
        l_Ret.sort();
        return l_Ret;
    }
    QStringList transitions() const
    {
        QStringList l_Ret;
        for( const DiagramModel::Item& i_item: m_Model.getItems(ItemTypes::TRANSITION) )
        {
            const TransitionModel& l_Transition = dynamic_cast<const TransitionModel&>(*i_item);
            l_Ret.append(m_Names.value(l_Transition.m_From.m_ItemID, "?") + "->" + m_Names.value(l_Transition.m_To.m_ItemID, "?"));
        }
        return l_Ret;
    }

    bool m_isRead = false;
    DiagramModel m_Model;
    QStringList m_Remarks;
    QList<std::shared_ptr<StateModel>> m_States;
    QMap<QUuid, QString> m_Names;
};

void TestStateMermaidImporter::otherType()
{
    DiagramModel l_Model;
    QStringList l_Remarks;
    QVERIFY(!StateMermaidImporter().fromMermaid("classDiagram\nclass A", l_Model, l_Remarks));
    QVERIFY(StateMermaidImporter().fromMermaid("stateDiagram\nA", l_Model, l_Remarks));
    QVERIFY(!l_Model.isEmpty());
}

void TestStateMermaidImporter::items_data()
{
    QTest::addColumn<QString>("lines");
    QTest::addColumn<QStringList>("names");
    QTest::newRow("none") << "" << QStringList();
    QTest::newRow("identifier") << "A" << QStringList("A");
    QTest::newRow("keyword") << "state A" << QStringList("A");
    QTest::newRow("name") << "state \"My state\" as A" << QStringList("My state");
    QTest::newRow("name after") << "A : My state" << QStringList("My state");
    QTest::newRow("identifier with a dash") << "my-state --> A" << (QStringList() << "A" << "my-state");
    QTest::newRow("choice") << "state C <<choice>>" << QStringList("<C>");
    QTest::newRow("choice, brackets") << "state C [[choice]]" << QStringList("<C>");
    QTest::newRow("initial") << "[*] --> A" << (QStringList() << "A" << "initial");
    QTest::newRow("only one initial") << "[*] --> A\n[*] --> B" << (QStringList() << "A" << "B" << "initial");
    QTest::newRow("block") << "state A {\n[*] --> B\nstate C {\nD\n}\n}\nE"
                           << (QStringList() << "A" << "A/B" << "A/C" << "A/C/D" << "A/initial" << "E");
    QTest::newRow("known before the block") << "B --> A\nstate A {\nC --> B\n}" << (QStringList() << "A" << "A/B" << "A/C");
    QTest::newRow("container named into itself") << "state A {\nB --> A\n}" << (QStringList() << "A" << "A/B");
    QTest::newRow("block without end") << "state A {\nB" << (QStringList() << "A" << "A/B");
}
void TestStateMermaidImporter::items()
{
    QFETCH(QString, lines);
    QFETCH(QStringList, names);
    const Imported l_Imported(lines);
    QVERIFY(l_Imported.m_isRead);
    QCOMPARE(l_Imported.names(), names);
    QCOMPARE(l_Imported.m_Remarks, QStringList());
}

void TestStateMermaidImporter::description_data()
{
    QTest::addColumn<QString>("lines");
    QTest::addColumn<QString>("name");
    QTest::addColumn<QString>("stereotype");
    QTest::addColumn<QString>("entry");
    QTest::addColumn<QString>("exit");
    QTest::newRow("everything") << "state \"#60;#60;busy#62;#62;<br/>Running<br/>-#62; start()<br/>#60;- stop()\" as Running"
                                << "Running" << "<<busy>>" << "start()" << "stop()";
    QTest::newRow("only entry") << "state \"Running<br/>-#62; start()\" as Running" << "Running" << "" << "start()" << "";
    QTest::newRow("stereotype without brackets") << "state \"busy<br/>Running fast\" as Running_fast" << "Running fast" << "busy" << "" << "";
    QTest::newRow("several lines") << "A : first\nA : second" << "first second" << "" << "" << "";
    QTest::newRow("only an arrow") << "state \"-#62; go\" as A" << "-> go" << "" << "" << "";
}
void TestStateMermaidImporter::description()
{
    QFETCH(QString, lines);
    const Imported l_Imported(lines);
    QCOMPARE(int(l_Imported.m_States.count()), 1);
    QTEST(l_Imported.m_States[0]->m_Name, "name");
    QTEST(l_Imported.m_States[0]->m_Stereotype, "stereotype");
    QTEST(l_Imported.m_States[0]->m_EntryAction, "entry");
    QTEST(l_Imported.m_States[0]->m_ExitAction, "exit");
}

void TestStateMermaidImporter::label_data()
{
    QTest::addColumn<QString>("label");
    QTest::addColumn<QString>("event");
    QTest::addColumn<QString>("guard");
    QTest::addColumn<QString>("action");
    QTest::newRow("nothing") << "" << "" << "" << "";
    QTest::newRow("event") << " : go" << "go" << "" << "";
    QTest::newRow("all") << " : [x #60; 3]go/run()" << "go" << "x < 3" << "run()";
    QTest::newRow("UML") << " : go [x #60; 3] / run()" << "go" << "x < 3" << "run()";
    QTest::newRow("guard") << " : [t[0]]" << "" << "t[0]" << "";
    QTest::newRow("action") << " : /run()" << "" << "" << "run()";
    QTest::newRow("array") << " : t[0]" << "t[0]" << "" << "";
    QTest::newRow("bracket without end") << " : [go" << "[go" << "" << "";
    QTest::newRow("slash into the action") << " : go/a/b" << "go" << "" << "a/b";
}
void TestStateMermaidImporter::label()
{
    QFETCH(QString, label);
    const Imported l_Imported("A --> B" + label);
    QCOMPARE(l_Imported.transitions(), QStringList("A->B"));
    const TransitionModel& l_Transition = dynamic_cast<const TransitionModel&>(*l_Imported.m_Model.getItems(ItemTypes::TRANSITION)[0]);
    QTEST(l_Transition.m_Event, "event");
    QTEST(l_Transition.m_Guard, "guard");
    QTEST(l_Transition.m_Action, "action");
    QCOMPARE(l_Transition.m_From.m_ItemType, QString(ConnectableTypes::STATE));
}

void TestStateMermaidImporter::transitions()
{
    const Imported l_Imported("state C <<choice>>\n[*] --> A\nA-->C\nC --> A\nA --> A\nstate On {\n[*] --> B\n}\nB --> A");
    QCOMPARE(l_Imported.transitions(), QStringList() << "initial->A" << "A-><C>" << "<C>->A" << "A->A" << "On/initial->On/B" << "On/B->A");
    const TransitionModel& l_Transition = dynamic_cast<const TransitionModel&>(*l_Imported.m_Model.getItems(ItemTypes::TRANSITION)[0]);
    QCOMPARE(l_Transition.m_From.m_ItemType, QString(ConnectableTypes::INITIAL_STATE));
}

void TestStateMermaidImporter::remarks_data()
{
    QTest::addColumn<QString>("line");
    QTest::addColumn<QString>("remark");
    QTest::addColumn<QStringList>("names");
    QTest::newRow("final") << "A --> [*]" << "has a final state, which is imported as a state" << (QStringList() << "A" << "Final");
    QTest::newRow("fork") << "state F <<fork>>" << "imported as a state" << QStringList("F");
    QTest::newRow("direction") << "direction LR" << "ignored" << QStringList();
    QTest::newRow("note") << "note left of A : text" << "ignored" << QStringList();
    QTest::newRow("concurrency") << "--" << "ignored" << QStringList();
    QTest::newRow("end without block") << "}" << "ignored" << QStringList();
}
void TestStateMermaidImporter::remarks()
{
    QFETCH(QString, line);
    QFETCH(QString, remark);
    QFETCH(QStringList, names);
    const Imported l_Imported(line);
    QCOMPARE(l_Imported.m_Remarks, QStringList("Line 2 " + remark + ": " + line));
    QCOMPARE(l_Imported.names(), names);
}

void TestStateMermaidImporter::fork()
{
    const Imported l_Imported("state F <<fork>>");
    QCOMPARE(l_Imported.m_States[0]->m_Stereotype, QString("<<fork>>"));
}

void TestStateMermaidImporter::noteOnSeveralLines()
{
    const Imported l_Imported("note right of A\nB --> C\nend note\nA");
    QCOMPARE(l_Imported.names(), QStringList("A"));
    QCOMPARE(l_Imported.m_Remarks, QStringList("Line 2 ignored: note right of A"));
}

void TestStateMermaidImporter::colors()
{
    const Imported l_Imported("A\nB:::mine\nC\nD\nstyle A fill:#f96\nclassDef mine fill:pink\nclass C,D mine");
    QStringList l_Colors;
    for( const std::shared_ptr<StateModel>& i_state: l_Imported.m_States )
    {
        l_Colors.append(i_state->m_Color);
    }
    QCOMPARE(l_Colors, QStringList() << "#f96" << "pink" << "pink" << "pink");
    QCOMPARE(l_Imported.m_Remarks, QStringList());
}

void TestStateMermaidImporter::roundTrip()
{
    const Imported l_Imported("state \"#60;#60;busy#62;#62;<br/>Running: #quot;fast#quot;<br/>-#62; start()<br/>#60;- stop()\" as R {\n"
                              "[*] --> Slow\nSlow --> Fast : [x #60; 3]accelerate/go()\nFast --> Slow\n}\n"
                              "state C <<choice>>\n[*] --> C\nC --> R : [ok]\nC --> Off : [else]\nFast --> Off\nOff --> Off : tick\n"
                              "style R fill:pink\nstyle Off fill:#ff9966");
    const QString l_Exported = StateMermaidExporter().toMermaid(l_Imported.m_Model);

    DiagramModel l_Model;
    QStringList l_Remarks;
    QVERIFY(StateMermaidImporter().fromMermaid(l_Exported, l_Model, l_Remarks));
    QCOMPARE(l_Remarks, QStringList());
    QCOMPARE(StateMermaidExporter().toMermaid(l_Model), l_Exported);
}
