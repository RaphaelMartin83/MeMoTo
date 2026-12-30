#include <TestChoiceGraphicsItem.h>

#include <CommonGraphics/ConfigWidget.h>
#include <ConfigurationContexts/ChoiceConfiguration.h>
#include <GraphicsItems/ChoiceGraphicsItem.h>

#include <tests/stubs/Engine/ConnectedItems.h>

QTEST_MAIN(TestChoiceGraphicsItem)

struct Fixture
{
    Fixture(): m_Choice(new ChoiceGraphicsItem(QPoint(1000, 1000)))
    {
        m_Choice->registerDiagramContainer(&m_Diagram);
        m_Diagram.addConnectable(m_Choice);
    }
    int selectedHandles() const
    {
        int l_Ret = 0;
        for( I_ConnectionHandle* i_handle: m_Choice->getConnectableHandles() )
        {
            l_Ret += static_cast<HandleGraphicsItem*>(i_handle)->isSelected() ? 1 : 0;
        }
        return l_Ret;
    }
    FakeDiagram<SMToolBoxScene> m_Diagram;
    ChoiceGraphicsItem* m_Choice;
};

void TestChoiceGraphicsItem::init()
{
    Fixture f;
    QCOMPARE(f.m_Choice->getName(), QString("C"));
    QCOMPARE(f.m_Choice->getConnectableName(), QString("C"));
    QCOMPARE(f.m_Choice->getConnectableType(), QString("Choice"));
    QCOMPARE(f.m_Choice->getSelectableType(), QString("Choices"));
    QCOMPARE(f.m_Choice->getSerializableName(), QString("Choices"));
    QCOMPARE(f.m_Choice->getCollisionRectangle(), QRect(960, 960, 80, 80));
    QCOMPARE(f.m_Choice->getFocusPosition(), QPoint(1000, 1000));
    QVERIFY(!f.m_Choice->isSelected());
    // It's a diamond
    QVERIFY(f.m_Choice->isItYou(QPoint(1000, 970)));
    QVERIFY(!f.m_Choice->isItYou(QPoint(965, 965)));
}

void TestChoiceGraphicsItem::fullSelection()
{
    Fixture f;
    QWidget& l_ConfigWidget = ConfigWidget::getInstance();
    ChoiceConfiguration& l_Config = f.m_Choice->getConfig<ChoiceConfiguration>();

    f.m_Choice->select(QPoint(1000, 1000));
    QVERIFY(f.m_Choice->isFullySelected());
    QCOMPARE(f.selectedHandles(), 4);
    QVERIFY(l_ConfigWidget.isAncestorOf(&l_Config));
    // Kept on refresh
    f.m_Choice->refreshDisplay();
    QCOMPARE(f.selectedHandles(), 4);

    f.m_Choice->unselect();
    QVERIFY(!f.m_Choice->isSelected());
    QCOMPARE(f.selectedHandles(), 0);

    f.m_Choice->select();
    QVERIFY(f.m_Choice->isFullySelected());
    QCOMPARE(f.selectedHandles(), 4);
}

static void addCorners()
{
    QTest::addColumn<QPoint>("pos");
    QTest::addColumn<QPoint>("moveTo");
    QTest::addColumn<QRect>("expected");

    QTest::newRow("left") << QPoint(975, 1000) << QPoint(900, 1000) << QRect(900, 960, 200, 80);
    QTest::newRow("right") << QPoint(1025, 1000) << QPoint(1100, 1000) << QRect(900, 960, 200, 80);
    QTest::newRow("top") << QPoint(1000, 975) << QPoint(1000, 900) << QRect(960, 900, 80, 200);
    QTest::newRow("bottom") << QPoint(1000, 1025) << QPoint(1000, 1100) << QRect(960, 900, 80, 200);
    // On the handle itself
    QTest::newRow("left handle") << QPoint(958, 1000) << QPoint(900, 1000) << QRect(900, 960, 200, 80);
}

void TestChoiceGraphicsItem::corners_data()
{
    addCorners();
}
void TestChoiceGraphicsItem::corners()
{
    QFETCH(QPoint, pos);
    Fixture f;

    f.m_Choice->select(pos);
    QVERIFY(f.m_Choice->isSelected());
    QVERIFY(!f.m_Choice->isFullySelected());
    QCOMPARE(f.selectedHandles(), 1);

    f.m_Choice->unselect();
    QVERIFY(!f.m_Choice->isSelected());
}

void TestChoiceGraphicsItem::handles()
{
    // Sides only get handles when they are long enough
    Fixture f;
    QCOMPARE(int(f.m_Choice->getConnectableHandles().count()), 4);

    f.m_Choice->select(QPoint(975, 1000));
    f.m_Choice->move(QPoint(900, 1000));
    QCOMPARE(int(f.m_Choice->getConnectableHandles().count()), 12);
    QCOMPARE(f.m_Choice->getConnectDirectionFromPos(QPoint(950, 980)), eConnectionDirection_TopLeft);
    QCOMPARE(f.m_Choice->getConnectDirectionFromPos(QPoint(1050, 980)), eConnectionDirection_TopRight);
    QCOMPARE(f.m_Choice->getConnectDirectionFromPos(QPoint(950, 1020)), eConnectionDirection_BotLeft);
    QCOMPARE(f.m_Choice->getConnectDirectionFromPos(QPoint(1050, 1020)), eConnectionDirection_BotRight);
}

void TestChoiceGraphicsItem::resize_data()
{
    addCorners();
}
void TestChoiceGraphicsItem::resize()
{
    QFETCH(QPoint, pos);
    QFETCH(QPoint, moveTo);
    QFETCH(QRect, expected);
    Fixture f;

    // Keeps its center
    f.m_Choice->select(pos);
    f.m_Choice->move(moveTo);
    QCOMPARE(f.m_Choice->getCollisionRectangle(), expected);

    // Not smaller than the default size, even beyond the opposite side
    f.m_Choice->move(QPoint(1000, 1000));
    QCOMPARE(f.m_Choice->getCollisionRectangle(), QRect(960, 960, 80, 80));
    f.m_Choice->move(2*QPoint(1000, 1000) - moveTo);
    QCOMPARE(f.m_Choice->getCollisionRectangle(), QRect(960, 960, 80, 80));
}

void TestChoiceGraphicsItem::translate()
{
    Fixture f;
    f.m_Choice->select();
    f.m_Choice->move(QPoint(1200, 1300));
    QCOMPARE(f.m_Choice->getCollisionRectangle(), QRect(1160, 1260, 80, 80));

    // Nothing selected
    f.m_Choice->unselect();
    f.m_Choice->move(QPoint(2000, 2000));
    QCOMPARE(f.m_Choice->getCollisionRectangle(), QRect(1160, 1260, 80, 80));
}

void TestChoiceGraphicsItem::configuration()
{
    Fixture f;
    ChoiceConfiguration& l_Config = f.m_Choice->getConfig<ChoiceConfiguration>();
    f.m_Choice->select();
    QCOMPARE(l_Config.getName(), QString("C"));

    l_Config.setName("x > 0");
    findButton(l_Config, "OK")->click();

    QCOMPARE(f.m_Choice->getName(), QString("x > 0"));
    QCOMPARE(findItem<QGraphicsTextItem>(f.m_Choice)->toPlainText(), QString("x > 0"));
    QCOMPARE(f.m_Diagram.m_changedCount, 1U);
}

void TestChoiceGraphicsItem::search()
{
    Fixture f;
    QCOMPARE(f.m_Choice->getSearchFields(), QStringList("Name"));
    QCOMPARE(f.m_Choice->getDataFromField("Name"), QString("C"));
    QCOMPARE(f.m_Choice->getDataFromField("Unknown"), QString());
}

void TestChoiceGraphicsItem::json()
{
    Fixture f;
    f.m_Choice->setName("Saved");
    f.m_Choice->select(QPoint(975, 1000));
    f.m_Choice->move(QPoint(900, 1000));
    const QJsonObject l_Json = f.m_Choice->toJson();

    ChoiceGraphicsItem l_Created(l_Json);
    ChoiceGraphicsItem l_Loaded(QPoint(0, 0));
    l_Loaded.fromJson(l_Json);
    for( const ChoiceGraphicsItem* i_choice: {&l_Created, &l_Loaded} )
    {
        QCOMPARE(i_choice->toJson(), l_Json);
        QCOMPARE(i_choice->getName(), QString("Saved"));
        QCOMPARE(i_choice->getCollisionRectangle(), QRect(900, 960, 200, 80));
    }
}
