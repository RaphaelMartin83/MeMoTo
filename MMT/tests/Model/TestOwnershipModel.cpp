#include <TestOwnershipModel.h>

#include <QJsonArray>

#include <Model/OwnershipModel.h>

QTEST_APPLESS_MAIN(TestOwnershipModel)

void TestOwnershipModel::json()
{
    const QJsonObject l_Json{
        {"ID", "{8f8a9d3c-6f0b-4c55-9d0e-0f1f5d3a2b11}"}, {"PositionX", 1003}, {"PositionY", -20},
        {"ConnectFromType", "Class"}, {"ConnectFromID", "{11111111-1111-1111-1111-111111111111}"},
        {"ConnectFromDirection", eConnectionDirection_Right}, {"ConnectFromNumber", 2},
        {"ConnectToType", "State"}, {"ConnectToID", "{22222222-2222-2222-2222-222222222222}"},
        {"ConnectToDirection", eConnectionDirection_Top}, {"ConnectToNumber", 5},
        {"AttributesNames", QJsonArray{"m_First", "m_Second"}}};
    OwnershipModel l_Model;
    l_Model.fromJson(l_Json);

    QCOMPARE(l_Model.m_Position, QPoint(1003, -20));
    QCOMPARE(l_Model.m_AttributeNames, QList<QString>() << "m_First" << "m_Second");
    QCOMPARE(l_Model.toJson(), l_Json);

    // Replaces, does not append
    l_Model.fromJson(l_Json);
    QCOMPARE(l_Model.toJson(), l_Json);
}

void TestOwnershipModel::text()
{
    OwnershipModel l_Model;
    l_Model.m_AttributeNames << "m_First" << "m_Second";
    QCOMPARE(l_Model.getText(), QString("m_First, m_Second"));
    // There may be a lot of them
    QCOMPARE(l_Model.getDisplayedText(), QString("m_First, ..."));

    l_Model.setText("m_Third, m_Fourth");
    QCOMPARE(l_Model.m_AttributeNames, QList<QString>() << "m_Third" << "m_Fourth");
    l_Model.setText("m_Third");
    QCOMPARE(l_Model.getDisplayedText(), QString("m_Third"));
    l_Model.setText("");
    QCOMPARE(l_Model.getDisplayedText(), QString());
    // Not written twice
    QVERIFY(!l_Model.toJson().contains("Text"));
}
