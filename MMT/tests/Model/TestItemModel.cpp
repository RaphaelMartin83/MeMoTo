#include <TestItemModel.h>

#include <Model/ItemModel.h>

QTEST_APPLESS_MAIN(TestItemModel)

void TestItemModel::newItem()
{
    ItemModel l_First;
    ItemModel l_Second;
    QVERIFY(!l_First.m_ID.isNull());
    QVERIFY(l_First.m_ID != l_Second.m_ID);
    QCOMPARE(l_First.m_Position, QPoint(0, 0));
}

void TestItemModel::json()
{
    const QJsonObject l_Json{
        {"ID", "{8f8a9d3c-6f0b-4c55-9d0e-0f1f5d3a2b11}"}, {"PositionX", 1003}, {"PositionY", -20}};
    ItemModel l_Model;
    l_Model.fromJson(l_Json);

    QCOMPARE(l_Model.m_ID, QUuid("{8f8a9d3c-6f0b-4c55-9d0e-0f1f5d3a2b11}"));
    // Not moved to the grid
    QCOMPARE(l_Model.m_Position, QPoint(1003, -20));
    QCOMPARE(l_Model.toJson(), l_Json);
}

void TestItemModel::missingValues()
{
    ItemModel l_Model;
    l_Model.fromJson(QJsonObject());
    QVERIFY(l_Model.m_ID.isNull());
    QCOMPARE(l_Model.m_Position, QPoint(0, 0));
}

void TestItemModel::mermaid()
{
    // Only written if there is something
    ItemModel l_Item;
    QVERIFY(!l_Item.toJson().contains("Mermaid"));

    l_Item.m_Mermaid.insert("Identifier", "A");
    ItemModel l_Read;
    l_Read.fromJson(l_Item.toJson());
    QCOMPARE(l_Read.m_Mermaid, l_Item.m_Mermaid);
    l_Read.fromJson(ItemModel().toJson());
    QVERIFY(l_Read.m_Mermaid.isEmpty());
}
