#include <TestChoiceModel.h>

#include <Model/ChoiceModel.h>

QTEST_APPLESS_MAIN(TestChoiceModel)

void TestChoiceModel::json()
{
    const QJsonObject l_Json{
        {"ID", "{8f8a9d3c-6f0b-4c55-9d0e-0f1f5d3a2b11}"}, {"PositionX", 1003}, {"PositionY", -20},
        {"Name", "Ready?"}, {"Width", 120}, {"Height", 90}};
    ChoiceModel l_Model;
    l_Model.fromJson(l_Json);

    QCOMPARE(l_Model.m_Position, QPoint(1003, -20));
    QCOMPARE(l_Model.m_Name, QString("Ready?"));
    QCOMPARE(int(l_Model.m_Width), 120);
    QCOMPARE(int(l_Model.m_Height), 90);
    QCOMPARE(l_Model.toJson(), l_Json);
}
