#include <TestCircleStateModel.h>

#include <Model/CircleStateModel.h>

QTEST_APPLESS_MAIN(TestCircleStateModel)

void TestCircleStateModel::json()
{
    const QJsonObject l_Json{
        {"ID", "{8f8a9d3c-6f0b-4c55-9d0e-0f1f5d3a2b11}"}, {"PositionX", 1003}, {"PositionY", -20},
        {"Diameter", 85}};
    CircleStateModel l_Model;
    l_Model.fromJson(l_Json);

    QCOMPARE(l_Model.m_Position, QPoint(1003, -20));
    // Not moved to the grid
    QCOMPARE(int(l_Model.m_Diameter), 85);
    QCOMPARE(l_Model.toJson(), l_Json);
}
