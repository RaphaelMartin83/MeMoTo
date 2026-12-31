#include <TestGeneralizationModel.h>

#include <Model/GeneralizationModel.h>

QTEST_APPLESS_MAIN(TestGeneralizationModel)

void TestGeneralizationModel::json()
{
    const QJsonObject l_Json{
        {"ID", "{8f8a9d3c-6f0b-4c55-9d0e-0f1f5d3a2b11}"}, {"PositionX", 1003}, {"PositionY", -20},
        {"ConnectFromType", "Class"}, {"ConnectFromID", "{11111111-1111-1111-1111-111111111111}"},
        {"ConnectFromDirection", eConnectionDirection_Right}, {"ConnectFromNumber", 2},
        {"ConnectToType", "State"}, {"ConnectToID", "{22222222-2222-2222-2222-222222222222}"},
        {"ConnectToDirection", eConnectionDirection_Top}, {"ConnectToNumber", 5},
        {"RouteType", "Curved"}};
    GeneralizationModel l_Model;
    l_Model.fromJson(l_Json);

    QCOMPARE(l_Model.m_Position, QPoint(1003, -20));
    QVERIFY(l_Model.m_isCurved);
    QCOMPARE(l_Model.toJson(), l_Json);

    l_Model.m_isCurved = false;
    QCOMPARE(l_Model.toJson()["RouteType"].toString(), QString("Square"));
}
