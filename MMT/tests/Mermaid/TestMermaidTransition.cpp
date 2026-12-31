#include <TestMermaidTransition.h>

#include <Mermaid/MermaidTransition.h>
#include <Model/TransitionModel.h>

QTEST_APPLESS_MAIN(TestMermaidTransition)

void TestMermaidTransition::labels_data()
{
    QTest::addColumn<QString>("label");
    QTest::addColumn<QString>("event");
    QTest::addColumn<QString>("guard");
    QTest::addColumn<QString>("action");
    QTest::newRow("nothing") << "" << "" << "" << "";
    QTest::newRow("event") << "go" << "go" << "" << "";
    QTest::newRow("all") << "[x < 3]go/run()" << "go" << "x < 3" << "run()";
    QTest::newRow("UML") << "go [x < 3] / run()" << "go" << "x < 3" << "run()";
    QTest::newRow("guard") << "[t[0]]" << "" << "t[0]" << "";
    QTest::newRow("action") << "/run()" << "" << "" << "run()";
    QTest::newRow("array") << "t[0]" << "t[0]" << "" << "";
    QTest::newRow("bracket without end") << "[go" << "[go" << "" << "";
    QTest::newRow("slash into the action") << "go/a/b" << "go" << "" << "a/b";
}
void TestMermaidTransition::labels()
{
    QFETCH(QString, label);
    TransitionModel l_Transition;
    MermaidTransition::fromMermaid(label, l_Transition);
    QTEST(l_Transition.m_Event, "event");
    QTEST(l_Transition.m_Guard, "guard");
    QTEST(l_Transition.m_Action, "action");
    QCOMPARE(MermaidTransition::toMermaid(l_Transition), label);
}

void TestMermaidTransition::changedLabel()
{
    // The kept one does not mean the same any more
    TransitionModel l_Transition;
    MermaidTransition::fromMermaid("go [x] / run()", l_Transition);
    l_Transition.m_Event = "stop";
    QCOMPARE(MermaidTransition::toMermaid(l_Transition), QString("[x]stop/run()"));

    TransitionModel l_New;
    l_New.m_Event = "go";
    l_New.m_Guard = "";
    l_New.m_Action = "";
    QCOMPARE(MermaidTransition::toMermaid(l_New), QString("go"));
}
