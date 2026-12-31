#include <TestNoteLinkGraphicsItem.h>

#include <ConfigurationContexts/RouteConfiguration.h>
#include <GraphicsItems/NoteLinkGraphicsItem.h>

#include <tests/stubs/Engine/ConnectedItems.h>

QTEST_MAIN(TestNoteLinkGraphicsItem)

typedef ConnectedItems<NoteLinkGraphicsItem> Fixture;

void TestNoteLinkGraphicsItem::init()
{
    Fixture f;
    QCOMPARE(f.m_Connector->getSelectableType(), QString("NoteLinks"));
    QCOMPARE(f.m_Connector->getSerializableName(), QString("NoteLinks"));
    // Only a dotted line
    QCOMPARE(findItem<QGraphicsLineItem>(f.m_Connector)->pen().style(), Qt::DotLine);
    QVERIFY(nullptr == findItem<QAbstractGraphicsShapeItem>(f.m_Connector));
}

void TestNoteLinkGraphicsItem::selection()
{
    checkConnectorSelection<NoteLinkGraphicsItem, RouteConfiguration>();
}

void TestNoteLinkGraphicsItem::autoRoute()
{
    checkConnectorAutoRoute<NoteLinkGraphicsItem, RouteConfiguration>();
}

void TestNoteLinkGraphicsItem::reroute()
{
    checkConnectorReroute<NoteLinkGraphicsItem>();
}

void TestNoteLinkGraphicsItem::search()
{
    Fixture f;
    QCOMPARE(f.m_Connector->getSearchFields(), QStringList("ID"));
    QCOMPARE(f.m_Connector->getDataFromField("ID"), f.m_Connector->getID().toString());
    QCOMPARE(f.m_Connector->getDataFromField("Unknown"), QString());
}

void TestNoteLinkGraphicsItem::json()
{
    Fixture f;
    const QJsonObject l_Json = f.m_Connector->toJson();
    NoteLinkGraphicsItem l_Created(l_Json, &f.m_Diagram);
    NoteLinkGraphicsItem l_Loaded(f.m_To, f.m_From, QPoint(1900, 1000), QPoint(1100, 1000), &f.m_Diagram);
    l_Loaded.fromJson(l_Json);
    for( const NoteLinkGraphicsItem* i_item: {&l_Created, &l_Loaded} )
    {
        QCOMPARE(i_item->toJson(), l_Json);
        QCOMPARE(findItem<QGraphicsLineItem>(i_item)->pen().style(), Qt::DotLine);
    }
}
