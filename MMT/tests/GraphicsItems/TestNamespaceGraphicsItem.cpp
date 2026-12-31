#include <TestNamespaceGraphicsItem.h>

#include <CommonGraphics/ConfigWidget.h>
#include <ConfigurationContexts/NamespaceConfiguration.h>
#include <GraphicsItems/NamespaceGraphicsItem.h>
#include <ToolBoxScenes/ClassToolBoxScene.h>

#include <tests/stubs/Engine/ConnectedItems.h>

QTEST_MAIN(TestNamespaceGraphicsItem)

struct Fixture
{
    Fixture(): m_Item(new NamespaceGraphicsItem(QPoint(1000, 1000)))
    {
        m_Item->registerDiagramContainer(&m_Diagram);
        m_Diagram.addContainer(m_Item);
    }
    FakeDiagram<ClassToolBoxScene> m_Diagram;
    NamespaceGraphicsItem* m_Item;
};

void TestNamespaceGraphicsItem::init()
{
    Fixture f;
    QCOMPARE(f.m_Item->getConnectableType(), QString("Namespace"));
    QCOMPARE(f.m_Item->getSelectableType(), QString("Namespaces"));
    QCOMPARE(f.m_Item->getSerializableName(), QString("Namespaces"));
    QCOMPARE(f.m_Item->getName(), QString("Namespace"));
    QCOMPARE(f.m_Item->getColor(), QColor("lavender"));
    // Not an end of the relations
    QVERIFY(!f.m_Item->wouldYouConnect(QPoint(760, 1000)));
}

void TestNamespaceGraphicsItem::selection()
{
    Fixture f;
    NamespaceConfiguration& l_Config = f.m_Item->getConfig<NamespaceConfiguration>();
    QWidget& l_ConfigWidget = ConfigWidget::getInstance();

    // Resizing does not need any configuration
    f.m_Item->select(QPoint(765, 1000));
    QVERIFY(f.m_Item->isSelected());
    QVERIFY(!l_ConfigWidget.isAncestorOf(&l_Config));
    f.m_Item->unselect();

    f.m_Item->select(QPoint(1000, 1000));
    QVERIFY(l_ConfigWidget.isAncestorOf(&l_Config));
    f.m_Item->unselect();
    QVERIFY(!f.m_Item->isSelected());

    f.m_Item->select();
    findButton(l_Config, "Cancel")->click();
    QCOMPARE(f.m_Diagram.m_changedCount, 0U);
}

void TestNamespaceGraphicsItem::configuration()
{
    Fixture f;
    NamespaceConfiguration& l_Config = f.m_Item->getConfig<NamespaceConfiguration>();
    f.m_Item->select();
    QCOMPARE(l_Config.getName(), QString("Namespace"));
    QCOMPARE(l_Config.getColor(), QColor("lavender"));
    l_Config.setName("Farm");
    l_Config.setColor("red");
    findButton(l_Config, "OK")->click();
    QCOMPARE(f.m_Item->getName(), QString("Farm"));
    QCOMPARE(f.m_Item->getColor(), QColor(Qt::red));
    QCOMPARE(f.m_Diagram.m_changedCount, 1U);
}

void TestNamespaceGraphicsItem::search()
{
    Fixture f;
    QCOMPARE(f.m_Item->getSearchFields(), QStringList("Name"));
    QCOMPARE(f.m_Item->getDataFromField("Name"), QString("Namespace"));
    QCOMPARE(f.m_Item->getDataFromField("Unknown"), QString());
}

void TestNamespaceGraphicsItem::json()
{
    Fixture f;
    f.m_Item->setName("Farm");
    f.m_Item->setColor(Qt::red);
    const QJsonObject l_Json = f.m_Item->toJson();
    NamespaceGraphicsItem l_Created(l_Json);
    NamespaceGraphicsItem l_Loaded(QPoint(0, 0));
    l_Loaded.fromJson(l_Json);
    for( const NamespaceGraphicsItem* i_item: {&l_Created, &l_Loaded} )
    {
        QCOMPARE(i_item->toJson(), l_Json);
        QCOMPARE(i_item->getName(), QString("Farm"));
        QCOMPARE(i_item->getColor(), QColor(Qt::red));
    }
}
