#include <TestI_ConnectableContainer.h>

#include <tests/stubs/Engine/FakeItems.h>

QTEST_MAIN(TestI_ConnectableContainer)

class FakeConnectableContainer: public I_ConnectableContainer
{
public:
    ~FakeConnectableContainer() { this->clearAll(); }
    virtual QList<I_Connector*> getAllConnectors() const { return m_Connectors; }
    virtual void fromJson(const QJsonObject&) {}
    virtual QString getSerializableName() const { return "FakeConnectableContainer"; }

    QList<I_Connector*> m_Connectors;
};

// One selectable and one connectable, far from each other
struct Fixture
{
    Fixture():
        m_Selectable(new FakeSelectable(QPoint(1000, 1000), 200, "Selectable"))
      , m_Connectable(new FakeConnectable(QPoint(2000, 2000), 200, "Connectable"))
    {
        m_Container.addSelectable(m_Selectable);
        m_Container.addConnectable(m_Connectable);
    }
    FakeConnectableContainer m_Container;
    FakeSelectable* m_Selectable;
    FakeConnectable* m_Connectable;
};

static I_Selectable* const s_NoSelectable = nullptr;
static I_Connectable* const s_NoConnectable = nullptr;
static const I_Connectable* const s_NoConstConnectable = nullptr;

void TestI_ConnectableContainer::add()
{
    Fixture f;

    QCOMPARE(f.m_Container.getPureSelectables(), QList<I_Selectable*>() << f.m_Selectable);
    QCOMPARE(f.m_Container.getPureConnectables(), QList<I_Connectable*>() << f.m_Connectable);
    // A connectable is also a selectable
    QCOMPARE(f.m_Container.getAllSelectables(), QList<I_Selectable*>() << f.m_Selectable << f.m_Connectable);
    QCOMPARE(f.m_Container.getAllConnectables(), QList<I_Connectable*>() << f.m_Connectable);
    QCOMPARE(f.m_Container.getSelectableAt(0U), static_cast<I_Selectable*>(f.m_Selectable));
    QCOMPARE(f.m_Container.getConnectableAt(0U), static_cast<I_Connectable*>(f.m_Connectable));
}

void TestI_ConnectableContainer::findByID()
{
    Fixture f;

    QCOMPARE(f.m_Container.getSelectableFromTypeAndID("Selectable", f.m_Selectable->getID()),
             static_cast<I_Selectable*>(f.m_Selectable));
    QCOMPARE(f.m_Container.getSelectableFromTypeAndID("Connectable", f.m_Connectable->getID()),
             static_cast<I_Selectable*>(f.m_Connectable));
    QCOMPARE(f.m_Container.getSelectableFromTypeAndID("Selectable", f.m_Connectable->getID()), s_NoSelectable);

    QCOMPARE(f.m_Container.getConnectableFromTypeAndID("Connectable", f.m_Connectable->getID()),
             static_cast<const I_Connectable*>(f.m_Connectable));
    QCOMPARE(f.m_Container.getConnectableFromTypeAndID("Connectable", QUuid::createUuid()), s_NoConstConnectable);
}

void TestI_ConnectableContainer::idOverride()
{
    // Pasted items get a new ID, their connectors still refer to the old one
    Fixture f;
    const QUuid l_OldID = QUuid::createUuid();

    f.m_Container.addIDOverride(l_OldID, f.m_Connectable->getID());
    QCOMPARE(f.m_Container.getConnectableFromTypeAndID("Connectable", l_OldID),
             static_cast<const I_Connectable*>(f.m_Connectable));

    f.m_Container.clearIDOverrides();
    QCOMPARE(f.m_Container.getConnectableFromTypeAndID("Connectable", l_OldID), s_NoConstConnectable);
}

void TestI_ConnectableContainer::findByPosition()
{
    Fixture f;

    QCOMPARE(f.m_Container.getSelectable(QPoint(1050, 950)), static_cast<I_Selectable*>(f.m_Selectable));
    QCOMPARE(f.m_Container.getSelectable(QPoint(2050, 1950)), static_cast<I_Selectable*>(f.m_Connectable));
    QCOMPARE(f.m_Container.getSelectable(QPoint(1500, 1500)), s_NoSelectable);
}

void TestI_ConnectableContainer::lowestPlanWins()
{
    Fixture f;
    FakeSelectable* l_Front = new FakeSelectable(QPoint(1000, 1000));
    FakeConnectable* l_FrontConnectable = new FakeConnectable(QPoint(2000, 2000));
    f.m_Container.addSelectable(l_Front);
    f.m_Container.addConnectable(l_FrontConnectable);
    f.m_Selectable->setPlan(10U);
    f.m_Connectable->setPlan(10U);
    l_Front->setPlan(5U);
    l_FrontConnectable->setPlan(5U);

    QCOMPARE(f.m_Container.getSelectable(QPoint(1000, 1000)), static_cast<I_Selectable*>(l_Front));
    QCOMPARE(f.m_Container.getConnectable(QPoint(2100, 2000)), static_cast<I_Connectable*>(l_FrontConnectable));
    QCOMPARE(f.m_Container.selectConnectable(QPoint(2095, 2000), eConnectionPoint_From),
             static_cast<I_Connectable*>(l_FrontConnectable));

    l_Front->setPlan(20U);
    QCOMPARE(f.m_Container.getSelectable(QPoint(1000, 1000)), static_cast<I_Selectable*>(f.m_Selectable));
}

void TestI_ConnectableContainer::connectableByPosition()
{
    Fixture f;

    // Only next to its handles, even outside of the item
    QCOMPARE(f.m_Container.getConnectable(QPoint(2130, 2000)), static_cast<I_Connectable*>(f.m_Connectable));
    QCOMPARE(f.m_Container.getConnectable(QPoint(2000, 2000)), s_NoConnectable);
    // Selectables do not connect
    QCOMPARE(f.m_Container.getConnectable(QPoint(1100, 1000)), s_NoConnectable);
}

void TestI_ConnectableContainer::selectConnectable()
{
    Fixture f;

    QCOMPARE(f.m_Container.selectConnectable(QPoint(1910, 2000), eConnectionPoint_From),
             static_cast<I_Connectable*>(f.m_Connectable));
    QCOMPARE(f.m_Connectable->getSelectedConnectionPositionFrom(), QPoint(1900, 2000));

    // Into the item, but too far from the handles
    QCOMPARE(f.m_Container.selectConnectable(QPoint(2000, 2000), eConnectionPoint_From), s_NoConnectable);
    // Nothing there
    QCOMPARE(f.m_Container.selectConnectable(QPoint(1500, 1500), eConnectionPoint_From), s_NoConnectable);
}

void TestI_ConnectableContainer::deletion()
{
    unsigned int l_deleteCount = 0U;
    Fixture f;
    f.m_Selectable->m_DeleteCount = &l_deleteCount;
    f.m_Connectable->m_DeleteCount = &l_deleteCount;

    f.m_Container.deleteSelectableAt(0U);
    QCOMPARE(l_deleteCount, 1U);
    QVERIFY(f.m_Container.getPureSelectables().isEmpty());

    f.m_Container.deleteConnectableAt(0U);
    QCOMPARE(l_deleteCount, 2U);
    QVERIFY(f.m_Container.getAllSelectables().isEmpty());
}

void TestI_ConnectableContainer::child()
{
    Fixture f;
    FakeConnectable l_Stranger(QPoint(0, 0));

    QVERIFY(f.m_Container.isItYourChild(f.m_Connectable));
    QVERIFY(!f.m_Container.isItYourChild(&l_Stranger));
}

void TestI_ConnectableContainer::selectionCoordinates()
{
    Fixture f;
    QCOMPARE(f.m_Container.getSelectionCoord(), QPoint());

    f.m_Selectable->select();
    QCOMPARE(f.m_Container.getSelectionCoord(), QPoint(1000, 1000));

    // Middle of the whole selection
    f.m_Connectable->select();
    QCOMPARE(f.m_Container.getSelectionCoord(), QPoint(1500, 1500));
}

void TestI_ConnectableContainer::currentSelected()
{
    Fixture f;
    f.m_Selectable->m_isPartlySelected = true;
    f.m_Connectable->m_isFullySelected = true;

    QCOMPARE(f.m_Container.getCurrentSelected(), QList<I_Selectable*>() << f.m_Connectable);
    QCOMPARE(f.m_Container.getCurrentSelected(false), QList<I_Selectable*>() << f.m_Selectable << f.m_Connectable);
}

void TestI_ConnectableContainer::unselectAll()
{
    Fixture f;
    f.m_Selectable->select();
    f.m_Connectable->select();

    f.m_Container.unselectAll();

    QVERIFY(f.m_Container.getCurrentSelected(false).isEmpty());
}

void TestI_ConnectableContainer::fromConnectable()
{
    Fixture f;
    QCOMPARE(f.m_Container.getFromConnectable(), s_NoConstConnectable);

    f.m_Container.setFromConnectable(f.m_Connectable);
    QCOMPARE(f.m_Container.getFromConnectable(), static_cast<const I_Connectable*>(f.m_Connectable));

    f.m_Container.setFromConnectable(nullptr);
    QCOMPARE(f.m_Container.getFromConnectable(), s_NoConstConnectable);
}

void TestI_ConnectableContainer::reroute()
{
    Fixture f;
    FakeConnector l_UpToDate((QPoint()));
    FakeConnector l_Outdated((QPoint()));
    l_Outdated.m_needReroute = true;
    f.m_Container.m_Connectors << &l_UpToDate << &l_Outdated;

    f.m_Container.rerouteConnectableConnections(f.m_Connectable);

    QCOMPARE(l_UpToDate.m_rerouteCount, 0U);
    QCOMPARE(l_Outdated.m_rerouteCount, 1U);
}

void TestI_ConnectableContainer::json()
{
    Fixture f;
    f.m_Container.addSelectable(new FakeSelectable(QPoint(0, 0), 200, "Selectable"));
    f.m_Container.addConnectable(new FakeConnectable(QPoint(0, 0), 200, "Connectable"));

    const QJsonObject l_Json = f.m_Container.toJson();

    // Items are sorted by type
    QCOMPARE(l_Json.keys(), QStringList() << "Connectables" << "Selectables");
    QCOMPARE(l_Json["Selectables"].toArray().count(), 2);
    QCOMPARE(l_Json["Connectables"].toArray().count(), 2);
    QCOMPARE(l_Json["Selectables"].toArray()[0].toObject()["ID"].toString(), f.m_Selectable->getID().toString());
}
