#include <TestImplementationGraphicsItem.h>

#include <ConfigurationContexts/RelationConfiguration.h>
#include <GraphicsItems/ImplementationGraphicsItem.h>

#include <tests/stubs/Engine/ConnectedItems.h>

QTEST_MAIN(TestImplementationGraphicsItem)

typedef ConnectedItems<ImplementationGraphicsItem> Fixture;

static QList<QGraphicsLineItem*> lines(const ImplementationGraphicsItem* p_Item)
{
    QList<QGraphicsLineItem*> l_Ret;
    for( QGraphicsItem* i_child: p_Item->childItems() )
    {
        if( nullptr != dynamic_cast<QGraphicsLineItem*>(i_child) )
        {
            l_Ret.append(static_cast<QGraphicsLineItem*>(i_child));
        }
    }
    return l_Ret;
}

void TestImplementationGraphicsItem::init()
{
    Fixture f;
    QCOMPARE(f.m_Connector->getSelectableType(), QString("Implementations"));
    QCOMPARE(f.m_Connector->getSerializableName(), QString("Implementations"));

    // A line, and an empty triangle
    const QList<QGraphicsLineItem*> l_Lines = lines(f.m_Connector);
    QCOMPARE(int(l_Lines.count()), 1);
    const QGraphicsPolygonItem* l_Tip = findItem<QGraphicsPolygonItem>(f.m_Connector);
    QCOMPARE(l_Tip->brush().color(), QColor(Qt::white));
    QCOMPARE(int(l_Tip->polygon().count()), 3);
    QCOMPARE(l_Tip->polygon().first(), QPointF(1900, 1000));
    QCOMPARE(l_Tip->polygon().boundingRect().toRect(), QRect(1882, 990, 18, 20));
    QCOMPARE(l_Lines[0]->pen().style(), Qt::DashLine);
}

void TestImplementationGraphicsItem::selection()
{
    checkConnectorSelection<ImplementationGraphicsItem, RelationConfiguration>();
}

void TestImplementationGraphicsItem::autoRoute()
{
    checkConnectorAutoRoute<ImplementationGraphicsItem, RelationConfiguration>();
}

void TestImplementationGraphicsItem::reroute()
{
    checkConnectorReroute<ImplementationGraphicsItem>();
}

void TestImplementationGraphicsItem::search()
{
    Fixture f;
    f.m_Connector->setText("is a");
    QCOMPARE(f.m_Connector->getSearchFields(), QStringList() << "ID" << "Text");
    QCOMPARE(f.m_Connector->getDataFromField("ID"), f.m_Connector->getID().toString());
    QCOMPARE(f.m_Connector->getDataFromField("Text"), QString("is a"));
    QCOMPARE(f.m_Connector->getDataFromField("Unknown"), QString());
}

void TestImplementationGraphicsItem::json()
{
    Fixture f;
    ImplementationGraphicsItem l_Created(f.m_Connector->toJson(), &f.m_Diagram);
    QCOMPARE(l_Created.toJson(), f.m_Connector->toJson());
    QCOMPARE(int(lines(&l_Created).count()), 1);
}
