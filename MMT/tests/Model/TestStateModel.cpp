#include <TestStateModel.h>

#include <Model/StateModel.h>

QTEST_APPLESS_MAIN(TestStateModel)

void TestStateModel::json()
{
    const QJsonObject l_Json{
        {"ID", "{8f8a9d3c-6f0b-4c55-9d0e-0f1f5d3a2b11}"}, {"PositionX", 1003}, {"PositionY", -20},
        {"Name", "Box"}, {"Width", 210}, {"Height", 150}, {"Color", "yellow"}, {"Contained", QJsonObject()},
        {"EntryAction", "start()"}, {"ExitAction", "stop()"}, {"Stereotype", "idle"}};
    StateModel l_Model;
    l_Model.fromJson(l_Json);

    QCOMPARE(l_Model.m_Position, QPoint(1003, -20));
    QCOMPARE(l_Model.m_Name, QString("Box"));
    QCOMPARE(l_Model.m_EntryAction, QString("start()"));
    QCOMPARE(l_Model.m_ExitAction, QString("stop()"));
    QCOMPARE(l_Model.m_Stereotype, QString("idle"));
    QCOMPARE(l_Model.toJson(), l_Json);
}

void TestStateModel::description()
{
    // Only written if there is one
    StateModel l_Model;
    QVERIFY(!l_Model.toJson().contains("Description"));
    l_Model.m_Description << "one" << "two";

    StateModel l_Read;
    l_Read.fromJson(l_Model.toJson());
    QCOMPARE(l_Read.m_Description, QStringList() << "one" << "two");
    // Replaces, does not append
    l_Read.fromJson(l_Model.toJson());
    QCOMPARE(l_Read.m_Description, QStringList() << "one" << "two");
    l_Read.fromJson(StateModel().toJson());
    QCOMPARE(l_Read.m_Description, QStringList());
}
