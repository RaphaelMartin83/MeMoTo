#include <TestRelationModel.h>

#include <Model/RelationModel.h>

QTEST_APPLESS_MAIN(TestRelationModel)

void TestRelationModel::json()
{
    const QJsonObject l_Json{
        {"ID", "{8f8a9d3c-6f0b-4c55-9d0e-0f1f5d3a2b11}"}, {"PositionX", 1003}, {"PositionY", -20},
        {"ConnectFromType", "Class"}, {"ConnectFromID", "{11111111-1111-1111-1111-111111111111}"},
        {"ConnectFromDirection", eConnectionDirection_Right}, {"ConnectFromNumber", 2},
        {"ConnectToType", "Class"}, {"ConnectToID", "{22222222-2222-2222-2222-222222222222}"},
        {"ConnectToDirection", eConnectionDirection_Top}, {"ConnectToNumber", 5},
        {"Text", "uses"}, {"ConnectFromCardinality", "1"}, {"ConnectToCardinality", "0..*"}};
    RelationModel l_Model;
    l_Model.fromJson(l_Json);

    QCOMPARE(l_Model.getText(), QString("uses"));
    QCOMPARE(l_Model.getDisplayedText(), QString("uses"));
    QCOMPARE(l_Model.m_FromCardinality, QString("1"));
    QCOMPARE(l_Model.m_ToCardinality, QString("0..*"));
    QCOMPARE(l_Model.toJson(), l_Json);
}

void TestRelationModel::missingValues()
{
    RelationModel l_Model;
    l_Model.setText("old");
    l_Model.m_FromCardinality = "1";
    l_Model.m_ToCardinality = "2";
    l_Model.fromJson(QJsonObject());

    QCOMPARE(l_Model.getText(), QString());
    QCOMPARE(l_Model.m_FromCardinality, QString());
    QCOMPARE(l_Model.m_ToCardinality, QString());
    // The files only have what is used
    QCOMPARE(l_Model.toJson(), ConnectorModel(l_Model).toJson());
}
