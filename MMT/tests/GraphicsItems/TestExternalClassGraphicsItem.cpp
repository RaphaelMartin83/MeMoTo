#include <TestExternalClassGraphicsItem.h>

#include <QTemporaryDir>

#include <CommonGraphics/ConfigWidget.h>
#include <ConfigurationContexts/ExternalClassConfiguration.h>
#include <Engine/MeMoToLoader.h>
#include <GraphicsItems/ClassGraphicsItem.h>
#include <GraphicsItems/ExternalClassGraphicsItem.h>
#include <MeMoToApplication.h>

#include <tests/stubs/Engine/ConnectedItems.h>

QTEST_MAIN(TestExternalClassGraphicsItem)

// Another diagram, saved on the disk, with a class called Engine
struct Fixture
{
    Fixture(): m_Class(new ExternalClassGraphicsItem(QPoint(1000, 1000)))
    {
        ClassGraphicsItem l_Other(QPoint(1000, 1000));
        ClassGraphicsItem l_Engine(QPoint(2000, 1000));
        l_Engine.setName("Engine");
        l_Engine.setMethodsList(QList<QString>() << "run()");
        l_Engine.setAttributesList(QList<QString>() << "m_isRunning");

        QJsonObject l_Diagram;
        l_Diagram.insert(l_Engine.getSerializableName(), QJsonArray() << l_Other.toJson() << l_Engine.toJson());
        QJsonObject l_Json;
        l_Json.insert("ClassDiagram", l_Diagram);
        QFile l_File(m_Dir.filePath(fileName()));
        MeMoToLoader::saveToFile(l_File, l_Json);

        m_Class->registerDiagramContainer(&m_Diagram);
        m_Diagram.addContainer(m_Class);
    }
    static QString fileName() { return QString("Engine") + MeMoToApplication::FileExtension(); }

    QTemporaryDir m_Dir;
    FakeDiagram<SMToolBoxScene> m_Diagram;
    ExternalClassGraphicsItem* m_Class;
};

void TestExternalClassGraphicsItem::init()
{
    Fixture f;
    QCOMPARE(f.m_Class->getName(), QString("ExtClass"));
    QCOMPARE(f.m_Class->getConnectableType(), QString("ExternalClass"));
    QCOMPARE(f.m_Class->getSelectableType(), QString("ExternalClass"));
    QCOMPARE(f.m_Class->getSerializableName(), QString("ExternalClass"));
    QCOMPARE(f.m_Class->getColor(), QColor(Qt::yellow));
    QCOMPARE(f.m_Class->getRoot(), QString());
    QCOMPARE(f.m_Class->getPath(), QString());
}

void TestExternalClassGraphicsItem::loadsContentFromFile()
{
    Fixture f;
    f.m_Class->setName("Engine");
    f.m_Class->setRootAndPath(f.m_Dir.path(), f.fileName());
    QCOMPARE(QFileInfo(f.m_Class->getResolvedFullPath()), QFileInfo(f.m_Dir.filePath(f.fileName())));

    f.m_Class->refreshDisplay();

    QCOMPARE(f.m_Class->getMethodsList(), QList<QString>() << "run()");
    QCOMPARE(f.m_Class->getAttributesList(), QList<QString>() << "m_isRunning");
}

void TestExternalClassGraphicsItem::keepsContentOnInvalidFile()
{
    Fixture f;
    f.m_Class->setName("Engine");
    f.m_Class->setRootAndPath(f.m_Dir.path(), f.fileName());
    f.m_Class->refreshDisplay();

    QFile l_File(f.m_Dir.filePath(f.fileName()));
    QVERIFY(l_File.open(QIODevice::WriteOnly));
    l_File.write("{ oops");
    l_File.close();
    f.m_Class->refreshDisplay();

    QCOMPARE(f.m_Class->getMethodsList(), QList<QString>() << "run()");
}

void TestExternalClassGraphicsItem::unknownClass()
{
    Fixture f;
    f.m_Class->setName("NotInTheFile");
    f.m_Class->setRootAndPath(f.m_Dir.path(), f.fileName());
    f.m_Class->refreshDisplay();
    QVERIFY(f.m_Class->getMethodsList().isEmpty());

    f.m_Class->setRootAndPath(f.m_Dir.path(), "missing" + f.fileName());
    f.m_Class->refreshDisplay();
    QVERIFY(f.m_Class->getMethodsList().isEmpty());

    // Not a class diagram
    QFile l_File(f.m_Dir.filePath("other" + f.fileName()));
    MeMoToLoader::saveToFile(l_File, QJsonObject());
    f.m_Class->setRootAndPath(f.m_Dir.path(), "other" + f.fileName());
    f.m_Class->refreshDisplay();
    QVERIFY(f.m_Class->getMethodsList().isEmpty());
}

void TestExternalClassGraphicsItem::selection()
{
    Fixture f;
    ExternalClassConfiguration& l_Config = f.m_Class->getConfig<ExternalClassConfiguration>();
    QWidget& l_ConfigWidget = ConfigWidget::getInstance();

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
}

void TestExternalClassGraphicsItem::configuration()
{
    Fixture f;
    ExternalClassConfiguration& l_Config = f.m_Class->getConfig<ExternalClassConfiguration>();
    f.m_Class->select();
    QCOMPARE(l_Config.getName(), QString("ExtClass"));

    l_Config.setName("Engine");
    l_Config.setRoot(f.m_Dir.path());
    l_Config.setPath(f.fileName());
    l_Config.setContentToHide(true);
    findButton(l_Config, "OK")->click();

    QCOMPARE(f.m_Class->getName(), QString("Engine"));
    QCOMPARE(f.m_Class->getRoot(), f.m_Dir.path());
    QCOMPARE(f.m_Class->getPath(), f.fileName());
    QVERIFY(f.m_Class->isContentToHide());
    // Loaded at once
    QCOMPARE(f.m_Class->getMethodsList(), QList<QString>() << "run()");
    QCOMPARE(f.m_Diagram.m_changedCount, 1U);
}

void TestExternalClassGraphicsItem::json()
{
    Fixture f;
    f.m_Class->setName("Engine");
    f.m_Class->setRootAndPath(f.m_Dir.path(), f.fileName());
    f.m_Class->refreshDisplay();
    const QJsonObject l_Json = f.m_Class->toJson();
    // Content stays in the other file
    QVERIFY(!l_Json.contains("Methods"));
    QVERIFY(!l_Json.contains("Attributes"));

    ExternalClassGraphicsItem l_Created(l_Json);
    ExternalClassGraphicsItem l_Loaded(QPoint(0, 0));
    l_Loaded.fromJson(l_Json);
    for( ExternalClassGraphicsItem* i_class: {&l_Created, &l_Loaded} )
    {
        QCOMPARE(i_class->toJson(), l_Json);
        QCOMPARE(i_class->getMethodsList(), QList<QString>() << "run()");
    }
}

void TestExternalClassGraphicsItem::jsonWithoutPath()
{
    Fixture f;
    QJsonObject l_Json = f.m_Class->toJson();
    l_Json.remove("Root");
    l_Json.remove("Path");

    f.m_Class->setRootAndPath("root", "path");
    f.m_Class->fromJson(l_Json);
    QCOMPARE(f.m_Class->getRoot(), QString());
    QCOMPARE(f.m_Class->getPath(), QString());
}
