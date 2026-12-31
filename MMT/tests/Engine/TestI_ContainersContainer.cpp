#include <TestI_ContainersContainer.h>

#include <tests/stubs/Engine/FakeItems.h>

QTEST_MAIN(TestI_ContainersContainer)

// A container at 1000, 1000, with a connectable in it, and another one outside
struct Fixture
{
    Fixture():
        m_Container(new FakeContainer(QPoint(1000, 1000), 400))
      , m_Inside(new FakeConnectable(QPoint(1000, 1000), 100))
      , m_Outside(new FakeConnectable(QPoint(3000, 3000), 100))
      , m_Selectable(new FakeSelectable(QPoint(5000, 5000), 100, "FakeSelectable"))
    {
        m_Root.addContainer(m_Container);
        m_Root.addConnectable(m_Inside);
        m_Root.addConnectable(m_Outside);
        m_Root.addSelectable(m_Selectable);
    }
    FakeToolListener m_Root;
    FakeContainer* m_Container;
    FakeConnectable* m_Inside;
    FakeConnectable* m_Outside;
    FakeSelectable* m_Selectable;
};

void TestI_ContainersContainer::dispatch()
{
    Fixture f;

    // Items go to the deepest container at their position
    QCOMPARE(f.m_Root.getPureContainers(), QList<I_ContainersContainer*>() << f.m_Container);
    QCOMPARE(f.m_Root.getPureConnectables(), QList<I_Connectable*>() << f.m_Outside);
    QCOMPARE(f.m_Container->getPureConnectables(), QList<I_Connectable*>() << f.m_Inside);

    FakeSelectable* l_Selectable = new FakeSelectable(QPoint(900, 900), 20);
    FakeContainer* l_SubContainer = new FakeContainer(QPoint(1100, 1100), 60);
    f.m_Root.addSelectable(l_Selectable);
    f.m_Root.addContainer(l_SubContainer);
    QCOMPARE(f.m_Container->getPureSelectables(), QList<I_Selectable*>() << l_Selectable);
    QCOMPARE(f.m_Container->getPureContainers(), QList<I_ContainersContainer*>() << l_SubContainer);

    QCOMPARE(f.m_Root.getContainerAtPos(QPoint(1000, 1000)), static_cast<I_ContainersContainer*>(f.m_Container));
    QCOMPARE(f.m_Root.getContainerAtPos(QPoint(3000, 3000)), static_cast<I_ContainersContainer*>(nullptr));
}

void TestI_ContainersContainer::connectables()
{
    Fixture f;

    QCOMPARE(f.m_Root.getAllConnectables(), QList<I_Connectable*>() << f.m_Outside << f.m_Container);
    QCOMPARE(f.m_Root.getAllConnectables(true), QList<I_Connectable*>() << f.m_Outside << f.m_Inside << f.m_Container);

    // Outside of containers
    QCOMPARE(f.m_Root.getConnectable(QPoint(3050, 3000)), static_cast<I_Connectable*>(f.m_Outside));
    // Contained one first
    QCOMPARE(f.m_Root.getConnectable(QPoint(1050, 1000)), static_cast<I_Connectable*>(f.m_Inside));
    // Then the container
    QCOMPARE(f.m_Root.getConnectable(QPoint(1190, 1000)), static_cast<I_Connectable*>(f.m_Container));
    // Too far from every handles
    QCOMPARE(f.m_Root.getConnectable(QPoint(1110, 1100)), static_cast<I_Connectable*>(nullptr));
}

void TestI_ContainersContainer::selectables()
{
    Fixture f;

    QCOMPARE(f.m_Root.getAllSelectables(),
             QList<I_Selectable*>() << f.m_Selectable << f.m_Outside << f.m_Container);
    QCOMPARE(f.m_Root.getAllSelectables(true),
             QList<I_Selectable*>() << f.m_Selectable << f.m_Outside << f.m_Container << f.m_Inside);
}

void TestI_ContainersContainer::childSelected()
{
    Fixture f;
    QCOMPARE(f.m_Root.getChildSelected(), static_cast<I_Selectable*>(nullptr));

    // From the last found to the first
    f.m_Inside->select();
    QCOMPARE(f.m_Root.getChildSelected(), static_cast<I_Selectable*>(f.m_Inside));
    f.m_Container->select();
    QCOMPARE(f.m_Root.getChildSelected(), static_cast<I_Selectable*>(f.m_Container));
    f.m_Outside->select();
    QCOMPARE(f.m_Root.getChildSelected(), static_cast<I_Selectable*>(f.m_Outside));
    f.m_Selectable->select();
    QCOMPARE(f.m_Root.getChildSelected(), static_cast<I_Selectable*>(f.m_Selectable));
}

void TestI_ContainersContainer::deleteSelectedChild_data()
{
    QTest::addColumn<int>("selected");
    QTest::addColumn<int>("remaining");

    QTest::newRow("nothing") << -1 << 4;
    QTest::newRow("selectable") << 0 << 3;
    QTest::newRow("connectable") << 1 << 3;
    QTest::newRow("container and its content") << 2 << 2;
    QTest::newRow("content of a container") << 3 << 3;
}
void TestI_ContainersContainer::deleteSelectedChild()
{
    QFETCH(int, selected);
    QFETCH(int, remaining);
    Fixture f;
    if( -1 != selected )
    {
        f.m_Root.getAllSelectables(true)[selected]->select();
    }

    f.m_Root.deleteSelectedChild();

    QCOMPARE(int(f.m_Root.getAllSelectables(true).count()), remaining);
    QCOMPARE(f.m_Root.getChildSelected(), static_cast<I_Selectable*>(nullptr));
}

void TestI_ContainersContainer::isItYourChild()
{
    Fixture f;
    FakeConnectable l_Stranger(QPoint(0, 0));

    QVERIFY(f.m_Root.isItYourChild(f.m_Outside));
    QVERIFY(f.m_Root.isItYourChild(f.m_Container));
    QVERIFY(f.m_Root.isItYourChild(f.m_Inside));
    QVERIFY(!f.m_Root.isItYourChild(&l_Stranger));
}

void TestI_ContainersContainer::ownership()
{
    unsigned int l_deleteCount = 0U;
    {
        Fixture f;
        f.m_Inside->m_DeleteCount = &l_deleteCount;
        f.m_Container->m_DeleteCount = &l_deleteCount;
        f.m_Outside->m_DeleteCount = &l_deleteCount;
        f.m_Selectable->m_DeleteCount = &l_deleteCount;

        f.m_Root.deleteContainerAt(0U);
        QCOMPARE(l_deleteCount, 2U);
        f.m_Root.clearAll();
        QCOMPARE(l_deleteCount, 4U);
        QVERIFY(f.m_Root.getAllSelectables(true).isEmpty());

        FakeContainer* l_Container = new FakeContainer(QPoint(1000, 1000));
        l_Container->m_DeleteCount = &l_deleteCount;
        f.m_Root.addContainer(l_Container);
        f.m_Root.clearAll();
        QCOMPARE(l_deleteCount, 5U);

        FakeSelectable* l_Selectable = new FakeSelectable(QPoint(1000, 1000));
        l_Selectable->m_DeleteCount = &l_deleteCount;
        f.m_Root.addSelectable(l_Selectable);
    }
    // Last one has been deleted with the container
    QCOMPARE(l_deleteCount, 6U);
}

void TestI_ContainersContainer::json()
{
    Fixture f;
    f.m_Root.addContainer(new FakeContainer(QPoint(7000, 7000)));

    const QJsonObject l_Json = f.m_Root.toJson();

    const QJsonArray l_Containers = l_Json["FakeContainers"].toArray();
    QCOMPARE(l_Containers.count(), 2);
    QCOMPARE(l_Json["Fakes"].toArray().count(), 1);
    // Content is into its container
    const QJsonObject l_Contained = l_Containers[0].toObject()["Contained"].toObject();
    QCOMPARE(l_Contained["Fakes"].toArray()[0].toObject()["ID"].toString(), f.m_Inside->getID().toString());
    QVERIFY(l_Containers[1].toObject()["Contained"].toObject().isEmpty());
}
