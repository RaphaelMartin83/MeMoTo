#include <TestEntryStateModel.h>

#include <Model/EntryStateModel.h>

QTEST_APPLESS_MAIN(TestEntryStateModel)

void TestEntryStateModel::json()
{
    const QJsonObject l_Json{
        {"ID", "{8f8a9d3c-6f0b-4c55-9d0e-0f1f5d3a2b11}"}, {"PositionX", 1003}, {"PositionY", -20},
        {"Diameter", 80}, {"Name", "Start"}};
    EntryStateModel l_Model;
    l_Model.fromJson(l_Json);

    QCOMPARE(l_Model.m_Position, QPoint(1003, -20));
    QCOMPARE(int(l_Model.m_Diameter), 80);
    QCOMPARE(l_Model.m_Name, QString("Start"));
    QCOMPARE(l_Model.toJson(), l_Json);
}
