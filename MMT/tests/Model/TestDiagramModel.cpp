#include <TestDiagramModel.h>

#include <QJsonArray>

#include <Model/ChoiceModel.h>
#include <Model/DiagramModel.h>
#include <Model/ItemTypes.h>
#include <Model/NoteModel.h>
#include <Model/StateModel.h>
#include <Model/TransitionModel.h>

QTEST_APPLESS_MAIN(TestDiagramModel)

static std::shared_ptr<StateModel> createState(const QString& p_Name)
{
    std::shared_ptr<StateModel> l_Ret = std::make_shared<StateModel>();
    l_Ret->m_Name = p_Name;
    return l_Ret;
}

void TestDiagramModel::empty()
{
    DiagramModel l_Diagram;
    QVERIFY(l_Diagram.isEmpty());
    QVERIFY(l_Diagram.getTypes().isEmpty());
    QVERIFY(l_Diagram.getItems(ItemTypes::STATE).isEmpty());
    QVERIFY(l_Diagram.toJson().isEmpty());
}

void TestDiagramModel::add()
{
    const DiagramModel::Item l_First = createState("First");
    const DiagramModel::Item l_Second = createState("Second");
    const DiagramModel::Item l_Choice = std::make_shared<ChoiceModel>();
    DiagramModel l_Diagram;
    l_Diagram.add(ItemTypes::STATE, l_First);
    l_Diagram.add(ItemTypes::CHOICE, l_Choice);
    l_Diagram.add(ItemTypes::STATE, l_Second);

    // Sorted by type, then in the order they have been added
    QVERIFY(!l_Diagram.isEmpty());
    QCOMPARE(l_Diagram.getTypes(), QStringList() << "Choices" << "States");
    QCOMPARE(l_Diagram.getItems(ItemTypes::STATE), QList<DiagramModel::Item>() << l_First << l_Second);
    QCOMPARE(l_Diagram.getItems(ItemTypes::CHOICE), QList<DiagramModel::Item>() << l_Choice);
}

void TestDiagramModel::json()
{
    DiagramModel l_Diagram;
    const std::shared_ptr<StateModel> l_From = createState("From");
    const std::shared_ptr<StateModel> l_To = createState("To");
    const std::shared_ptr<TransitionModel> l_Transition = std::make_shared<TransitionModel>();
    l_Transition->m_From.m_ItemType = ConnectableTypes::STATE;
    l_Transition->m_From.m_ItemID = l_From->m_ID;
    l_Transition->m_To.m_ItemType = ConnectableTypes::STATE;
    l_Transition->m_To.m_ItemID = l_To->m_ID;
    l_Diagram.add(ItemTypes::STATE, l_From);
    l_Diagram.add(ItemTypes::STATE, l_To);
    l_Diagram.add(ItemTypes::TRANSITION, l_Transition);
    const QJsonObject l_Json = l_Diagram.toJson();
    QCOMPARE(l_Json["States"].toArray()[1].toObject()["Name"].toString(), QString("To"));

    DiagramModel l_Read;
    l_Read.add(ItemTypes::CHOICE, std::make_shared<ChoiceModel>());
    l_Read.fromJson(l_Json);
    // The previous content is replaced
    QCOMPARE(l_Read.getTypes(), QStringList() << "States" << "Transitions");
    QCOMPARE(l_Read.toJson(), l_Json);
    const TransitionModel* l_ReadTransition =
        dynamic_cast<const TransitionModel*>(l_Read.getItems(ItemTypes::TRANSITION)[0].get());
    QVERIFY(nullptr != l_ReadTransition);
    QCOMPARE(l_ReadTransition->m_To.m_ItemID, l_To->m_ID);
}

void TestDiagramModel::nestedJson()
{
    const std::shared_ptr<StateModel> l_Outside = createState("Outside");
    const std::shared_ptr<StateModel> l_Middle = createState("Middle");
    l_Middle->m_Contained.add(ItemTypes::STATE, createState("Inside"));
    l_Outside->m_Contained.add(ItemTypes::STATE, l_Middle);
    DiagramModel l_Diagram;
    l_Diagram.add(ItemTypes::STATE, l_Outside);

    DiagramModel l_Read;
    l_Read.fromJson(l_Diagram.toJson());
    QCOMPARE(l_Read.toJson(), l_Diagram.toJson());

    // Follows the first state of each level
    QStringList l_Names;
    for( DiagramModel i_content = l_Read; !i_content.isEmpty(); )
    {
        const StateModel* l_State = dynamic_cast<const StateModel*>(i_content.getItems(ItemTypes::STATE)[0].get());
        QVERIFY(nullptr != l_State);
        l_Names.append(l_State->m_Name);
        const DiagramModel l_Contained = l_State->m_Contained;
        i_content = l_Contained;
    }
    QCOMPARE(l_Names, QStringList() << "Outside" << "Middle" << "Inside");
}

void TestDiagramModel::unknownTypes()
{
    DiagramModel l_Diagram;
    l_Diagram.fromJson(QJsonObject{{"Unknowns", QJsonArray{QJsonObject()}}, {"States", QJsonArray{QJsonObject()}}});
    QCOMPARE(l_Diagram.getTypes(), QStringList("States"));
}

void TestDiagramModel::createItem()
{
    const DiagramModel::Item l_Item = DiagramModel::createItem(ItemTypes::STATE);
    QVERIFY(nullptr != dynamic_cast<StateModel*>(l_Item.get()));
    QVERIFY(l_Item != DiagramModel::createItem(ItemTypes::STATE));
    for( const char* i_type: {ItemTypes::CLASS, ItemTypes::EXTERNAL_CLASS, ItemTypes::CHOICE, ItemTypes::INITIAL_STATE,
                              ItemTypes::ENTRY_STATE, ItemTypes::FINAL_STATE, ItemTypes::FORK, ItemTypes::JOIN,
                              ItemTypes::REGION, ItemTypes::NAMESPACE, ItemTypes::NOTE_LINK, ItemTypes::TRANSITION,
                              ItemTypes::GENERALIZATION, ItemTypes::IMPLEMENTATION, ItemTypes::AGGREGATION,
                              ItemTypes::COMPOSITION, ItemTypes::ASSOCIATION} )
    {
        QVERIFY2(nullptr != DiagramModel::createItem(i_type), i_type);
    }
    QVERIFY(nullptr != dynamic_cast<NoteModel*>(DiagramModel::createItem(ItemTypes::NOTE).get()));
    QVERIFY(nullptr == DiagramModel::createItem("Unknowns"));
    QVERIFY(nullptr == DiagramModel::createItem(""));
}

void TestDiagramModel::translate()
{
    const std::shared_ptr<StateModel> l_Outside = createState("Outside");
    const std::shared_ptr<StateModel> l_Inside = createState("Inside");
    l_Outside->m_Position = QPoint(100, 200);
    l_Inside->m_Position = QPoint(110, 210);
    l_Outside->m_Contained.add(ItemTypes::STATE, l_Inside);
    const std::shared_ptr<TransitionModel> l_Transition = std::make_shared<TransitionModel>();
    l_Transition->m_ForcedPath << QPoint(1, 2) << QPoint(3, 4);
    DiagramModel l_Diagram;
    l_Diagram.add(ItemTypes::STATE, l_Outside);
    l_Diagram.add(ItemTypes::TRANSITION, l_Transition);

    l_Diagram.translate(QPoint(1000, -100));
    QCOMPARE(l_Outside->m_Position, QPoint(1100, 100));
    QCOMPARE(l_Inside->m_Position, QPoint(1110, 110));
    QCOMPARE(l_Transition->m_ForcedPath, QList<QPoint>() << QPoint(1001, -98) << QPoint(1003, -96));
}

void TestDiagramModel::mermaid()
{
    DiagramModel l_Diagram;
    QVERIFY(!l_Diagram.toJson().contains("Mermaid"));
    l_Diagram.m_Mermaid = QJsonObject{{"FrontMatter", "title: A"}};

    DiagramModel l_Read;
    l_Read.fromJson(l_Diagram.toJson());
    QCOMPARE(l_Read.m_Mermaid, l_Diagram.m_Mermaid);
    // Is not an item
    QVERIFY(l_Read.isEmpty());
    l_Read.fromJson(QJsonObject());
    QVERIFY(l_Read.m_Mermaid.isEmpty());
}

void TestDiagramModel::mergeMermaid()
{
    DiagramModel l_Diagram;
    const QJsonObject l_First{{"Text", "a"}, {"List", QJsonArray{"a", "b"}}, {"Object", QJsonObject{{"x", "1"}, {"y", "2"}}}};
    // Nothing yet: everything is taken
    QCOMPARE(l_Diagram.mergeMermaid(l_First), QStringList());
    QCOMPARE(l_Diagram.m_Mermaid, l_First);
    // Same thing again
    QCOMPARE(l_Diagram.mergeMermaid(l_First), QStringList());
    QCOMPARE(l_Diagram.m_Mermaid, l_First);

    // What is already there wins
    QCOMPARE(l_Diagram.mergeMermaid(QJsonObject{{"Text", "b"}, {"Other", "c"}, {"List", QJsonArray{"b", "c"}},
                                                {"Object", QJsonObject{{"y", "3"}, {"z", "4"}}}}), QStringList() << "y" << "Text");
    QCOMPARE(l_Diagram.m_Mermaid, (QJsonObject{{"Text", "a"}, {"Other", "c"}, {"List", QJsonArray{"a", "b", "c"}},
                                               {"Object", QJsonObject{{"x", "1"}, {"y", "2"}, {"z", "4"}}}}));
}
