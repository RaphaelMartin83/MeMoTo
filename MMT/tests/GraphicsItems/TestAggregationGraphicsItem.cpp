#include <TestAggregationGraphicsItem.h>

#include <ConfigurationContexts/OwnershipConfiguration.h>
#include <GraphicsItems/AggregationGraphicsItem.h>

#include <tests/stubs/Engine/ConnectedItems.h>

QTEST_MAIN(TestAggregationGraphicsItem)

typedef ConnectedItems<AggregationGraphicsItem> Fixture;

static QString label(const AggregationGraphicsItem* p_Item)
{
    const QGraphicsTextItem* l_Text = findItem<QGraphicsTextItem>(p_Item);
    return (nullptr != l_Text) ? l_Text->toPlainText() : "";
}

void TestAggregationGraphicsItem::init()
{
    Fixture f;
    QCOMPARE(f.m_Connector->getSelectableType(), QString("Aggregations"));
    QCOMPARE(f.m_Connector->getSerializableName(), QString("Aggregations"));
    QVERIFY(f.m_Connector->getAttributesNames().isEmpty());

    // The tip is on the owner
    const QGraphicsPolygonItem* l_Tip = findItem<QGraphicsPolygonItem>(f.m_Connector);
    QCOMPARE(l_Tip->brush().color(), QColor(Qt::white));
    QCOMPARE(l_Tip->polygon().boundingRect(), QRectF(1100, 990, 20, 20));
}

void TestAggregationGraphicsItem::attributesLabel()
{
    Fixture f;
    QCOMPARE(label(f.m_Connector), QString());

    f.m_Connector->setAttributeNames(QList<QString>() << "m_First");
    QCOMPARE(label(f.m_Connector), QString("m_First"));

    f.m_Connector->setAttributeNames(QList<QString>() << "m_First" << "m_Second");
    QCOMPARE(label(f.m_Connector), QString("m_First, ..."));

    f.m_Connector->setAttributeNames(QList<QString>());
    QCOMPARE(label(f.m_Connector), QString());
}

void TestAggregationGraphicsItem::labelPosition_data()
{
    QTest::addColumn<int>("from");
    QTest::addColumn<QPointF>("expected");
    QTest::addColumn<bool>("onTheLeft");

    QTest::newRow("left") << int(eConnectionDirection_Left) << QPointF(900, 1000) << true;
    QTest::newRow("right") << int(eConnectionDirection_Right) << QPointF(1100, 1000) << false;
    QTest::newRow("top") << int(eConnectionDirection_Top) << QPointF(1000, 870) << false;
    QTest::newRow("bottom") << int(eConnectionDirection_Bottom) << QPointF(1000, 1100) << false;
    QTest::newRow("corner") << int(eConnectionDirection_BotRight) << QPointF(1100, 1100) << false;
}
void TestAggregationGraphicsItem::labelPosition()
{
    QFETCH(int, from);
    QFETCH(QPointF, expected);
    QFETCH(bool, onTheLeft);
    Fixture f(static_cast<eConnectDirection>(from));

    f.m_Connector->setAttributeNames(QList<QString>() << "m_First");

    const QGraphicsTextItem* l_Label = findItem<QGraphicsTextItem>(f.m_Connector);
    if( onTheLeft )
    {
        // Position is truncated to a pixel, the width depends on the font
        QVERIFY(qAbs(l_Label->pos().x() + l_Label->boundingRect().width() - expected.x()) <= 1.0);
        QCOMPARE(l_Label->pos().y(), expected.y());
    }
    else
    {
        QCOMPARE(l_Label->pos(), expected);
    }
}

void TestAggregationGraphicsItem::selection()
{
    checkConnectorSelection<AggregationGraphicsItem, OwnershipConfiguration>();
}

void TestAggregationGraphicsItem::autoRoute()
{
    checkConnectorAutoRoute<AggregationGraphicsItem, OwnershipConfiguration>();
}

void TestAggregationGraphicsItem::configuration()
{
    Fixture f;
    f.m_Connector->setAttributeNames(QList<QString>() << "m_First");
    OwnershipConfiguration& l_Config = f.m_Connector->getConfig<OwnershipConfiguration>();
    f.m_Connector->select();
    QCOMPARE(l_Config.getAttributes(), QList<QString>() << "m_First");

    l_Config.setAttributes(QList<QString>() << "m_Second");
    findButton(l_Config, "OK")->click();

    QCOMPARE(f.m_Connector->getAttributesNames(), QList<QString>() << "m_Second");
    QCOMPARE(label(f.m_Connector), QString("m_Second"));
}

void TestAggregationGraphicsItem::reroute()
{
    checkConnectorReroute<AggregationGraphicsItem>();
}

void TestAggregationGraphicsItem::search()
{
    Fixture f;
    f.m_Connector->setAttributeNames(QList<QString>() << "m_First" << "m_Second");
    QCOMPARE(f.m_Connector->getSearchFields(), QStringList("Attributes names"));
    QCOMPARE(f.m_Connector->getDataFromField("Attributes names"), QString("m_First;m_Second;"));
    QCOMPARE(f.m_Connector->getDataFromField("Unknown"), QString());
}

void TestAggregationGraphicsItem::json()
{
    Fixture f;
    f.m_Connector->setAttributeNames(QList<QString>() << "m_First" << "m_Second");
    const QJsonObject l_Json = f.m_Connector->toJson();

    AggregationGraphicsItem l_Created(l_Json, &f.m_Diagram);
    AggregationGraphicsItem l_Loaded(f.m_To, f.m_From, QPoint(1900, 1000), QPoint(1100, 1000), &f.m_Diagram);
    l_Loaded.fromJson(l_Json);
    for( const AggregationGraphicsItem* i_item: {&l_Created, &l_Loaded} )
    {
        QCOMPARE(i_item->toJson(), l_Json);
        QCOMPARE(i_item->getAttributesNames(), f.m_Connector->getAttributesNames());
        QCOMPARE(label(i_item), QString("m_First, ..."));
    }
}

void TestAggregationGraphicsItem::cardinalities()
{
    Fixture f;
    f.m_Connector->setAttributeNames(QList<QString>() << "m_First");
    f.m_Connector->setCardinalities("1", "2");
    OwnershipConfiguration& l_Config = f.m_Connector->getConfig<OwnershipConfiguration>();
    f.m_Connector->select();
    QCOMPARE(l_Config.getFromCardinality(), QString("1"));
    QCOMPARE(l_Config.getToCardinality(), QString("2"));
    l_Config.setCardinalities("3", "4");
    findButton(l_Config, "OK")->click();

    QCOMPARE(f.m_Connector->getFromCardinality(), QString("3"));
    QCOMPARE(f.m_Connector->getToCardinality(), QString("4"));
    // The form has no other text
    QCOMPARE(f.m_Connector->getAttributesNames(), QList<QString>() << "m_First");
}
