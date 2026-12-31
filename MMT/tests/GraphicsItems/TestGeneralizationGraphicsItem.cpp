#include <TestGeneralizationGraphicsItem.h>

#include <ConfigurationContexts/GeneralizationConfiguration.h>
#include <GraphicsItems/GeneralizationGraphicsItem.h>

#include <tests/stubs/Engine/ConnectedItems.h>

QTEST_MAIN(TestGeneralizationGraphicsItem)

typedef ConnectedItems<GeneralizationGraphicsItem> Fixture;

static QList<QGraphicsLineItem*> lines(const GeneralizationGraphicsItem* p_Item)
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

void TestGeneralizationGraphicsItem::init()
{
    Fixture f;
    QCOMPARE(f.m_Connector->getSelectableType(), QString("Generalizations"));
    QCOMPARE(f.m_Connector->getSerializableName(), QString("Generalizations"));

    // A line, and an empty triangle
    const QList<QGraphicsLineItem*> l_Lines = lines(f.m_Connector);
    QCOMPARE(int(l_Lines.count()), 1);
    const QGraphicsPolygonItem* l_Tip = findItem<QGraphicsPolygonItem>(f.m_Connector);
    QCOMPARE(l_Tip->brush().color(), QColor(Qt::white));
    QCOMPARE(int(l_Tip->polygon().count()), 3);
    QCOMPARE(l_Tip->polygon().first(), QPointF(1900, 1000));
    QCOMPARE(l_Tip->polygon().boundingRect().toRect(), QRect(1882, 990, 18, 20));
    QCOMPARE(l_Lines[0]->pen().style(), Qt::SolidLine);
}

void TestGeneralizationGraphicsItem::selection()
{
    checkConnectorSelection<GeneralizationGraphicsItem, GeneralizationConfiguration>();
}

void TestGeneralizationGraphicsItem::autoRoute()
{
    checkConnectorAutoRoute<GeneralizationGraphicsItem, GeneralizationConfiguration>();
}

void TestGeneralizationGraphicsItem::curved()
{
    Fixture f;
    GeneralizationConfiguration& l_Config = f.m_Connector->getConfig<GeneralizationConfiguration>();
    f.m_Connector->select();
    QVERIFY(!l_Config.getCurvedInfo());

    l_Config.setCurvedInfo(true);
    findButton(l_Config, "OK")->click();

    QVERIFY(f.m_Connector->isCurved());
    // Not made of lines any more
    QCOMPARE(int(lines(f.m_Connector).count()), 0);
}

void TestGeneralizationGraphicsItem::curvedIsKept()
{
    Fixture f;
    f.m_Connector->setCurved(true);

    f.m_Connector->select();
    QVERIFY(f.m_Connector->getConfig<GeneralizationConfiguration>().getCurvedInfo());

    GeneralizationGraphicsItem l_Loaded(f.m_Connector->toJson(), &f.m_Diagram);
    QVERIFY(l_Loaded.isCurved());
}

void TestGeneralizationGraphicsItem::reroute()
{
    checkConnectorReroute<GeneralizationGraphicsItem>();
}

void TestGeneralizationGraphicsItem::search()
{
    Fixture f;
    f.m_Connector->setText("is a");
    QCOMPARE(f.m_Connector->getSearchFields(), QStringList() << "ID" << "Text");
    QCOMPARE(f.m_Connector->getDataFromField("ID"), f.m_Connector->getID().toString());
    QCOMPARE(f.m_Connector->getDataFromField("Text"), QString("is a"));
    QCOMPARE(f.m_Connector->getDataFromField("Unknown"), QString());
}

void TestGeneralizationGraphicsItem::json()
{
    Fixture f;
    GeneralizationGraphicsItem l_Created(f.m_Connector->toJson(), &f.m_Diagram);
    QCOMPARE(l_Created.toJson(), f.m_Connector->toJson());
    QCOMPARE(int(lines(&l_Created).count()), 1);
}
