#include <TestStateMermaidExporter.h>

#include <Mermaid/StateMermaidExporter.h>
#include <Mermaid/MermaidData.h>
#include <Model/ChoiceModel.h>
#include <Model/EntryStateModel.h>
#include <Model/ItemTypes.h>
#include <Model/NoteModel.h>
#include <Model/RectangleModel.h>
#include <Model/StateModel.h>
#include <Model/TransitionModel.h>

QTEST_APPLESS_MAIN(TestStateMermaidExporter)

static std::shared_ptr<StateModel> addState(DiagramModel& p_rModel, const QString& p_Name)
{
    std::shared_ptr<StateModel> l_Ret = std::make_shared<StateModel>();
    l_Ret->m_Name = p_Name;
    p_rModel.add(ItemTypes::STATE, l_Ret);
    return l_Ret;
}
static QUuid addInitial(DiagramModel& p_rModel)
{
    std::shared_ptr<CircleStateModel> l_Initial = std::make_shared<CircleStateModel>();
    p_rModel.add(ItemTypes::INITIAL_STATE, l_Initial);
    return l_Initial->m_ID;
}
static std::shared_ptr<TransitionModel> addTransition(DiagramModel& p_rModel, const QUuid& p_From, const QUuid& p_To)
{
    std::shared_ptr<TransitionModel> l_Ret = std::make_shared<TransitionModel>();
    l_Ret->m_From.m_ItemID = p_From;
    l_Ret->m_To.m_ItemID = p_To;
    // The default texts of a new transition do not matter here
    l_Ret->m_Event = "";
    l_Ret->m_Guard = "";
    l_Ret->m_Action = "";
    p_rModel.add(ItemTypes::TRANSITION, l_Ret);
    return l_Ret;
}
static QString toMermaid(const DiagramModel& p_Model)
{
    return StateMermaidExporter().toMermaid(p_Model);
}

void TestStateMermaidExporter::empty()
{
    QCOMPARE(toMermaid(DiagramModel()), QString("stateDiagram-v2\n"));
}

void TestStateMermaidExporter::states()
{
    DiagramModel l_Model;
    std::shared_ptr<StateModel> l_Running = addState(l_Model, "Running fast");
    l_Running->m_EntryAction = "start()";
    l_Running->m_ExitAction = "stop()";
    l_Running->m_Stereotype = "<<busy>>";
    l_Running->m_Color = "pink";
    addState(l_Model, "");

    QCOMPARE(toMermaid(l_Model), QString("stateDiagram-v2\n"
                                         "    state \"#60;#60;busy#62;#62;<br/>Running fast<br/>-#62; start()<br/>#60;- stop()\" as Running_fast\n"
                                         "    state \"State_1\" as State_1\n"
                                         "    style Running_fast fill:pink,color:black\n"));
}

void TestStateMermaidExporter::contained()
{
    DiagramModel l_Model;
    std::shared_ptr<StateModel> l_On = addState(l_Model, "On");
    std::shared_ptr<StateModel> l_Slow = addState(l_On->m_Contained, "Slow");
    std::shared_ptr<StateModel> l_Fast = addState(l_On->m_Contained, "Fast");
    addTransition(l_Model, addInitial(l_On->m_Contained), l_Slow->m_ID);
    addTransition(l_Model, l_Slow->m_ID, l_Fast->m_ID);

    QCOMPARE(toMermaid(l_Model), QString("stateDiagram-v2\n"
                                         "    state \"On\" as On {\n"
                                         "        state \"Slow\" as Slow\n"
                                         "        state \"Fast\" as Fast\n"
                                         "        [*] --> Slow\n"
                                         "        Slow --> Fast\n"
                                         "    }\n"));
}

void TestStateMermaidExporter::choicesAndEntries()
{
    DiagramModel l_Model;
    std::shared_ptr<ChoiceModel> l_Choice = std::make_shared<ChoiceModel>();
    l_Choice->m_Name = "is ready?";
    l_Model.add(ItemTypes::CHOICE, l_Choice);
    std::shared_ptr<EntryStateModel> l_Entry = std::make_shared<EntryStateModel>();
    l_Entry->m_Name = "from menu";
    l_Model.add(ItemTypes::ENTRY_STATE, l_Entry);
    std::shared_ptr<EntryStateModel> l_Unnamed = std::make_shared<EntryStateModel>();
    l_Unnamed->m_Name = "";
    l_Model.add(ItemTypes::ENTRY_STATE, l_Unnamed);
    addTransition(l_Model, l_Entry->m_ID, l_Choice->m_ID);

    QCOMPARE(toMermaid(l_Model), QString("stateDiagram-v2\n"
                                         "    state is_ready_ <<choice>>\n"
                                         "    state \"from menu\" as from_menu\n"
                                         "    state \"Entry\" as Entry\n"
                                         "    from_menu --> is_ready_\n"));
}

void TestStateMermaidExporter::initialState()
{
    // The one of the diagram may go anywhere
    DiagramModel l_Model;
    std::shared_ptr<StateModel> l_On = addState(l_Model, "On");
    addTransition(l_Model, addInitial(l_Model), l_On->m_ID);

    QCOMPARE(toMermaid(l_Model), QString("stateDiagram-v2\n    state \"On\" as On\n    [*] --> On\n"));
}

void TestStateMermaidExporter::initialStateWithoutEquivalent_data()
{
    QTest::addColumn<QString>("situation");
    QTest::newRow("alone") << "alone";
    QTest::newRow("target") << "target";
    QTest::newRow("leaves its container") << "leaves";
}
void TestStateMermaidExporter::initialStateWithoutEquivalent()
{
    QFETCH(QString, situation);
    DiagramModel l_Model;
    std::shared_ptr<StateModel> l_On = addState(l_Model, "On");
    std::shared_ptr<StateModel> l_Slow = addState(l_On->m_Contained, "Slow");
    const QUuid l_Initial = addInitial(l_On->m_Contained);
    if( "target" == situation )
    {
        addTransition(l_Model, l_Initial, l_Slow->m_ID);
        addTransition(l_Model, l_Slow->m_ID, l_Initial);
    }
    else if( "leaves" == situation )
    {
        addTransition(l_Model, l_Initial, l_On->m_ID);
    }

    const QString l_Mermaid = toMermaid(l_Model);
    QVERIFY(l_Mermaid.contains("        state \"Initial\" as Initial\n"));
    QVERIFY(!l_Mermaid.contains("[*]"));
    QCOMPARE(l_Mermaid.contains("        Slow --> Initial\n"), "target" == situation);
    QCOMPARE(l_Mermaid.contains("    }\n    Initial --> On\n"), "leaves" == situation);
}

void TestStateMermaidExporter::transitionLabel_data()
{
    QTest::addColumn<QString>("event");
    QTest::addColumn<QString>("guard");
    QTest::addColumn<QString>("action");
    QTest::addColumn<QString>("label");
    QTest::newRow("nothing") << "" << "" << "" << "";
    QTest::newRow("event") << "go" << "" << "" << " : go";
    QTest::newRow("guard") << "" << "x < 3" << "" << " : [x #60; 3]";
    QTest::newRow("everything") << "go" << "x" << "Car::start();" << " : [x]go/Car#58;#58;start()#59;";
}
void TestStateMermaidExporter::transitionLabel()
{
    QFETCH(QString, event);
    QFETCH(QString, guard);
    QFETCH(QString, action);
    QFETCH(QString, label);
    DiagramModel l_Model;
    std::shared_ptr<StateModel> l_On = addState(l_Model, "On");
    std::shared_ptr<TransitionModel> l_Transition = addTransition(l_Model, l_On->m_ID, l_On->m_ID);
    l_Transition->m_Event = event;
    l_Transition->m_Guard = guard;
    l_Transition->m_Action = action;

    QCOMPARE(toMermaid(l_Model), "stateDiagram-v2\n    state \"On\" as On\n    On --> On" + label + "\n");
}

void TestStateMermaidExporter::transitionsBetweenContainers()
{
    // Written in the diagram: naming a state into another one would move it there
    DiagramModel l_Model;
    std::shared_ptr<StateModel> l_On = addState(l_Model, "On");
    std::shared_ptr<StateModel> l_Slow = addState(l_On->m_Contained, "Slow");
    std::shared_ptr<StateModel> l_First = addState(l_Slow->m_Contained, "First");
    std::shared_ptr<StateModel> l_Off = addState(l_Model, "Off");
    addTransition(l_Model, l_First->m_ID, l_Off->m_ID);
    addTransition(l_Model, l_On->m_ID, l_First->m_ID);

    QCOMPARE(toMermaid(l_Model), QString("stateDiagram-v2\n"
                                         "    state \"On\" as On {\n"
                                         "        state \"Slow\" as Slow {\n"
                                         "            state \"First\" as First\n"
                                         "        }\n"
                                         "    }\n"
                                         "    state \"Off\" as Off\n"
                                         "    First --> Off\n"
                                         "    On --> First\n"));
}

void TestStateMermaidExporter::unknownEnds()
{
    DiagramModel l_Model;
    std::shared_ptr<StateModel> l_On = addState(l_Model, "On");
    addTransition(l_Model, l_On->m_ID, QUuid::createUuid());
    addTransition(l_Model, QUuid::createUuid(), l_On->m_ID);

    QCOMPARE(toMermaid(l_Model), QString("stateDiagram-v2\n    state \"On\" as On\n"));
}

template <class MODEL> static std::shared_ptr<MODEL> addItem(DiagramModel& p_rModel, const QString& p_Type)
{
    std::shared_ptr<MODEL> l_Ret = std::make_shared<MODEL>();
    p_rModel.add(p_Type, l_Ret);
    return l_Ret;
}

void TestStateMermaidExporter::texts()
{
    DiagramModel l_Model;
    std::shared_ptr<StateModel> l_Idle = addState(l_Model, "Idle");
    l_Idle->m_Description << "waits: a lot" << "" << "again";
    // Could be taken for the name
    std::shared_ptr<StateModel> l_Kept = addState(l_Model, "Running");
    l_Kept->m_Stereotype = "busy";
    l_Kept->m_Mermaid.insert(MermaidItemData::IDENTIFIER, "R");
    addState(l_Model, "Slow")->m_Stereotype = "busy";

    QCOMPARE(toMermaid(l_Model), QString("stateDiagram-v2\n"
                                         "    state \"Idle\" as Idle\n"
                                         "    Idle : waits#58; a lot\n"
                                         "    Idle : again\n"
                                         "    state \"#60;#60;busy#62;#62;<br/>Running\" as R\n"
                                         "    state \"busy<br/>Slow\" as Slow\n"));
}

void TestStateMermaidExporter::finalState_data()
{
    QTest::addColumn<QString>("situation");
    QTest::newRow("target") << "target";
    QTest::newRow("alone") << "alone";
    QTest::newRow("origin") << "origin";
    QTest::newRow("from another container") << "container";
    QTest::newRow("note") << "note";
}
void TestStateMermaidExporter::finalState()
{
    QFETCH(QString, situation);
    DiagramModel l_Model;
    std::shared_ptr<StateModel> l_On = addState(l_Model, "On");
    std::shared_ptr<StateModel> l_Slow = addState(l_On->m_Contained, "Slow");
    const QUuid l_Final = addItem<CircleStateModel>(l_On->m_Contained, ItemTypes::FINAL_STATE)->m_ID;
    if( "alone" != situation )
    {
        addTransition(l_Model, ("container" == situation) ? l_On->m_ID : l_Slow->m_ID, l_Final);
    }
    if( "origin" == situation )
    {
        addTransition(l_Model, l_Final, l_Slow->m_ID);
    }
    if( "note" == situation )
    {
        std::shared_ptr<ConnectorModel> l_Link = addItem<ConnectorModel>(l_Model, ItemTypes::NOTE_LINK);
        l_Link->m_From.m_ItemID = addItem<NoteModel>(l_Model, ItemTypes::NOTE)->m_ID;
        l_Link->m_To.m_ItemID = l_Final;
    }

    const QString l_Mermaid = toMermaid(l_Model);
    QCOMPARE(l_Mermaid.contains("        Slow --> [*]\n"), "target" == situation);
    QCOMPARE(l_Mermaid.contains("        state \"Final\" as Final\n"), "target" != situation);
}

void TestStateMermaidExporter::forksAndJoins()
{
    DiagramModel l_Model;
    const QUuid l_Fork = addItem<RectangleModel>(l_Model, ItemTypes::FORK)->m_ID;
    const QUuid l_Join = addItem<RectangleModel>(l_Model, ItemTypes::JOIN)->m_ID;
    addItem<RectangleModel>(l_Model, ItemTypes::FORK);
    addTransition(l_Model, l_Fork, l_Join);
    QCOMPARE(toMermaid(l_Model), QString("stateDiagram-v2\n"
                                         "    state Fork_1 <<fork>>\n"
                                         "    state Fork_1_2 <<fork>>\n"
                                         "    state Join_1 <<join>>\n"
                                         "    Fork_1 --> Join_1\n"));
}

void TestStateMermaidExporter::regions()
{
    DiagramModel l_Model;
    std::shared_ptr<StateModel> l_On = addState(l_Model, "On");
    l_On->m_Mermaid.insert(MermaidItemData::DIRECTION, "direction LR");
    addState(l_On->m_Contained, "Direct");
    std::shared_ptr<BoxModel> l_First = addItem<BoxModel>(l_On->m_Contained, ItemTypes::REGION);
    addTransition(l_Model, addInitial(l_First->m_Contained), addState(l_First->m_Contained, "A")->m_ID);
    addItem<BoxModel>(l_On->m_Contained, ItemTypes::REGION);
    std::shared_ptr<BoxModel> l_Last = addItem<BoxModel>(l_On->m_Contained, ItemTypes::REGION);
    addTransition(l_Model, addInitial(l_Last->m_Contained), addState(l_Last->m_Contained, "B")->m_ID);
    // The diagram can't have any
    addState(addItem<BoxModel>(l_Model, ItemTypes::REGION)->m_Contained, "C");
    addState(addItem<BoxModel>(l_Model, ItemTypes::REGION)->m_Contained, "D");

    QCOMPARE(toMermaid(l_Model), QString("stateDiagram-v2\n"
                                         "    state \"On\" as On {\n"
                                         "        direction LR\n"
                                         "        state \"Direct\" as Direct\n"
                                         "        --\n"
                                         "        state \"A\" as A\n"
                                         "        [*] --> A\n"
                                         "        --\n"
                                         "        state \"B\" as B\n"
                                         "        [*] --> B\n"
                                         "    }\n"
                                         "    state \"C\" as C\n"
                                         "    state \"D\" as D\n"));
}

void TestStateMermaidExporter::notes()
{
    DiagramModel l_Model;
    std::shared_ptr<StateModel> l_On = addState(l_Model, "On");
    std::shared_ptr<StateModel> l_Slow = addState(l_On->m_Contained, "Slow");
    std::shared_ptr<NoteModel> l_Note = addItem<NoteModel>(l_Model, ItemTypes::NOTE);
    l_Note->m_Text = "one\n\n<two>";
    l_Note->m_Mermaid.insert(MermaidItemData::SIDE, "left");
    std::shared_ptr<ConnectorModel> l_Link = addItem<ConnectorModel>(l_Model, ItemTypes::NOTE_LINK);
    l_Link->m_From.m_ItemID = l_Note->m_ID;
    l_Link->m_To.m_ItemID = l_Slow->m_ID;
    addItem<NoteModel>(l_On->m_Contained, ItemTypes::NOTE)->m_Text = "free";

    QCOMPARE(toMermaid(l_Model), QString("stateDiagram-v2\n"
                                         "    state \"On\" as On {\n"
                                         "        state \"Slow\" as Slow\n"
                                         "        note \"free\" as FreeNote_1\n"
                                         "        note left of Slow\n"
                                         "            one\n"
                                         "            #60;two#62;\n"
                                         "        end note\n"
                                         "    }\n"));
}
