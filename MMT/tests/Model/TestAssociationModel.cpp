#include <TestAssociationModel.h>

#include <Model/AssociationModel.h>

QTEST_APPLESS_MAIN(TestAssociationModel)

void TestAssociationModel::json()
{
    const QJsonObject l_Json{
        {"ID", "{8f8a9d3c-6f0b-4c55-9d0e-0f1f5d3a2b11}"}, {"PositionX", 1003}, {"PositionY", -20},
        {"ConnectFromType", "Class"}, {"ConnectFromID", "{11111111-1111-1111-1111-111111111111}"},
        {"ConnectFromDirection", eConnectionDirection_Right}, {"ConnectFromNumber", 2},
        {"ConnectToType", "Class"}, {"ConnectToID", "{22222222-2222-2222-2222-222222222222}"},
        {"ConnectToDirection", eConnectionDirection_Top}, {"ConnectToNumber", 5},
        {"Text", "uses"}, {"ConnectFromTip", "Circle"}, {"ConnectToTip", "FilledDiamond"}, {"Dashed", true}};
    AssociationModel l_Model;
    l_Model.fromJson(l_Json);

    QCOMPARE(l_Model.getText(), QString("uses"));
    QVERIFY(l_Model.m_Style == (RelationStyle{eRelationTip_Circle, eRelationTip_FilledDiamond, true}));
    QCOMPARE(l_Model.toJson(), l_Json);
}
