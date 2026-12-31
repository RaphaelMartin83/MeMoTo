#include <TestClassGraphicsItem.h>

#include <CommonGraphics/ConfigWidget.h>
#include <ConfigurationContexts/ClassConfiguration.h>
#include <GraphicsItems/ClassGraphicsItem.h>

#include <tests/stubs/Engine/ConnectedItems.h>

QTEST_MAIN(TestClassGraphicsItem)

struct Fixture
{
    Fixture(): m_Class(new ClassGraphicsItem(QPoint(1000, 1000)))
    {
        m_Class->registerDiagramContainer(&m_Diagram);
        m_Diagram.addContainer(m_Class);
    }
    // Content is the last text added to the item
    QString content() const
    {
        QString l_Ret;
        for( QGraphicsItem* i_child: m_Class->childItems() )
        {
            QGraphicsTextItem* l_Text = dynamic_cast<QGraphicsTextItem*>(i_child);
            if( nullptr != l_Text )
            {
                l_Ret = l_Text->toPlainText();
            }
        }
        return l_Ret;
    }
    FakeDiagram<SMToolBoxScene> m_Diagram;
    ClassGraphicsItem* m_Class;
};

void TestClassGraphicsItem::init()
{
    Fixture f;
    QCOMPARE(f.m_Class->getName(), QString("Class"));
    QCOMPARE(f.m_Class->getConnectableType(), QString("Class"));
    QCOMPARE(f.m_Class->getSelectableType(), QString("Classes"));
    QCOMPARE(f.m_Class->getSerializableName(), QString("Classes"));
    QCOMPARE(f.m_Class->getWidth(), ushort(250));
    QCOMPARE(f.m_Class->getHeight(), ushort(300));
    QVERIFY(!f.m_Class->isContentToHide());
    QCOMPARE(f.content(), QString());
}

void TestClassGraphicsItem::content()
{
    Fixture f;
    f.m_Class->setMethodsList(QList<QString>() << "run()" << "stop()");
    QCOMPARE(f.content(), QString("Methods:\nrun()\nstop()\n"));

    f.m_Class->setAttributesList(QList<QString>() << "m_isRunning");
    QCOMPARE(f.content(), QString("Methods:\nrun()\nstop()\n\n\nAttributes:\nm_isRunning\n"));

    f.m_Class->setMethodsList(QList<QString>());
    QCOMPARE(f.content(), QString("Attributes:\nm_isRunning\n"));
}

void TestClassGraphicsItem::hideContent()
{
    Fixture f;
    f.m_Class->setMethodsList(QList<QString>() << "run()");

    f.m_Class->setContentToHide(true);
    f.m_Class->refreshDisplay();
    QCOMPARE(f.content(), QString());
    // Only hidden
    QCOMPARE(f.m_Class->getMethodsList(), QList<QString>() << "run()");

    f.m_Class->setContentToHide(false);
    f.m_Class->refreshDisplay();
    QCOMPARE(f.content(), QString("Methods:\nrun()\n"));
}

void TestClassGraphicsItem::selection()
{
    Fixture f;
    ClassConfiguration& l_Config = f.m_Class->getConfig<ClassConfiguration>();
    QWidget& l_ConfigWidget = ConfigWidget::getInstance();

    // Resizing does not need any configuration
    f.m_Class->select(QPoint(885, 1000));
    QVERIFY(f.m_Class->isSelected());
    QVERIFY(!l_ConfigWidget.isAncestorOf(&l_Config));
    f.m_Class->unselect();

    f.m_Class->select(QPoint(1000, 1000));
    QVERIFY(l_ConfigWidget.isAncestorOf(&l_Config));
    f.m_Class->unselect();
    QVERIFY(!f.m_Class->isSelected());

    f.m_Class->select();
    QVERIFY(f.m_Class->isFullySelected());
    findButton(l_Config, "Cancel")->click();
    QCOMPARE(f.m_Diagram.m_changedCount, 0U);
}

void TestClassGraphicsItem::configuration()
{
    Fixture f;
    f.m_Class->setMethodsList(QList<QString>() << "run()");
    f.m_Class->setAttributesList(QList<QString>() << "m_isRunning");
    ClassConfiguration& l_Config = f.m_Class->getConfig<ClassConfiguration>();
    f.m_Class->select();
    QCOMPARE(l_Config.getName(), QString("Class"));
    QCOMPARE(l_Config.getMethods(), QList<QString>() << "run()");
    QCOMPARE(l_Config.getAttributes(), QList<QString>() << "m_isRunning");
    QVERIFY(!l_Config.isContentToHide());

    l_Config.setName("Renamed");
    l_Config.setStereotype("<<interface>>");
    l_Config.setMethods(QList<QString>() << "stop()");
    l_Config.setAttributes(QList<QString>() << "m_isStopped");
    l_Config.setContentToHide(true);
    l_Config.setColor("red");
    findButton(l_Config, "OK")->click();

    QCOMPARE(f.m_Class->getName(), QString("Renamed"));
    QCOMPARE(f.m_Class->getMethodsList(), QList<QString>() << "stop()");
    QCOMPARE(f.m_Class->getAttributesList(), QList<QString>() << "m_isStopped");
    QCOMPARE(f.m_Class->getColor(), l_Config.getColor());
    QCOMPARE(f.m_Class->getStereotype(), QString("<<interface>>"));
    QCOMPARE(f.content().trimmed(), QString("<<interface>>"));
    QCOMPARE(f.m_Diagram.m_changedCount, 1U);
}

void TestClassGraphicsItem::search()
{
    Fixture f;
    f.m_Class->setMethodsList(QList<QString>() << "run()" << "stop()");
    f.m_Class->setAttributesList(QList<QString>() << "m_isRunning");

    QCOMPARE(f.m_Class->getSearchFields(), QStringList() << "Name" << "Attributes" << "Methods" << "Stereotype");
    QCOMPARE(f.m_Class->getDataFromField("Name"), QString("Class"));
    QCOMPARE(f.m_Class->getDataFromField("Methods"), QString("run();stop();"));
    QCOMPARE(f.m_Class->getDataFromField("Attributes"), QString("m_isRunning;"));
    QCOMPARE(f.m_Class->getDataFromField("Unknown"), QString());
}

void TestClassGraphicsItem::json()
{
    Fixture f;
    f.m_Class->setMethodsList(QList<QString>() << "run()" << "stop()");
    f.m_Class->setAttributesList(QList<QString>() << "m_isRunning");
    f.m_Class->setContentToHide(true);
    const QJsonObject l_Json = f.m_Class->toJson();

    ClassGraphicsItem l_Created(l_Json);
    ClassGraphicsItem l_Loaded(QPoint(0, 0));
    l_Loaded.fromJson(l_Json);
    for( ClassGraphicsItem* i_class: {&l_Created, &l_Loaded} )
    {
        QCOMPARE(i_class->toJson(), l_Json);
        QCOMPARE(i_class->getMethodsList(), QList<QString>() << "run()" << "stop()");
        QCOMPARE(i_class->getAttributesList(), QList<QString>() << "m_isRunning");
        QVERIFY(i_class->isContentToHide());
    }
}

void TestClassGraphicsItem::jsonWithoutContent()
{
    // Those fields are optional
    Fixture f;
    QJsonObject l_Json = f.m_Class->toJson();
    l_Json.remove("Methods");
    l_Json.remove("Attributes");
    l_Json.remove("HideContent");

    ClassGraphicsItem l_Created(l_Json);
    ClassGraphicsItem l_Loaded(QPoint(0, 0));
    l_Loaded.setMethodsList(QList<QString>() << "run()");
    l_Loaded.setAttributesList(QList<QString>() << "m_isRunning");
    l_Loaded.setContentToHide(true);
    l_Loaded.fromJson(l_Json);
    for( ClassGraphicsItem* i_class: {&l_Created, &l_Loaded} )
    {
        QVERIFY(i_class->getMethodsList().isEmpty());
        QVERIFY(i_class->getAttributesList().isEmpty());
        QVERIFY(!i_class->isContentToHide());
    }
}

void TestClassGraphicsItem::stereotype()
{
    Fixture f;
    f.m_Class->setMethodsList(QList<QString>() << "run()");
    f.m_Class->setStereotype("<<interface>>");
    QCOMPARE(f.m_Class->getStereotype(), QString("<<interface>>"));
    QVERIFY(f.content().startsWith("<<interface>>\n"));
    QVERIFY(f.content().contains("run()"));
    QCOMPARE(f.m_Class->getDataFromField("Stereotype"), QString("<<interface>>"));

    // Is not part of the content
    f.m_Class->setContentToHide(true);
    f.m_Class->refreshDisplay();
    QCOMPARE(f.content().trimmed(), QString("<<interface>>"));

    ClassGraphicsItem l_Loaded(f.m_Class->toJson());
    QCOMPARE(l_Loaded.getStereotype(), QString("<<interface>>"));
}
