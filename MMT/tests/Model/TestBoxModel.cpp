#include <TestBoxModel.h>

#include <Model/BoxModel.h>

QTEST_APPLESS_MAIN(TestBoxModel)

void TestBoxModel::json()
{
    const QJsonObject l_Json{
        {"ID", "{8f8a9d3c-6f0b-4c55-9d0e-0f1f5d3a2b11}"}, {"PositionX", 1003}, {"PositionY", -20},
        {"Name", "Box"}, {"Width", 210}, {"Height", 150}, {"Color", "yellow"}, {"Contained", QJsonObject()}};
    BoxModel l_Model;
    l_Model.fromJson(l_Json);

    QCOMPARE(l_Model.m_Position, QPoint(1003, -20));
    QCOMPARE(l_Model.m_Name, QString("Box"));
    QCOMPARE(int(l_Model.m_Width), 210);
    QCOMPARE(int(l_Model.m_Height), 150);
    QCOMPARE(l_Model.m_Color, QString("yellow"));
    QCOMPARE(l_Model.toJson(), l_Json);
}
