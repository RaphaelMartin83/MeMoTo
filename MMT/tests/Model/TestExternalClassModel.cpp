#include <TestExternalClassModel.h>

#include <Model/ExternalClassModel.h>

QTEST_APPLESS_MAIN(TestExternalClassModel)

void TestExternalClassModel::json()
{
    const QJsonObject l_Json{
        {"ID", "{8f8a9d3c-6f0b-4c55-9d0e-0f1f5d3a2b11}"}, {"PositionX", 1003}, {"PositionY", -20},
        {"Name", "Box"}, {"Width", 210}, {"Height", 150}, {"Color", "yellow"}, {"Contained", QJsonObject()},
        {"HideContent", "false"}, {"Root", "HOME"}, {"Path", "some/where"}};
    ExternalClassModel l_Model;
    l_Model.fromJson(l_Json);

    QCOMPARE(l_Model.m_Position, QPoint(1003, -20));
    QCOMPARE(l_Model.m_Name, QString("Box"));
    QCOMPARE(l_Model.m_Root, QString("HOME"));
    QCOMPARE(l_Model.m_Path, QString("some/where"));
    QCOMPARE(l_Model.toJson(), l_Json);
}

void TestExternalClassModel::contentIsNotSaved()
{
    // It comes from the file of the class
    ExternalClassModel l_Model;
    l_Model.m_Methods.append("run()");
    l_Model.m_Attributes.append("m_Speed");

    QVERIFY(!l_Model.toJson().contains("Methods"));
    QVERIFY(!l_Model.toJson().contains("Attributes"));
}
