#include <TestStateGraphicsItem.h>

#include <CommonGraphics/ConfigWidget.h>
#include <ConfigurationContexts/StateConfiguration.h>
#include <GraphicsItems/StateGraphicsItem.h>

#include <tests/stubs/Engine/ConnectedItems.h>

QTEST_MAIN(TestStateGraphicsItem)

struct Fixture
{
    Fixture(): m_State(new StateGraphicsItem(QPoint(1000, 1000), 200, 200))
    {
        m_State->registerDiagramContainer(&m_Diagram);
        m_Diagram.addContainer(m_State);
    }
    // Every text displayed by the state
    QStringList texts() const
    {
        QStringList l_Ret;
        for( QGraphicsItem* i_child: m_State->childItems() )
        {
            QGraphicsTextItem* l_Text = dynamic_cast<QGraphicsTextItem*>(i_child);
            if( nullptr != l_Text )
            {
                l_Ret.append(l_Text->toPlainText());
            }
        }
        return l_Ret;
    }
    FakeDiagram<SMToolBoxScene> m_Diagram;
    StateGraphicsItem* m_State;
};

void TestStateGraphicsItem::init()
{
    Fixture f;
    QCOMPARE(f.m_State->getName(), QString("State"));
    QCOMPARE(f.m_State->getConnectableType(), QString("State"));
    QCOMPARE(f.m_State->getSelectableType(), QString("States"));
    QCOMPARE(f.m_State->getSerializableName(), QString("States"));
    QCOMPARE(f.texts(), QStringList() << "State" << "" << "" << "" << "");
}

void TestStateGraphicsItem::actions()
{
    Fixture f;
    f.m_State->setEntryAction("enter()");
    f.m_State->setExitAction("exit()");
    f.m_State->setStereotype("<<stereotype>>");
    QCOMPARE(f.m_State->getEntryAction(), QString("enter()"));
    QCOMPARE(f.m_State->getExitAction(), QString("exit()"));
    QCOMPARE(f.m_State->getStereotype(), QString("<<stereotype>>"));
    QCOMPARE(f.texts(), QStringList() << "State" << "-> enter()" << "<- exit()" << "<<stereotype>>" << "");

    // No arrow without action
    f.m_State->setEntryAction("");
    f.m_State->setExitAction("");
    QCOMPARE(f.texts(), QStringList() << "State" << "" << "" << "<<stereotype>>" << "");
}

void TestStateGraphicsItem::selection()
{
    Fixture f;
    StateConfiguration& l_Config = f.m_State->getConfig<StateConfiguration>();
    QWidget& l_ConfigWidget = ConfigWidget::getInstance();

    // Resizing does not need any configuration
    f.m_State->select(QPoint(910, 1000));
    QVERIFY(f.m_State->isSelected());
    QVERIFY(!l_ConfigWidget.isAncestorOf(&l_Config));
    f.m_State->unselect();

    f.m_State->select(QPoint(1000, 1000));
    QVERIFY(l_ConfigWidget.isAncestorOf(&l_Config));
    QCOMPARE(l_Config.getName(), QString("State"));
    f.m_State->unselect();
    QVERIFY(!f.m_State->isSelected());

    f.m_State->select();
    QVERIFY(f.m_State->isFullySelected());
    findButton(l_Config, "Cancel")->click();
    QCOMPARE(f.m_Diagram.m_changedCount, 0U);
}

void TestStateGraphicsItem::configuration()
{
    Fixture f;
    StateConfiguration& l_Config = f.m_State->getConfig<StateConfiguration>();
    f.m_State->select();

    l_Config.setName("Renamed");
    l_Config.setEntryAction("enter()");
    l_Config.setExitAction("exit()");
    l_Config.setStereotype("<<stereotype>>");
    l_Config.setDescription(QStringList() << "one" << "two");
    l_Config.setColor("red");
    findButton(l_Config, "OK")->click();

    QCOMPARE(f.m_State->getName(), QString("Renamed"));
    QCOMPARE(f.m_State->getEntryAction(), QString("enter()"));
    QCOMPARE(f.m_State->getExitAction(), QString("exit()"));
    QCOMPARE(f.m_State->getStereotype(), QString("<<stereotype>>"));
    QCOMPARE(f.m_State->getColor(), l_Config.getColor());
    QCOMPARE(f.m_State->getDescription(), QStringList() << "one" << "two");
    QCOMPARE(f.m_Diagram.m_changedCount, 1U);
}

void TestStateGraphicsItem::search()
{
    Fixture f;
    f.m_State->setEntryAction("enter()");
    f.m_State->setExitAction("exit()");
    f.m_State->setStereotype("<<stereotype>>");

    QCOMPARE(f.m_State->getSearchFields(), QStringList() << "Name" << "EntryAction" << "ExitAction" << "Stereotype" << "Description");
    QCOMPARE(f.m_State->getDataFromField("Name"), QString("State"));
    QCOMPARE(f.m_State->getDataFromField("EntryAction"), QString("enter()"));
    QCOMPARE(f.m_State->getDataFromField("ExitAction"), QString("exit()"));
    QCOMPARE(f.m_State->getDataFromField("Unknown"), QString());
    QCOMPARE(f.m_State->getDataFromField("Stereotype"), QString("<<stereotype>>"));
}

void TestStateGraphicsItem::json()
{
    Fixture f;
    f.m_State->setName("Saved");
    f.m_State->setEntryAction("enter()");
    f.m_State->setExitAction("exit()");
    f.m_State->setStereotype("<<stereotype>>");
    const QJsonObject l_Json = f.m_State->toJson();

    StateGraphicsItem l_Created(l_Json);
    StateGraphicsItem l_Loaded(QPoint(0, 0));
    l_Loaded.fromJson(l_Json);
    for( const StateGraphicsItem* i_state: {&l_Created, &l_Loaded} )
    {
        QCOMPARE(i_state->toJson(), l_Json);
        QCOMPARE(i_state->getEntryAction(), QString("enter()"));
    }
}

void TestStateGraphicsItem::description()
{
    Fixture f;
    f.m_State->setDescription(QStringList() << "one" << "two");
    QCOMPARE(f.m_State->getDescription(), QStringList() << "one" << "two");
    QVERIFY(f.texts().contains("one\ntwo"));
    QVERIFY(f.m_State->getDataFromField("Description").contains("two"));

    StateGraphicsItem l_Loaded(f.m_State->toJson());
    QCOMPARE(l_Loaded.getDescription(), QStringList() << "one" << "two");
    f.m_State->setDescription(QStringList());
    QVERIFY(!f.texts().contains("one\ntwo"));
}
