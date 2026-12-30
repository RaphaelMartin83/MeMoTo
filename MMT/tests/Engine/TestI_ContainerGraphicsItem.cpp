#include <TestI_ContainerGraphicsItem.h>

#include <tests/stubs/Engine/FakeItems.h>

QTEST_MAIN(TestI_ContainerGraphicsItem)

static const QPoint s_Pos(1000, 1000);

void TestI_ContainerGraphicsItem::addSetsPlan()
{
    FakeContainer l_Container(s_Pos, 400);
    l_Container.setPlan(10U);

    FakeSelectable* l_Selectable = new FakeSelectable(s_Pos, 20);
    FakeConnectable* l_Connectable = new FakeConnectable(s_Pos, 20);
    FakeContainer* l_SubContainer = new FakeContainer(s_Pos, 20);
    l_Container.addSelectable(l_Selectable);
    l_Container.addConnectable(l_Connectable);
    l_Container.addContainer(l_SubContainer);

    // Content is always in front of its container
    QCOMPARE(l_Selectable->getPlan(), 9U);
    QCOMPARE(l_Connectable->getPlan(), 9U);
    QCOMPARE(l_SubContainer->getPlan(), 9U);
    QCOMPARE(l_Container.m_resizeCount, 3U);
    QCOMPARE(int(l_Container.getAllSelectables().count()), 3);
    QVERIFY(l_Container.getAllConnectors().isEmpty());
}

void TestI_ContainerGraphicsItem::addOnLastPlan()
{
    // No plan left in front of this one
    FakeContainer l_Container(s_Pos, 400);
    l_Container.setPlan(1U);

    FakeSelectable l_Selectable(s_Pos);
    FakeConnectable l_Connectable(s_Pos);
    FakeContainer l_SubContainer(s_Pos);
    l_Container.addSelectable(&l_Selectable);
    l_Container.addConnectable(&l_Connectable);
    l_Container.addContainer(&l_SubContainer);

    QVERIFY(l_Container.getAllSelectables().isEmpty());
    QCOMPARE(l_Container.m_resizeCount, 0U);
}

void TestI_ContainerGraphicsItem::childrenFollow()
{
    FakeContainer l_Container(s_Pos, 400);
    FakeConnectable* l_Child = new FakeConnectable(QPoint(1040, 960), 20);
    l_Container.addConnectable(l_Child);

    l_Container.setPos(QPoint(2000, 3000));

    QCOMPARE(l_Child->getPos(), QPoint(2040, 2960));
}

void TestI_ContainerGraphicsItem::selectChild()
{
    FakeContainer l_Container(s_Pos, 400);
    FakeConnectable* l_Child = new FakeConnectable(QPoint(1100, 1100), 20);
    l_Container.addConnectable(l_Child);

    QVERIFY(!l_Container.selectChild(QPoint(900, 900)));
    QVERIFY(!l_Child->isSelected());

    // Nothing to unselect
    l_Container.unselectChild();
    QCOMPARE(l_Child->m_unselectCount, 0U);

    QVERIFY(l_Container.selectChild(QPoint(1105, 1095)));
    QCOMPARE(l_Child->m_SelectedAt, QList<QPoint>() << QPoint(1105, 1095));

    l_Container.unselectChild();
    QVERIFY(!l_Child->isSelected());
}

void TestI_ContainerGraphicsItem::moveChild()
{
    FakeContainer l_Container(s_Pos, 400);
    FakeConnectable* l_Child = new FakeConnectable(s_Pos, 20);
    l_Container.addConnectable(l_Child);

    // Out of the container
    l_Container.moveChild(QPoint(5000, 5000));
    QVERIFY(l_Child->m_MovedTo.isEmpty());

    l_Container.moveChild(QPoint(1100, 1100));
    QCOMPARE(l_Child->m_MovedTo, QList<QPoint>() << QPoint(1100, 1100));
}

void TestI_ContainerGraphicsItem::findRecursively()
{
    FakeContainer l_Container(s_Pos, 400);
    FakeContainer* l_SubContainer = new FakeContainer(s_Pos, 200);
    FakeConnectable* l_Child = new FakeConnectable(s_Pos, 20);
    l_Container.addContainer(l_SubContainer);
    l_Container.addConnectable(l_Child);

    I_ContainerGraphicsItem& l_Item = l_Container;
    QCOMPARE(l_Item.getSelectable("FakeContainer", l_Container.getID()), static_cast<I_Selectable*>(&l_Container));
    QCOMPARE(l_Item.getSelectable("Fake", l_Child->getID()), static_cast<I_Selectable*>(l_Child));
    QCOMPARE(l_Item.getSelectable("Fake", QUuid::createUuid()), static_cast<I_Selectable*>(nullptr));

    QCOMPARE(l_Item.getConnectable("FakeContainer", l_Container.getID()),
             static_cast<const I_Connectable*>(&l_Container));
    QCOMPARE(l_Item.getConnectable("Fake", l_Child->getID()), static_cast<const I_Connectable*>(l_Child));
    QCOMPARE(l_Item.getConnectable("Fake", QUuid::createUuid()), static_cast<const I_Connectable*>(nullptr));
}

void TestI_ContainerGraphicsItem::json()
{
    FakeContainer l_Container(s_Pos, 400);
    l_Container.addConnectable(new FakeConnectable(s_Pos, 20));

    const QJsonObject l_Json = l_Container.toJson();
    QCOMPARE(l_Json["PositionX"].toInt(), 1000);
    QCOMPARE(l_Json["Contained"].toObject()["Fakes"].toArray().count(), 1);

    FakeContainer l_Copy(QPoint(0, 0));
    l_Copy.fromJson(l_Json);
    QCOMPARE(l_Copy.getID(), l_Container.getID());
    QCOMPARE(l_Copy.getPos(), s_Pos);
}
