#include <TestTransitionModel.h>

#include <Model/TransitionModel.h>

QTEST_APPLESS_MAIN(TestTransitionModel)

void TestTransitionModel::json()
{
    const QJsonObject l_Json{
        {"ID", "{8f8a9d3c-6f0b-4c55-9d0e-0f1f5d3a2b11}"}, {"PositionX", 1003}, {"PositionY", -20},
        {"ConnectFromType", "Class"}, {"ConnectFromID", "{11111111-1111-1111-1111-111111111111}"},
        {"ConnectFromDirection", eConnectionDirection_Right}, {"ConnectFromNumber", 2},
        {"ConnectToType", "State"}, {"ConnectToID", "{22222222-2222-2222-2222-222222222222}"},
        {"ConnectToDirection", eConnectionDirection_Top}, {"ConnectToNumber", 5},
        {"Event", "go"}, {"Guard", "ready"}, {"Action", "run()"}, {"Stereotype", "fast"}, {"RouteType", "Curved"}};
    TransitionModel l_Model;
    l_Model.fromJson(l_Json);

    QCOMPARE(l_Model.m_Position, QPoint(1003, -20));
    QCOMPARE(l_Model.m_Event, QString("go"));
    QCOMPARE(l_Model.m_Guard, QString("ready"));
    QCOMPARE(l_Model.m_Action, QString("run()"));
    QCOMPARE(l_Model.m_Stereotype, QString("fast"));
    QVERIFY(l_Model.m_isCurved);
    QCOMPARE(l_Model.toJson(), l_Json);
}

void TestTransitionModel::missingValues()
{
    TransitionModel l_Model;
    l_Model.m_Event = "go";
    l_Model.m_isCurved = true;
    l_Model.fromJson(QJsonObject());

    QCOMPARE(l_Model.m_Event, QString("go"));
    QVERIFY(l_Model.m_isCurved);
}
