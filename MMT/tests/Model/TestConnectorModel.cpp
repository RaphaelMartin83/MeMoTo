#include <TestConnectorModel.h>

#include <QJsonArray>

#include <Model/ConnectorModel.h>

QTEST_APPLESS_MAIN(TestConnectorModel)

void TestConnectorModel::json()
{
    const QJsonObject l_Json{
        {"ID", "{8f8a9d3c-6f0b-4c55-9d0e-0f1f5d3a2b11}"}, {"PositionX", 1003}, {"PositionY", -20},
        {"ConnectFromType", "Class"}, {"ConnectFromID", "{11111111-1111-1111-1111-111111111111}"},
        {"ConnectFromDirection", eConnectionDirection_Right}, {"ConnectFromNumber", 2},
        {"ConnectToType", "State"}, {"ConnectToID", "{22222222-2222-2222-2222-222222222222}"},
        {"ConnectToDirection", eConnectionDirection_Top}, {"ConnectToNumber", 5}};
    ConnectorModel l_Model;
    l_Model.fromJson(l_Json);

    QCOMPARE(l_Model.m_Position, QPoint(1003, -20));
    QCOMPARE(l_Model.m_From.m_ItemType, QString("Class"));
    QCOMPARE(l_Model.m_From.m_ItemID, QUuid("{11111111-1111-1111-1111-111111111111}"));
    QCOMPARE(l_Model.m_From.m_Direction, eConnectionDirection_Right);
    QCOMPARE(int(l_Model.m_From.m_HandleNumber), 2);
    QCOMPARE(l_Model.m_To.m_ItemType, QString("State"));
    QCOMPARE(l_Model.m_To.m_ItemID, QUuid("{22222222-2222-2222-2222-222222222222}"));
    QCOMPARE(l_Model.m_To.m_Direction, eConnectionDirection_Top);
    QCOMPARE(int(l_Model.m_To.m_HandleNumber), 5);
    QVERIFY(!l_Model.m_isPathForced);
    QCOMPARE(l_Model.toJson(), l_Json);
}

void TestConnectorModel::forcedPath()
{
    ConnectorModel l_Model;
    l_Model.m_isPathForced = true;
    l_Model.m_ForcedPath << QPoint(1500, 1000) << QPoint(1500, 1300);
    const QJsonObject l_Json = l_Model.toJson();
    QCOMPARE(l_Json["ForcedPath"].toArray(), (QJsonArray{QJsonArray{1500, 1000}, QJsonArray{1500, 1300}}));

    ConnectorModel l_Read;
    l_Read.fromJson(l_Json);
    QVERIFY(l_Read.m_isPathForced);
    QCOMPARE(l_Read.m_ForcedPath, l_Model.m_ForcedPath);

    // Back to a path which is not forced
    l_Read.fromJson(ConnectorModel().toJson());
    QVERIFY(!l_Read.m_isPathForced);
    QVERIFY(l_Read.m_ForcedPath.isEmpty());

    // The points are only saved when they have been chosen by the user
    l_Model.m_isPathForced = false;
    QVERIFY(!l_Model.toJson().contains("ForcedPath"));
}
