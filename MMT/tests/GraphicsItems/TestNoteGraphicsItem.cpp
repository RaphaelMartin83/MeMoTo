#include <TestNoteGraphicsItem.h>

#include <CommonGraphics/ConfigWidget.h>
#include <ConfigurationContexts/NoteConfiguration.h>
#include <GraphicsItems/NoteGraphicsItem.h>

#include <tests/stubs/Engine/ConnectedItems.h>
#include <tests/stubs/Selection.h>

QTEST_MAIN(TestNoteGraphicsItem)

struct Fixture
{
    Fixture(): m_Item(new NoteGraphicsItem(QPoint(1000, 1000)))
    {
        m_Item->registerDiagramContainer(&m_Diagram);
        m_Diagram.addConnectable(m_Item);
    }
    FakeDiagram<SMToolBoxScene> m_Diagram;
    NoteGraphicsItem* m_Item;
};

void TestNoteGraphicsItem::init()
{
    Fixture f;
    QCOMPARE(f.m_Item->getConnectableType(), QString("Note"));
    QCOMPARE(f.m_Item->getSelectableType(), QString("Notes"));
    QCOMPARE(f.m_Item->getSerializableName(), QString("Notes"));
    QCOMPARE(f.m_Item->getText(), QString("Note"));
    QCOMPARE(f.m_Item->getCollisionRectangle(), QRect(920, 960, 160, 80));

    // The corner is folded
    const QPainterPath l_Outline = findItem<QGraphicsPathItem>(f.m_Item)->path();
    QVERIFY(l_Outline.contains(QPointF(922, 962)));
    QVERIFY(!l_Outline.contains(QPointF(1078, 962)));
}

void TestNoteGraphicsItem::textFits()
{
    Fixture f;
    f.m_Item->setText(QString("line\n").repeated(20));
    const QGraphicsTextItem* l_Text = findItem<QGraphicsTextItem>(f.m_Item);
    const int l_height = f.m_Item->getSize().height();
    QVERIFY(l_Text->boundingRect().height() <= l_height);
    QCOMPARE(l_height % 40, 0);
    QCOMPARE(f.m_Item->getSize().width(), 160);

    // It has perhaps been resized on purpose
    f.m_Item->setText("short");
    QCOMPARE(l_Text->toPlainText(), QString("short"));
    QCOMPARE(f.m_Item->getSize().height(), l_height);
}

void TestNoteGraphicsItem::selection()
{
    Fixture f;
    NoteConfiguration& l_Config = f.m_Item->getConfig<NoteConfiguration>();
    QWidget& l_ConfigWidget = ConfigWidget::getInstance();

    // Resizing does not need any configuration
    f.m_Item->select(QPoint(920, 1000));
    QVERIFY(f.m_Item->isSelected());
    QCOMPARE(visibleArrows(*f.m_Item), 1);
    QVERIFY(!l_ConfigWidget.isAncestorOf(&l_Config));
    f.m_Item->unselect();

    f.m_Item->select(QPoint(1000, 1000));
    QCOMPARE(visibleArrows(*f.m_Item), 4);
    QCOMPARE(visibleConnections(*f.m_Item), 0);
    QVERIFY(l_ConfigWidget.isAncestorOf(&l_Config));
    f.m_Item->unselect();
    QVERIFY(!f.m_Item->isSelected());
    QCOMPARE(visibleArrows(*f.m_Item), 0);

    f.m_Item->select();
    findButton(l_Config, "Cancel")->click();
    QCOMPARE(f.m_Diagram.m_changedCount, 0U);
}

void TestNoteGraphicsItem::foldedCorner()
{
    // Can be used to resize, even if nothing is drawn there
    Fixture f;
    QVERIFY(f.m_Item->isItYou(QPoint(1078, 962)));
    f.m_Item->select(QPoint(1078, 962));
    QCOMPARE(visibleArrows(*f.m_Item), 2);
    f.m_Item->move(QPoint(1140, 900));
    QCOMPARE(f.m_Item->getCollisionRectangle(), QRect(920, 900, 220, 140));

    // Stays on the grid when it grows for its text
    f.m_Item->setText(QString("line\n").repeated(20));
    QCOMPARE(f.m_Item->getCollisionRectangle().left() % 20, 0);
    QCOMPARE(f.m_Item->getCollisionRectangle().top() % 20, 0);
}

void TestNoteGraphicsItem::configuration()
{
    Fixture f;
    NoteConfiguration& l_Config = f.m_Item->getConfig<NoteConfiguration>();
    f.m_Item->select();
    QCOMPARE(l_Config.getText(), QString("Note"));
    l_Config.setText("one\ntwo");
    findButton(l_Config, "OK")->click();
    QCOMPARE(f.m_Item->getText(), QString("one\ntwo"));
    QCOMPARE(f.m_Diagram.m_changedCount, 1U);
}

void TestNoteGraphicsItem::search()
{
    Fixture f;
    QCOMPARE(f.m_Item->getSearchFields(), QStringList("Text"));
    QCOMPARE(f.m_Item->getDataFromField("Text"), QString("Note"));
    QCOMPARE(f.m_Item->getDataFromField("Unknown"), QString());
}

void TestNoteGraphicsItem::json()
{
    Fixture f;
    f.m_Item->setText("one\ntwo");
    f.m_Item->setSize(QSize(240, 120));
    const QJsonObject l_Json = f.m_Item->toJson();

    NoteGraphicsItem l_Created(l_Json);
    NoteGraphicsItem l_Loaded(QPoint(0, 0));
    l_Loaded.fromJson(l_Json);
    for( const NoteGraphicsItem* i_item: {&l_Created, &l_Loaded} )
    {
        QCOMPARE(i_item->toJson(), l_Json);
        QCOMPARE(findItem<QGraphicsTextItem>(i_item)->toPlainText(), QString("one\ntwo"));
        QCOMPARE(i_item->getCollisionRectangle(), QRect(880, 940, 240, 120));
    }
}
