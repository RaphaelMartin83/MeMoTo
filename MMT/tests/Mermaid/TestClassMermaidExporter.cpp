#include <TestClassMermaidExporter.h>

#include <Mermaid/ClassMermaidExporter.h>
#include <Model/ClassModel.h>
#include <Model/ExternalClassModel.h>
#include <Model/ItemTypes.h>
#include <Model/OwnershipModel.h>

QTEST_APPLESS_MAIN(TestClassMermaidExporter)

static std::shared_ptr<ClassModel> addClass(DiagramModel& p_rModel, const QString& p_Name)
{
    std::shared_ptr<ClassModel> l_Ret = std::make_shared<ClassModel>();
    l_Ret->m_Name = p_Name;
    p_rModel.add(ItemTypes::CLASS, l_Ret);
    return l_Ret;
}
static std::shared_ptr<ConnectorModel> addConnector(DiagramModel& p_rModel, const QString& p_Type,
                                                    const QUuid& p_From, const QUuid& p_To)
{
    const std::shared_ptr<ConnectorModel> l_Ret =
        std::dynamic_pointer_cast<ConnectorModel>(DiagramModel::createItem(p_Type));
    l_Ret->m_From.m_ItemID = p_From;
    l_Ret->m_To.m_ItemID = p_To;
    p_rModel.add(p_Type, l_Ret);
    return l_Ret;
}
static QString toMermaid(const DiagramModel& p_Model)
{
    return ClassMermaidExporter().toMermaid(p_Model);
}

void TestClassMermaidExporter::empty()
{
    QCOMPARE(toMermaid(DiagramModel()), QString("classDiagram\n"));
}

void TestClassMermaidExporter::classes()
{
    DiagramModel l_Model;
    addClass(l_Model, "Car")->m_Color = "pink";
    addClass(l_Model, "List<int>");
    addClass(l_Model, "");
    std::shared_ptr<ExternalClassModel> l_External = std::make_shared<ExternalClassModel>();
    l_External->m_Name = "Road";
    l_External->m_Methods.append("cross()");
    l_Model.add(ItemTypes::EXTERNAL_CLASS, l_External);

    QCOMPARE(toMermaid(l_Model), QString("classDiagram\n"
                                         "    class Car\n"
                                         "    class List_int_[\"List#60;int#62;\"]\n"
                                         "    class Class_1\n"
                                         "    class Road {\n"
                                         "        cross()\n"
                                         "    }\n"
                                         "    style Car fill:pink,color:black\n"));
}

void TestClassMermaidExporter::members_data()
{
    QTest::addColumn<bool>("isMethod");
    QTest::addColumn<QString>("member");
    QTest::addColumn<QString>("expected");
    QTest::newRow("attribute") << false << "QString m_Name" << "QString m_Name";
    QTest::newRow("protected attribute") << false << "#int m_Count" << "#int m_Count";
    QTest::newRow("attribute with parenthesis") << false << "void (*m_Callback)(int)" << "void #40;#42;m_Callback#41;#40;int#41;";
    QTest::newRow("method") << true << "+start(int p_Count)" << "+start(int p_Count)";
    QTest::newRow("method without parenthesis") << true << "start" << "start()";
    QTest::newRow("destructor") << true << "~Car()" << "~Car()";
    QTest::newRow("virtual destructor") << true << "+virtual ~Car() = 0" << "+virtual #126;Car() = 0";
    QTest::newRow("returned type") << true << "size() : int" << "size() int";
    QTest::newRow("returned pointer") << true << "first(): Wheel*" << "first() Wheel#42;";
    QTest::newRow("const") << true << "bool isEmpty() const" << "bool isEmpty() const";
}
void TestClassMermaidExporter::members()
{
    QFETCH(bool, isMethod);
    QFETCH(QString, member);
    QFETCH(QString, expected);

    DiagramModel l_Model;
    std::shared_ptr<ClassModel> l_Class = addClass(l_Model, "Car");
    (isMethod ? l_Class->m_Methods : l_Class->m_Attributes) << member << " ";

    QCOMPARE(toMermaid(l_Model), "classDiagram\n    class Car {\n        " + expected + "\n    }\n");
}

void TestClassMermaidExporter::hiddenContent()
{
    DiagramModel l_Model;
    std::shared_ptr<ClassModel> l_Class = addClass(l_Model, "Car");
    l_Class->m_Methods.append("start()");
    l_Class->m_isContentToHide = true;

    QCOMPARE(toMermaid(l_Model), QString("classDiagram\n    class Car\n"));
}

void TestClassMermaidExporter::contained()
{
    DiagramModel l_Model;
    std::shared_ptr<ClassModel> l_Car = addClass(l_Model, "Car");
    std::shared_ptr<ClassModel> l_Engine = addClass(l_Car->m_Contained, "Engine");
    std::shared_ptr<ClassModel> l_Piston = addClass(l_Engine->m_Contained, "Piston");
    addConnector(l_Model, ItemTypes::GENERALIZATION, l_Piston->m_ID, l_Car->m_ID);

    QCOMPARE(toMermaid(l_Model), QString("classDiagram\n"
                                         "    class Car\n"
                                         "    class Engine\n"
                                         "    class Piston\n"
                                         "    Car -- Engine : contains\n"
                                         "    Engine -- Piston : contains\n"
                                         "    Piston --|> Car\n"));
}

void TestClassMermaidExporter::connectors()
{
    DiagramModel l_Model;
    const QUuid l_A = addClass(l_Model, "A")->m_ID;
    const QUuid l_B = addClass(l_Model, "B")->m_ID;
    addConnector(l_Model, ItemTypes::GENERALIZATION, l_A, l_B);
    addConnector(l_Model, ItemTypes::IMPLEMENTATION, l_B, l_A);
    addConnector(l_Model, ItemTypes::AGGREGATION, l_A, l_B);
    std::shared_ptr<ConnectorModel> l_Composition = addConnector(l_Model, ItemTypes::COMPOSITION, l_B, l_B);
    std::dynamic_pointer_cast<OwnershipModel>(l_Composition)->m_AttributeNames << "m_First" << "m_Second";

    QCOMPARE(toMermaid(l_Model), QString("classDiagram\n"
                                         "    class A\n"
                                         "    class B\n"
                                         "    A --|> B\n"
                                         "    B ..|> A\n"
                                         "    A o-- B\n"
                                         "    B *-- B : m_First, m_Second\n"));
}

void TestClassMermaidExporter::unknownEnds()
{
    DiagramModel l_Model;
    const QUuid l_A = addClass(l_Model, "A")->m_ID;
    addConnector(l_Model, ItemTypes::GENERALIZATION, l_A, QUuid::createUuid());
    addConnector(l_Model, ItemTypes::GENERALIZATION, QUuid::createUuid(), l_A);

    QCOMPARE(toMermaid(l_Model), QString("classDiagram\n    class A\n"));
}
