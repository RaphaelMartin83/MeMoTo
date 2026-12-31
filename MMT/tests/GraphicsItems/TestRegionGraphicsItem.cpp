#include <TestRegionGraphicsItem.h>

#include <GraphicsItems/RegionGraphicsItem.h>
#include <GraphicsItems/StateGraphicsItem.h>

#include <tests/stubs/Engine/ConnectedItems.h>

QTEST_MAIN(TestRegionGraphicsItem)

struct Fixture
{
    Fixture(): m_Item(new RegionGraphicsItem(QPoint(1000, 1000)))
    {
        m_Item->registerDiagramContainer(&m_Diagram);
        m_Diagram.addContainer(m_Item);
    }
    FakeDiagram<SMToolBoxScene> m_Diagram;
    RegionGraphicsItem* m_Item;
};

void TestRegionGraphicsItem::init()
{
    Fixture f;
    QCOMPARE(f.m_Item->getConnectableType(), QString("Region"));
    QCOMPARE(f.m_Item->getSelectableType(), QString("Regions"));
    QCOMPARE(f.m_Item->getSerializableName(), QString("Regions"));
    QCOMPARE(f.m_Item->getName(), QString());

    // Not an end of the transitions, even on its sides
    const StateGraphicsItem l_State(QPoint(1000, 1000), 280, 280);
    QVERIFY(l_State.wouldYouConnect(QPoint(860, 1000)));
    QVERIFY(!f.m_Item->wouldYouConnect(QPoint(860, 1000)));
    // Can be moved and resized
    f.m_Item->select(QPoint(1000, 1000));
    QVERIFY(f.m_Item->isFullySelected());
}

void TestRegionGraphicsItem::search()
{
    Fixture f;
    QCOMPARE(f.m_Item->getSearchFields(), QStringList("ID"));
    QCOMPARE(f.m_Item->getDataFromField("ID"), f.m_Item->getID().toString());
    QCOMPARE(f.m_Item->getDataFromField("Unknown"), QString());
}

void TestRegionGraphicsItem::json()
{
    Fixture f;
    const QJsonObject l_Json = f.m_Item->toJson();
    RegionGraphicsItem l_Created(l_Json);
    RegionGraphicsItem l_Loaded(QPoint(0, 0));
    l_Loaded.fromJson(l_Json);
    QCOMPARE(l_Created.toJson(), l_Json);
    QCOMPARE(l_Loaded.toJson(), l_Json);
}
