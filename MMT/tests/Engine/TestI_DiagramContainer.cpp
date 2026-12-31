#include <TestI_DiagramContainer.h>

#include <QApplication>
#include <QClipboard>
#include <QGraphicsSceneMouseEvent>
#include <QTemporaryDir>

#include <CommonGraphics/ConfigWidget.h>
#include <Engine/MeMoToLoader.h>
#include <GraphicsItems/ChoiceGraphicsItem.h>
#include <GraphicsItems/StateGraphicsItem.h>
#include <GraphicsItems/TransitionGraphicsItem.h>
#include <Mermaid/StateMermaidImporter.h>
#include <Model/ItemTypes.h>
#include <ToolBoxScenes/SMToolBoxScene.h>

#include <tests/stubs/Engine/ConfigurationDisplayerStub.h>
#include <tests/stubs/Engine/FakeDiagram.h>
#include <tests/stubs/Engine/FakeItems.h>

QTEST_MAIN(TestI_DiagramContainer)

typedef FakeDiagram<SMToolBoxScene> Diagram;

// Two states and a choice, with a transition between the states:
//   Idle (1000, 1000) -> Running (2000, 1000)      C (3000, 1000)
struct Fixture
{
    Fixture():
        m_Idle(new StateGraphicsItem(QPoint(1000, 1000), 200, 200))
      , m_Running(new StateGraphicsItem(QPoint(2000, 1000), 200, 200))
      , m_Choice(new ChoiceGraphicsItem(QPoint(3000, 1000)))
    {
        m_Idle->setName("Idle");
        m_Running->setName("Running");
        m_Idle->registerDiagramContainer(&m_Diagram);
        m_Running->registerDiagramContainer(&m_Diagram);
        m_Choice->registerDiagramContainer(&m_Diagram);
        m_Diagram.addContainer(m_Idle);
        m_Diagram.addContainer(m_Running);
        m_Diagram.addConnectable(m_Choice);
        m_Transition = this->connect(m_Idle, QPoint(1100, 1000), m_Running, QPoint(1900, 1000));
        m_Transition->setEvent("start");
    }
    TransitionGraphicsItem* connect(const I_Connectable* p_From, const QPoint& p_FromPos,
                                    const I_Connectable* p_To, const QPoint& p_ToPos)
    {
        TransitionGraphicsItem* l_Ret = new TransitionGraphicsItem(p_From, p_To, p_FromPos, p_ToPos, &m_Diagram);
        l_Ret->registerDiagramContainer(&m_Diagram);
        m_Diagram.addConnector(l_Ret);
        return l_Ret;
    }
    void moveCursor(const QPointF& p_Pos)
    {
        QGraphicsSceneMouseEvent l_Event(QEvent::GraphicsSceneMouseMove);
        l_Event.setScenePos(p_Pos);
        m_Diagram.mouseMoveEvent(&l_Event);
    }
    void click(const QPointF& p_Pos, Qt::MouseButton p_Button)
    {
        QGraphicsSceneMouseEvent l_Event(QEvent::GraphicsSceneMousePress);
        l_Event.setScenePos(p_Pos);
        l_Event.setButtons(p_Button);
        m_Diagram.mousePressEvent(&l_Event);
    }
    int count() const { return m_Diagram.getAllSelectables(true).count(); }

    Diagram m_Diagram;
    StateGraphicsItem* m_Idle;
    StateGraphicsItem* m_Running;
    ChoiceGraphicsItem* m_Choice;
    TransitionGraphicsItem* m_Transition;
};

void TestI_DiagramContainer::init()
{
    // A selected item may remain in the configuration
    ConfigWidget::getInstance();
    ConfigWidget::close();
}

void TestI_DiagramContainer::tools()
{
    // The tools of the state machines
    Fixture f;
    f.m_Diagram.selectToolByID(10U);
    QCOMPARE(f.m_Diagram.getToolBox()->getCurrentToolID(), ushort(10));

    f.m_Diagram.selectNextTool();
    QCOMPARE(f.m_Diagram.getToolBox()->getCurrentToolID(), ushort(11));
    f.m_Diagram.selectNextTool();
    QCOMPARE(f.m_Diagram.getToolBox()->getCurrentToolID(), ushort(0));
    f.m_Diagram.selectPreviousTool();
    QCOMPARE(f.m_Diagram.getToolBox()->getCurrentToolID(), ushort(11));
    f.m_Diagram.selectPreviousTool();
    QCOMPARE(f.m_Diagram.getToolBox()->getCurrentToolID(), ushort(10));

    // Changing the tool resets everything in progress
    f.m_Idle->select();
    f.m_Diagram.setFromConnectable(f.m_Idle);
    f.m_Diagram.selectToolByID(0U);
    QVERIFY(!f.m_Idle->isSelected());
    QCOMPARE(f.m_Diagram.getFromConnectable(), static_cast<const I_Connectable*>(nullptr));
}

void TestI_DiagramContainer::mouse()
{
    Fixture f;
    f.moveCursor(QPointF(1234.5, 987.6));
    QCOMPARE(f.m_Diagram.getCurrentCursorPosition(), GridReferential::getPointOnGrid(QPoint(1234, 987)));

    // Current tool is the mouse
    f.click(QPointF(1000.4, 1000.4), Qt::LeftButton);
    QVERIFY(f.m_Idle->isFullySelected());
    f.click(QPointF(1000.4, 2000.4), Qt::MiddleButton);
    QCOMPARE(f.m_Idle->getPos(), QPoint(1000, 1000));
    f.click(QPointF(1000.4, 2000.4), Qt::RightButton);
    QCOMPARE(f.m_Idle->getPos(), QPoint(1000, 2000));
    QCOMPARE(f.m_Diagram.m_changedCount, 1U);
}

void TestI_DiagramContainer::content()
{
    Fixture f;
    QCOMPARE(f.count(), 4);
    QCOMPARE(f.m_Diagram.getAllConnectors(), QList<I_Connector*>() << f.m_Transition);
    QVERIFY(f.m_Diagram.isConnectableContainerAtPos(QPoint(0, 0)));
    for( I_Selectable* i_selectable: f.m_Diagram.getAllSelectables() )
    {
        QCOMPARE(i_selectable->scene(), static_cast<QGraphicsScene*>(&f.m_Diagram));
    }

    f.m_Diagram.addSelectable(new FakeSelectable(QPoint(5000, 5000)));
    QCOMPARE(int(f.m_Diagram.getPureSelectables().count()), 1);
    f.m_Diagram.deleteConnectorAt(0U);
    QVERIFY(f.m_Diagram.getAllConnectors().isEmpty());
}

void TestI_DiagramContainer::deleteSelected_data()
{
    QTest::addColumn<QPoint>("pos");
    QTest::addColumn<int>("remaining");

    QTest::newRow("nothing") << QPoint(8000, 8000) << 6;
    QTest::newRow("selectable") << QPoint(5000, 5000) << 5;
    QTest::newRow("connectable") << QPoint(3000, 1000) << 5;
    QTest::newRow("container and its connection") << QPoint(2000, 1000) << 4;
    // Its connection too
    QTest::newRow("container and its content") << QPoint(910, 1000) << 3;
    QTest::newRow("side of a container") << QPoint(870, 1000) << 6;
    QTest::newRow("content of a container") << QPoint(1000, 1000) << 5;
    QTest::newRow("connector") << QPoint(1700, 1000) << 5;
}
void TestI_DiagramContainer::deleteSelected()
{
    QFETCH(QPoint, pos);
    QFETCH(int, remaining);
    Fixture f;
    f.m_Diagram.addSelectable(new FakeSelectable(QPoint(5000, 5000)));
    f.m_Diagram.addConnectable(new FakeConnectable(QPoint(1000, 1000), 40));
    QCOMPARE(f.count(), 6);

    f.click(pos, Qt::LeftButton);
    f.m_Diagram.deletePressed();

    QCOMPARE(f.count(), remaining);
    QCOMPARE(f.m_Diagram.m_changedCount, (6 == remaining) ? 0U : 1U);
}

void TestI_DiagramContainer::deleteSeveral_data()
{
    QTest::addColumn<int>("kind");
    QTest::newRow("selectables") << 0;
    QTest::newRow("connectables") << 1;
    QTest::newRow("containers") << 2;
    QTest::newRow("connectors") << 3;
}
void TestI_DiagramContainer::deleteSeveral()
{
    QFETCH(int, kind);
    Diagram l_Diagram;
    FakeConnectable l_From(QPoint(8000, 8000));
    FakeConnectable l_To(QPoint(9000, 8000));
    for( int i_item = 0; i_item < 3; i_item++ )
    {
        const QPoint l_Pos(1000 + 1000*i_item, 1000);
        switch(kind)
        {
        case 0: l_Diagram.addSelectable(new FakeSelectable(l_Pos)); break;
        case 1: l_Diagram.addConnectable(new FakeConnectable(l_Pos)); break;
        case 2: l_Diagram.addContainer(new FakeContainer(l_Pos)); break;
        default:
            l_Diagram.addConnector(new TransitionGraphicsItem(&l_From, &l_To, QPoint(8100, 8000), QPoint(8900, 8000),
                                                              &l_Diagram));
            l_Diagram.getAllConnectors().last()->registerDiagramContainer(&l_Diagram);
            break;
        }
    }
    for( I_Selectable* i_selectable: l_Diagram.getAllSelectables() )
    {
        i_selectable->select();
    }

    l_Diagram.deletePressed();

    QCOMPARE(int(l_Diagram.getAllSelectables().count()), 0);
}

void TestI_DiagramContainer::deleteConnections()
{
    Fixture f;
    f.connect(f.m_Running, QPoint(2100, 1000), f.m_Choice, QPoint(2960, 1000));
    f.connect(f.m_Running, QPoint(2100, 1000), f.m_Idle, QPoint(900, 1000));
    f.connect(f.m_Choice, QPoint(3000, 960), f.m_Idle, QPoint(1000, 900));

    f.m_Diagram.deleteConnectableConnections(f.m_Running);

    QCOMPARE(int(f.m_Diagram.getAllConnectors().count()), 1);
    QCOMPARE(f.m_Diagram.getAllConnectors()[0]->getConnectFrom(), static_cast<const I_Connectable*>(f.m_Choice));
}

void TestI_DiagramContainer::deleteContainerConnections()
{
    // Those of its content too
    Fixture f;
    FakeConnectable* l_Child = new FakeConnectable(QPoint(1000, 1000), 40);
    f.m_Diagram.addConnectable(l_Child);
    f.m_Diagram.deleteConnectorAt(0U);
    f.connect(l_Child, QPoint(1020, 1000), f.m_Choice, QPoint(2960, 1000));
    f.connect(f.m_Choice, QPoint(2960, 1000), l_Child, QPoint(1020, 1000));

    f.m_Diagram.deleteConnectableConnections(f.m_Idle);

    QCOMPARE(int(f.m_Diagram.getAllConnectors().count()), 0);
}

void TestI_DiagramContainer::escape()
{
    Fixture f;
    f.m_Idle->select();
    f.m_Idle->selectForConnection(QPoint(1100, 1000), eConnectionPoint_From);
    f.m_Diagram.setFromConnectable(f.m_Idle);

    f.m_Diagram.escapePressed();

    QVERIFY(!f.m_Idle->isSelected());
    QCOMPARE(f.m_Diagram.getFromConnectable(), static_cast<const I_Connectable*>(nullptr));
    QCOMPARE(f.m_Idle->getSelectedConnectionPositionFrom(), QPoint(0, 0));
    // Nothing in progress
    f.m_Diagram.escapePressed();
}

void TestI_DiagramContainer::copyPaste()
{
    Fixture f;
    f.m_Idle->select();
    f.m_Running->select();
    f.m_Transition->select();
    f.m_Diagram.copyPressed();
    f.m_Diagram.unselectAll();

    f.moveCursor(QPointF(5000, 5000));
    f.m_Diagram.pastePressed();

    // Same layout, around the cursor
    QCOMPARE(f.count(), 7);
    I_Selectable* l_Idle = f.m_Diagram.getSelectable(QPoint(4500, 5000));
    I_Selectable* l_Running = f.m_Diagram.getSelectable(QPoint(5500, 5000));
    QVERIFY(nullptr != l_Idle);
    QVERIFY(nullptr != l_Running);
    QCOMPARE(l_Idle->getDataFromField("Name"), QString("Idle"));
    QVERIFY(l_Idle->getID() != f.m_Idle->getID());

    // Transition connects the copies
    TransitionGraphicsItem* l_Transition =
            static_cast<TransitionGraphicsItem*>(f.m_Diagram.getAllConnectors().last());
    QCOMPARE(l_Transition->getEvent(), QString("start"));
    QCOMPARE(l_Transition->getConnectFrom()->getID(), l_Idle->getID());
    QCOMPARE(l_Transition->getConnectTo()->getID(), l_Running->getID());
}

void TestI_DiagramContainer::copyPasteContainer()
{
    Fixture f;
    ChoiceGraphicsItem* l_Child = new ChoiceGraphicsItem(QPoint(1000, 1000));
    f.m_Diagram.addConnectable(l_Child);
    f.m_Idle->select();
    f.m_Diagram.copyPressed();

    f.moveCursor(QPointF(5000, 5000));
    f.m_Diagram.pastePressed();

    I_ContainersContainer* l_Copy = dynamic_cast<I_ContainersContainer*>(f.m_Diagram.getPureContainers().last());
    QCOMPARE(int(l_Copy->getPureConnectables().count()), 1);
    QCOMPARE(l_Copy->getPureConnectables()[0]->getPos(), QPoint(5000, 5000));
}

void TestI_DiagramContainer::pasteInvalid_data()
{
    QTest::addColumn<QString>("text");
    QTest::newRow("text") << "Not a diagram";
    QTest::newRow("no X") << "{\"SelectionCoordY\": 0, \"FakeDiagram\": {}}";
    QTest::newRow("no Y") << "{\"SelectionCoordX\": 0, \"FakeDiagram\": {}}";
    QTest::newRow("other diagram") << "{\"SelectionCoordX\": 0, \"SelectionCoordY\": 0, \"Other\": {}}";
}
void TestI_DiagramContainer::pasteInvalid()
{
    QFETCH(QString, text);
    Fixture f;
    QApplication::clipboard()->setText(text);

    f.m_Diagram.pastePressed();

    QCOMPARE(f.count(), 4);
    QCOMPARE(f.m_Diagram.m_changedCount, 0U);
}

void TestI_DiagramContainer::json()
{
    Fixture f;
    f.connect(f.m_Running, QPoint(1900, 1000), f.m_Idle, QPoint(1100, 1000));
    const QJsonObject l_Json = f.m_Diagram.toJson();
    QCOMPARE(l_Json["States"].toArray().count(), 2);
    QCOMPARE(l_Json["Choices"].toArray().count(), 1);
    QCOMPARE(l_Json["Transitions"].toArray().count(), 2);

    Diagram l_Loaded;
    l_Loaded.fromJson(l_Json);
    QCOMPARE(l_Loaded.toJson(), l_Json);
    // Loading is not a change
    QCOMPARE(l_Loaded.m_changedCount, 0U);
}

void TestI_DiagramContainer::jsonContainer()
{
    Fixture f;
    f.m_Diagram.addConnectable(new ChoiceGraphicsItem(QPoint(1060, 1000)));
    const QJsonObject l_Json = f.m_Diagram.toJson();

    Diagram l_Loaded;
    l_Loaded.fromJson(l_Json);

    const QJsonObject l_Before = l_Json["States"].toArray()[0].toObject();
    const QJsonObject l_After = l_Loaded.toJson()["States"].toArray()[0].toObject();
    QCOMPARE(l_After["Contained"], l_Before["Contained"]);
    QCOMPARE(l_After["Width"].toInt(), l_Before["Width"].toInt());
}

void TestI_DiagramContainer::contentModel()
{
    Fixture f;
    ChoiceGraphicsItem* l_Inside = new ChoiceGraphicsItem(QPoint(1060, 1000));
    f.m_Diagram.addConnectable(l_Inside);

    const DiagramModel l_Model = f.m_Diagram.getContentModel();
    QCOMPARE(l_Model.getTypes(), QStringList() << "Choices" << "States" << "Transitions");
    const QList<DiagramModel::Item> l_States = l_Model.getItems(ItemTypes::STATE);
    QCOMPARE(int(l_States.count()), 2);
    const StateModel* l_Idle = dynamic_cast<const StateModel*>(l_States[0].get());
    QVERIFY(nullptr != l_Idle);
    QCOMPARE(l_Idle->m_Name, QString("Idle"));

    // The content of a state is in its model
    const QList<DiagramModel::Item> l_Contained = l_Idle->m_Contained.getItems(ItemTypes::CHOICE);
    QCOMPARE(int(l_Contained.count()), 1);
    QCOMPARE(l_Contained[0]->m_ID, l_Inside->getID());

    // And follows it
    l_Inside->select();
    f.m_Diagram.deletePressed();
    f.m_Diagram.getContentModel();
    QVERIFY(l_Idle->m_Contained.isEmpty());
}

void TestI_DiagramContainer::addContent()
{
    // A diagram which has never been displayed
    std::shared_ptr<StateModel> l_From = std::make_shared<StateModel>();
    l_From->m_Name = "From";
    l_From->m_Position = QPoint(1000, 3000);
    l_From->m_Width = 400U;
    l_From->m_Height = 400U;
    std::shared_ptr<StateModel> l_Inside = std::make_shared<StateModel>();
    l_Inside->m_Position = QPoint(1000, 3000);
    l_Inside->m_Width = 100U;
    l_Inside->m_Height = 100U;
    l_From->m_Contained.add(ItemTypes::STATE, l_Inside);
    std::shared_ptr<ChoiceModel> l_To = std::make_shared<ChoiceModel>();
    l_To->m_Position = QPoint(3000, 3000);
    l_To->m_Width = 80U;
    l_To->m_Height = 80U;
    std::shared_ptr<TransitionModel> l_Transition = std::make_shared<TransitionModel>();
    l_Transition->m_Event = "go";
    l_Transition->m_From.m_ItemType = ConnectableTypes::STATE;
    l_Transition->m_From.m_ItemID = l_From->m_ID;
    l_Transition->m_From.m_Direction = eConnectionDirection_Right;
    l_Transition->m_To.m_ItemType = ConnectableTypes::CHOICE;
    l_Transition->m_To.m_ItemID = l_To->m_ID;
    l_Transition->m_To.m_Direction = eConnectionDirection_Left;
    DiagramModel l_Model;
    l_Model.add(ItemTypes::STATE, l_From);
    l_Model.add(ItemTypes::CHOICE, l_To);
    l_Model.add(ItemTypes::TRANSITION, l_Transition);

    Fixture f;
    f.m_Diagram.addContent(l_Model);

    // Added to the current content: two states, a choice and a transition
    QCOMPARE(int(f.m_Diagram.getPureContainers().count()), 3);
    QCOMPARE(int(f.m_Diagram.getPureConnectables().count()), 2);
    QCOMPARE(int(f.m_Diagram.getPureContainers()[2]->getPureContainers().count()), 1);
    const QList<I_Connector*> l_Connectors = f.m_Diagram.getAllConnectors();
    QCOMPARE(int(l_Connectors.count()), 2);
    QCOMPARE(l_Connectors[1]->getConnectFrom()->getID(), l_From->m_ID);
    QCOMPARE(l_Connectors[1]->getConnectTo()->getID(), l_To->m_ID);
    QCOMPARE(l_Connectors[1]->getDataFromField("Event"), QString("go"));

    // Not linked to the given model
    dynamic_cast<StateGraphicsItem*>(f.m_Diagram.getPureContainers()[2])->setName("Renamed");
    QCOMPARE(l_From->m_Name, QString("From"));
}

void TestI_DiagramContainer::undoRedoAreNotified()
{
    Diagram l_Diagram;
    l_Diagram.changed(nullptr);
    QCOMPARE(l_Diagram.m_changedCount, 1U);
    QCOMPARE(l_Diagram.m_restoredCount, 0U);

    l_Diagram.undo();
    l_Diagram.redo();
    QCOMPARE(l_Diagram.m_changedCount, 1U);
    QCOMPARE(l_Diagram.m_restoredCount, 2U);
}

void TestI_DiagramContainer::undoRedo()
{
    Diagram l_Diagram;
    l_Diagram.selectToolByID(1U);
    l_Diagram.getToolBox()->useTool(QPoint(1000, 1000), Qt::LeftButton);
    l_Diagram.getToolBox()->useTool(QPoint(3000, 1000), Qt::LeftButton);
    QCOMPARE(int(l_Diagram.getAllSelectables().count()), 2);

    l_Diagram.undo();
    QCOMPARE(int(l_Diagram.getAllSelectables().count()), 1);
    l_Diagram.undo();
    QCOMPARE(int(l_Diagram.getAllSelectables().count()), 0);
    // Nothing left to undo
    l_Diagram.undo();
    l_Diagram.redo();
    l_Diagram.redo();
    QCOMPARE(int(l_Diagram.getAllSelectables().count()), 2);
    // Nothing left to redo
    l_Diagram.redo();
    QCOMPARE(int(l_Diagram.getAllSelectables().count()), 2);
}

void TestI_DiagramContainer::connectorWithoutEnds()
{
    Fixture f;
    f.m_Transition->select();
    f.m_Diagram.copyPressed();
    QJsonObject l_Json = f.m_Diagram.toJson();
    l_Json.remove("States");

    // Neither pasted nor loaded: there is nothing to connect
    Diagram l_Other;
    l_Other.pastePressed();
    QCOMPARE(int(l_Other.getAllConnectors().count()), 0);
    l_Other.fromJson(l_Json);
    QCOMPARE(int(l_Other.getAllConnectors().count()), 0);
    QCOMPARE(int(l_Other.getAllSelectables().count()), 1);

    // Pasted when the items are still there
    f.m_Diagram.pastePressed();
    QCOMPARE(int(f.m_Diagram.getAllConnectors().count()), 2);
}

void TestI_DiagramContainer::deleteSeveralChildren()
{
    Fixture f;
    for( int i_child = -1; i_child <= 1; i_child++ )
    {
        ChoiceGraphicsItem* l_Child = new ChoiceGraphicsItem(QPoint(1000 + 20*i_child, 1000));
        f.m_Diagram.addConnectable(l_Child);
        l_Child->select();
    }
    QCOMPARE(int(f.m_Idle->getAllSelectables().count()), 3);

    f.m_Diagram.deletePressed();

    QCOMPARE(int(f.m_Idle->getAllSelectables().count()), 0);
    QCOMPARE(f.count(), 4);
}

void TestI_DiagramContainer::print()
{
    Fixture f;
    QTemporaryDir l_Dir;
    const QString l_Path = l_Dir.filePath("diagram.svg");

    QCOMPARE(f.m_Diagram.printPressed(l_Path), 0);
    QFile l_File(l_Path);
    QVERIFY(l_File.open(QIODevice::ReadOnly));
    const QByteArray l_Content = l_File.readAll();
    QVERIFY(l_Content.contains("<svg"));
    QVERIFY(l_Content.contains("Idle"));
    // Scene is restored
    QCOMPARE(f.m_Diagram.sceneRect(), QRectF(0, 0, 10000, 10000));

    QCOMPARE(f.m_Diagram.printPressed(l_Dir.filePath("missing/diagram.svg")), -1);

    // Default file is in the current directory
    const QString l_Current = QDir::currentPath();
    QDir::setCurrent(l_Dir.path());
    QCOMPARE(f.m_Diagram.printPressed(""), 0);
    QDir::setCurrent(l_Current);
    QVERIFY(QFile::exists(l_Dir.filePath("FakeDiagram.svg")));
}

static QPoint center(DiagramGraphicsView& p_View)
{
    return p_View.mapToScene(p_View.viewport()->rect().center()).toPoint();
}
static bool isNear(const QPoint& p_Actual, const QPoint& p_Expected)
{
    return (p_Actual - p_Expected).manhattanLength() <= 4;
}

void TestI_DiagramContainer::view()
{
    Fixture f;
    Diagram l_Other;
    DiagramGraphicsView l_View;
    l_View.resize(400, 400);
    f.m_Diagram.registerDiagramView(&l_View);
    l_Other.registerDiagramView(&l_View);
    QCOMPARE(f.m_Diagram.getView(), &l_View);

    f.m_Diagram.showDiagram();
    QCOMPARE(l_View.scene(), static_cast<QGraphicsScene*>(&f.m_Diagram));
    QVERIFY(isNear(center(l_View), f.m_Diagram.getStartPosition()));

    // Each diagram remembers its position
    f.m_Diagram.setCurrentPosition(QPointF(2000, 3000));
    QVERIFY(isNear(center(l_View), QPoint(2000, 3000)));
    f.m_Diagram.setUnfocused();
    l_Other.showDiagram();
    QVERIFY(isNear(center(l_View), QPoint(5000, 5000)));
    l_Other.setUnfocused();
    f.m_Diagram.showDiagram();
    QVERIFY(isNear(center(l_View), QPoint(2000, 3000)));

    // Only moves the view when displayed
    f.m_Diagram.setUnfocused();
    f.m_Diagram.setCurrentPosition(QPointF(4000, 4000));
    QVERIFY(isNear(center(l_View), QPoint(2000, 3000)));
}

void TestI_DiagramContainer::findClosesConfiguration()
{
    Fixture f;
    ConfigurationDisplayerStub l_Displayer;

    f.m_Diagram.findConfigurationCanceled();
    QCOMPARE(l_Displayer.m_closeCount, 1U);
    f.m_Diagram.findConfigurationValidated("State", "Name", "Unknown", 0U);
    QCOMPARE(l_Displayer.m_closeCount, 2U);
}

void TestI_DiagramContainer::findData()
{
    Fixture f;
    QCOMPARE(f.m_Diagram.getDiagramTypes(), QStringList() << "Choices" << "States" << "Transitions");
    QCOMPARE(f.m_Diagram.getFieldsOfType("Choices"), QStringList("Name"));
    QCOMPARE(f.m_Diagram.getFieldsOfType("Unknown"), QStringList());
    QCOMPARE(f.m_Diagram.getAllDataOfTypeAndField("States", "Name"), QStringList() << "Idle" << "Running");
    // Without empty ones
    QCOMPARE(f.m_Diagram.getAllDataOfTypeAndField("States", "EntryAction"), QStringList());
}

void TestI_DiagramContainer::focusOnItem_data()
{
    QTest::addColumn<QString>("type");
    QTest::addColumn<QString>("field");
    QTest::addColumn<QString>("data");
    QTest::addColumn<int>("offset");
    QTest::addColumn<QPoint>("expected");

    static const QPoint s_NotFound(5000, 5000);
    QTest::newRow("state") << "States" << "Name" << "Running" << 0 << QPoint(2000, 1000);
    QTest::newRow("transition") << "Transitions" << "Event" << "start" << 0 << QPoint(1100, 1000);
    QTest::newRow("first occurence") << "Choices" << "Name" << "C" << 0 << QPoint(3000, 1000);
    QTest::newRow("second occurence") << "Choices" << "Name" << "C" << 1 << QPoint(3000, 2000);
    QTest::newRow("too many occurences") << "Choices" << "Name" << "C" << 2 << s_NotFound;
    QTest::newRow("case sensitive") << "States" << "Name" << "running" << 0 << s_NotFound;
    QTest::newRow("wrong type") << "Choices" << "Name" << "Running" << 0 << s_NotFound;
    QTest::newRow("wrong data") << "States" << "Name" << "Stopped" << 0 << s_NotFound;
}
void TestI_DiagramContainer::focusOnItem()
{
    QFETCH(QString, type);
    QFETCH(QString, field);
    QFETCH(QString, data);
    QFETCH(int, offset);
    QFETCH(QPoint, expected);
    Fixture f;
    f.m_Diagram.addConnectable(new ChoiceGraphicsItem(QPoint(3000, 2000)));
    DiagramGraphicsView l_View;
    l_View.resize(400, 400);
    f.m_Diagram.registerDiagramView(&l_View);
    f.m_Diagram.showDiagram();

    f.m_Diagram.findConfigurationValidated(type, field, data, offset);

    QVERIFY(isNear(center(l_View), expected));
    const QList<I_Selectable*> l_Selected = f.m_Diagram.getCurrentSelected();
    if( QPoint(5000, 5000) == expected )
    {
        QVERIFY(l_Selected.isEmpty());
    }
    else
    {
        QCOMPARE(int(l_Selected.count()), 1);
        QCOMPARE(l_Selected[0]->getFocusPosition(), expected);
    }
}

void TestI_DiagramContainer::focusAnywhere()
{
    // Type is unknown, for example when it comes from the command line
    Fixture f;
    DiagramGraphicsView l_View;
    l_View.resize(400, 400);
    f.m_Diagram.registerDiagramView(&l_View);
    f.m_Diagram.showDiagram();

    f.m_Diagram.focusOnItem("", "", "running", 0U, false, true);
    QVERIFY(isNear(center(l_View), QPoint(5000, 5000)));
    f.m_Diagram.focusOnItem("", "", "running", 0U, false, false);
    QVERIFY(isNear(center(l_View), QPoint(2000, 1000)));
    f.m_Diagram.focusOnItem("", "", "start", 0U);
    QVERIFY(isNear(center(l_View), QPoint(1100, 1000)));
}

void TestI_DiagramContainer::clear()
{
    Fixture f;
    f.m_Diagram.clearAll();
    QCOMPARE(f.count(), 0);
    QVERIFY(f.m_Diagram.items().isEmpty());
}

void TestI_DiagramContainer::exportToMermaid_data()
{
    QTest::addColumn<QString>("mermaid");
    QTest::addColumn<QString>("output");
    QTest::addColumn<bool>("success");
    const QString l_Text = QString::fromUtf8("stateDiagram-v2\n    \xC3\xA9\n");
    QTest::newRow("written") << l_Text << "diagram.mmd" << true;
    QTest::newRow("cannot be written") << l_Text << "missing/diagram.mmd" << false;
    QTest::newRow("not supported by mermaid") << "" << "diagram.mmd" << false;
}
void TestI_DiagramContainer::exportToMermaid()
{
    QFETCH(QString, mermaid);
    QFETCH(QString, output);
    QFETCH(bool, success);

    QTemporaryDir l_Dir;
    Diagram l_Diagram;
    l_Diagram.m_Mermaid = mermaid;
    QCOMPARE(l_Diagram.exportToMermaid(l_Dir.filePath(output)), success);

    QFile l_File(l_Dir.filePath(output));
    QCOMPARE(l_File.open(QIODevice::ReadOnly), success);
    QCOMPARE(l_File.isOpen() ? l_File.readAll() : QByteArray(), success ? mermaid.toUtf8() : QByteArray());
}

// Reads state diagrams, unlike the other one
class ImportingDiagram: public Diagram
{
public:
    bool fromMermaid(const QString& p_Mermaid, DiagramModel& p_rModel, QStringList& p_rRemarks) const
    {
        return StateMermaidImporter().fromMermaid(p_Mermaid, p_rModel, p_rRemarks);
    }
    QJsonObject kept() const
    {
        DiagramModel l_Model;
        this->fillModel(l_Model);
        return l_Model.m_Mermaid;
    }
};

void TestI_DiagramContainer::importMermaid()
{
    ImportingDiagram l_Diagram;
    QStringList l_Remarks;
    QVERIFY(l_Diagram.importMermaid("stateDiagram-v2\n[*] --> A\nA --> B : go\nA == B", l_Remarks));
    QCOMPARE(int(l_Remarks.count()), 1);
    // Two states, the initial one, and two transitions
    QCOMPARE(int(l_Diagram.getAllSelectables().count()), 5);
    QCOMPARE(l_Diagram.m_changedCount, 1U);
    QVERIFY(l_Diagram.sceneRect().contains(l_Diagram.itemsBoundingRect()));

    // Everything at once
    l_Diagram.undo();
    QCOMPARE(int(l_Diagram.getAllSelectables().count()), 0);
    l_Diagram.redo();
    QCOMPARE(int(l_Diagram.getAllSelectables().count()), 5);
}

void TestI_DiagramContainer::importMermaidWithoutEffect_data()
{
    QTest::addColumn<QString>("mermaid");
    QTest::addColumn<bool>("success");
    QTest::newRow("another type") << "classDiagram\nclass A" << false;
    QTest::newRow("empty diagram") << "stateDiagram-v2" << true;
}
void TestI_DiagramContainer::importMermaidWithoutEffect()
{
    QFETCH(QString, mermaid);
    QFETCH(bool, success);
    ImportingDiagram l_Diagram;
    QStringList l_Remarks;
    QCOMPARE(l_Diagram.importMermaid(mermaid, l_Remarks), success);
    QVERIFY(l_Diagram.getAllSelectables().isEmpty());
    QCOMPARE(l_Diagram.m_changedCount, 0U);

    // Diagrams which do not exist in mermaid
    Diagram l_NotSupported;
    QVERIFY(!l_NotSupported.importMermaid("stateDiagram-v2\nA", l_Remarks));
}

void TestI_DiagramContainer::importMermaidBelow()
{
    // Even when the previous content is very large, nothing is put into it
    ImportingDiagram l_Diagram;
    StateGraphicsItem* l_Previous = new StateGraphicsItem(QPoint(5000, 5000), 6000, 2000);
    l_Previous->registerDiagramContainer(&l_Diagram);
    l_Diagram.addContainer(l_Previous);
    const QRect l_PreviousArea = l_Previous->getCollisionRectangle();

    QStringList l_Remarks;
    // Twice, as names and identifiers can be the same
    for( int i_count = 1; i_count <= 2; i_count++ )
    {
        QVERIFY(l_Diagram.importMermaid("stateDiagram-v2\nA --> B", l_Remarks));
        QCOMPARE(int(l_Diagram.getAllSelectables().count()), 1 + 3 * i_count);
        QCOMPARE(l_Previous->getCollisionRectangle(), l_PreviousArea);
        QVERIFY(l_Previous->getAllSelectables().isEmpty());
    }
    QList<QRect> l_Areas;
    for( const I_Selectable* i_item: l_Diagram.getAllSelectables() )
    {
        if( nullptr == dynamic_cast<const StateGraphicsItem*>(i_item) )
        {
            continue;
        }
        for( const QRect& i_area: l_Areas )
        {
            QVERIFY(!i_area.intersects(i_item->getCollisionRectangle()));
        }
        l_Areas.append(i_item->getCollisionRectangle());
    }
    QCOMPARE(int(l_Areas.count()), 5);
}

void TestI_DiagramContainer::importedMermaidIsKept()
{
    // What is not displayed
    ImportingDiagram l_Diagram;
    QStringList l_Remarks;
    QVERIFY(l_Diagram.importMermaid("---\ntitle: First\n---\nstateDiagram-v2\nA", l_Remarks));
    QCOMPARE(l_Remarks, QStringList());
    const QJsonObject l_Kept = l_Diagram.kept();
    QCOMPARE(l_Kept["FrontMatter"].toString(), QString("title: First"));

    // There can only be one title
    QVERIFY(l_Diagram.importMermaid("---\ntitle: Second\n---\nstateDiagram-v2\ndirection LR\nA", l_Remarks));
    QCOMPARE(int(l_Remarks.count()), 1);
    QVERIFY(l_Remarks[0].contains("FrontMatter"));
    const QJsonObject l_Merged = l_Diagram.kept();
    QCOMPARE(l_Merged["FrontMatter"].toString(), QString("title: First"));
    QVERIFY(l_Merged.contains("Options"));

    l_Diagram.undo();
    QCOMPARE(l_Diagram.kept(), l_Kept);
    l_Diagram.redo();
    QCOMPARE(l_Diagram.kept(), l_Merged);

    l_Diagram.clearAll();
    QVERIFY(l_Diagram.kept().isEmpty());
}
