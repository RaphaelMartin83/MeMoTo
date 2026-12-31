#include <TestAssociationGraphicsItem.h>

#include <ConfigurationContexts/AssociationConfiguration.h>
#include <GraphicsItems/AssociationGraphicsItem.h>

#include <tests/stubs/Engine/ConnectedItems.h>

QTEST_MAIN(TestAssociationGraphicsItem)

typedef ConnectedItems<AssociationGraphicsItem> Fixture;

static QMap<QString, QGraphicsTextItem*> texts(const AssociationGraphicsItem* p_Item)
{
    QMap<QString, QGraphicsTextItem*> l_Ret;
    for( QGraphicsItem* i_child: p_Item->childItems() )
    {
        QGraphicsTextItem* l_Text = dynamic_cast<QGraphicsTextItem*>(i_child);
        if( nullptr != l_Text )
        {
            l_Ret.insert(l_Text->toPlainText(), l_Text);
        }
    }
    return l_Ret;
}

void TestAssociationGraphicsItem::init()
{
    Fixture f;
    QCOMPARE(f.m_Connector->getSelectableType(), QString("Associations"));
    QCOMPARE(f.m_Connector->getSerializableName(), QString("Associations"));
    QVERIFY(f.m_Connector->getRelationStyle() == RelationStyle());
    QVERIFY(::texts(f.m_Connector).isEmpty());

    // An arrow, on the destination
    const QGraphicsPathItem* l_Tip = findItem<QGraphicsPathItem>(f.m_Connector);
    QCOMPARE(l_Tip->path().boundingRect().toRect(), QRect(1890, 990, 10, 20));
    QCOMPARE(findItem<QGraphicsLineItem>(f.m_Connector)->pen().style(), Qt::SolidLine);
}

void TestAssociationGraphicsItem::tips_data()
{
    QTest::addColumn<int>("tip");
    QTest::addColumn<int>("shapes");
    QTest::addColumn<int>("length");
    QTest::addColumn<QColor>("color");
    QTest::newRow("none") << int(eRelationTip_None) << 0 << 0 << QColor();
    QTest::newRow("triangle") << int(eRelationTip_Triangle) << 1 << 18 << QColor(Qt::white);
    QTest::newRow("filled diamond") << int(eRelationTip_FilledDiamond) << 1 << 20 << QColor(Qt::black);
    QTest::newRow("empty diamond") << int(eRelationTip_EmptyDiamond) << 1 << 20 << QColor(Qt::white);
    QTest::newRow("circle") << int(eRelationTip_Circle) << 1 << 16 << QColor(Qt::white);
}
void TestAssociationGraphicsItem::tips()
{
    QFETCH(int, tip);
    QFETCH(int, shapes);
    QFETCH(int, length);
    QFETCH(QColor, color);
    const eRelationTip l_Tip = static_cast<eRelationTip>(tip);

    // On both ends
    for( const RelationStyle& i_style: {RelationStyle{l_Tip, eRelationTip_None, true}, RelationStyle{eRelationTip_None, l_Tip, true}} )
    {
        Fixture f;
        f.m_Connector->setRelationStyle(i_style);
        QVERIFY(f.m_Connector->getRelationStyle() == i_style);
        QCOMPARE(findItem<QGraphicsLineItem>(f.m_Connector)->pen().style(), Qt::DashLine);

        QList<QAbstractGraphicsShapeItem*> l_Shapes;
        for( QGraphicsItem* i_child: f.m_Connector->childItems() )
        {
            QAbstractGraphicsShapeItem* l_Shape = dynamic_cast<QAbstractGraphicsShapeItem*>(i_child);
            if( nullptr != l_Shape )
            {
                l_Shapes.append(l_Shape);
            }
        }
        QCOMPARE(int(l_Shapes.count()), shapes);
        if( 0 != shapes )
        {
            QCOMPARE(l_Shapes[0]->brush().color(), color);
            const QRectF l_Area = l_Shapes[0]->boundingRect();
            const bool l_isFrom = (eRelationTip_None != i_style.m_FromTip);
            // The pen is around the shape
            QVERIFY(qAbs((l_isFrom ? l_Area.left() - 1100 : l_Area.right() - 1900)) <= 2.5);
            QVERIFY(qAbs(l_Area.width() - length) <= 5);
        }
    }
}

void TestAssociationGraphicsItem::texts()
{
    Fixture f;
    f.m_Connector->setText("uses");
    f.m_Connector->setCardinalities("1", "0..*");
    QCOMPARE(f.m_Connector->getText(), QString("uses"));
    QCOMPARE(f.m_Connector->getFromCardinality(), QString("1"));
    QCOMPARE(f.m_Connector->getToCardinality(), QString("0..*"));
    QCOMPARE(::texts(f.m_Connector).keys(), QStringList() << "0..*" << "1" << "uses");

    f.m_Connector->setText("");
    f.m_Connector->setCardinalities("", "");
    QVERIFY(::texts(f.m_Connector).isEmpty());
}

void TestAssociationGraphicsItem::textsPosition_data()
{
    QTest::addColumn<int>("from");
    QTest::newRow("left") << int(eConnectionDirection_Left);
    QTest::newRow("right") << int(eConnectionDirection_Right);
    QTest::newRow("top") << int(eConnectionDirection_Top);
    QTest::newRow("bottom") << int(eConnectionDirection_Bottom);
}
void TestAssociationGraphicsItem::textsPosition()
{
    // The text and the cardinality are next to the origin, but not at the same place, nor on the item
    QFETCH(int, from);
    Fixture f(static_cast<eConnectDirection>(from));
    f.m_Connector->setText("uses");
    f.m_Connector->setCardinalities("1", "2");

    const QMap<QString, QGraphicsTextItem*> l_Texts = ::texts(f.m_Connector);
    const QRectF l_Text = l_Texts["uses"]->sceneBoundingRect();
    const QRectF l_From = l_Texts["1"]->sceneBoundingRect();
    QVERIFY(!l_Text.adjusted(1, 1, -1, -1).intersects(l_From));
    const QRectF l_Item(900, 900, 200, 200);
    for( const QRectF& i_text: {l_Text, l_From} )
    {
        QVERIFY(!i_text.adjusted(2, 2, -2, -2).intersects(l_Item));
        QVERIFY(i_text.intersects(l_Item.adjusted(-60, -60, 60, 60)));
    }
    QVERIFY(l_Texts["2"]->sceneBoundingRect().right() <= 1900);
}

void TestAssociationGraphicsItem::selection()
{
    checkConnectorSelection<AssociationGraphicsItem, AssociationConfiguration>();
}

void TestAssociationGraphicsItem::autoRoute()
{
    checkConnectorAutoRoute<AssociationGraphicsItem, AssociationConfiguration>();
}

void TestAssociationGraphicsItem::configuration()
{
    Fixture f;
    const RelationStyle l_Style{eRelationTip_Circle, eRelationTip_Triangle, true};
    f.m_Connector->setText("uses");
    f.m_Connector->setCardinalities("1", "2");
    f.m_Connector->setRelationStyle(l_Style);
    AssociationConfiguration& l_Config = f.m_Connector->getConfig<AssociationConfiguration>();
    f.m_Connector->select();
    QCOMPARE(l_Config.getText(), QString("uses"));
    QCOMPARE(l_Config.getFromCardinality(), QString("1"));
    QCOMPARE(l_Config.getToCardinality(), QString("2"));
    QVERIFY(l_Config.getStyle() == l_Style);

    l_Config.setText("owns");
    l_Config.setCardinalities("3", "4");
    l_Config.setStyle(RelationStyle());
    findButton(l_Config, "OK")->click();

    QCOMPARE(::texts(f.m_Connector).keys(), QStringList() << "3" << "4" << "owns");
    QVERIFY(f.m_Connector->getRelationStyle() == RelationStyle());
    QCOMPARE(f.m_Diagram.m_changedCount, 1U);
}

void TestAssociationGraphicsItem::reroute()
{
    checkConnectorReroute<AssociationGraphicsItem>();
}

void TestAssociationGraphicsItem::search()
{
    Fixture f;
    f.m_Connector->setText("is a");
    QCOMPARE(f.m_Connector->getSearchFields(), QStringList() << "ID" << "Text");
    QCOMPARE(f.m_Connector->getDataFromField("ID"), f.m_Connector->getID().toString());
    QCOMPARE(f.m_Connector->getDataFromField("Text"), QString("is a"));
    QCOMPARE(f.m_Connector->getDataFromField("Unknown"), QString());
}

void TestAssociationGraphicsItem::json()
{
    Fixture f;
    f.m_Connector->setText("uses");
    f.m_Connector->setCardinalities("1", "2");
    f.m_Connector->setRelationStyle(RelationStyle{eRelationTip_Circle, eRelationTip_Triangle, true});
    const QJsonObject l_Json = f.m_Connector->toJson();

    AssociationGraphicsItem l_Created(l_Json, &f.m_Diagram);
    AssociationGraphicsItem l_Loaded(f.m_To, f.m_From, QPoint(1900, 1000), QPoint(1100, 1000), &f.m_Diagram);
    l_Loaded.fromJson(l_Json);
    for( const AssociationGraphicsItem* i_item: {&l_Created, &l_Loaded} )
    {
        QCOMPARE(i_item->toJson(), l_Json);
        QCOMPARE(::texts(i_item).keys(), QStringList() << "1" << "2" << "uses");
        QVERIFY(nullptr != findItem<QGraphicsEllipseItem>(i_item));
        QVERIFY(nullptr != findItem<QGraphicsPolygonItem>(i_item));
    }
}
