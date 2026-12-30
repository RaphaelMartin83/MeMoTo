#ifndef CONNECTEDITEMS_H
#define CONNECTEDITEMS_H

// Two items of a diagram and the connector to test between them, with what is common to every
// kind of connector

#include <CommonGraphics/ConfigWidget.h>
#include <QtTest>

#include <ToolBoxScenes/SMToolBoxScene.h>

#include <tests/stubs/Engine/FakeDiagram.h>
#include <tests/stubs/Engine/FakeItems.h>
#include <tests/stubs/WidgetFinder.h>

template <class CONNECTOR> struct ConnectedItems
{
    ConnectedItems(eConnectDirection p_From = eConnectionDirection_Right,
                   eConnectDirection p_To = eConnectionDirection_Left):
        m_From(new FakeConnectable(QPoint(1000, 1000)))
      , m_To(new FakeConnectable(QPoint(2000, 1000)))
    {
        m_From->m_Name = "Origin";
        m_To->m_Name = "Destination";
        m_Diagram.addConnectable(m_From);
        m_Diagram.addConnectable(m_To);
        m_Connector = new CONNECTOR(m_From, m_To, m_From->handlePos(p_From), m_To->handlePos(p_To), &m_Diagram);
        this->add(m_Connector);
    }
    void add(CONNECTOR* p_Connector)
    {
        p_Connector->registerDiagramContainer(&m_Diagram);
        m_Diagram.addConnector(p_Connector);
    }

    // Selecting the connector anywhere but on its ends or corners opens its configuration
    QPoint middle() const { return QPoint(1500, 1000); }

    FakeDiagram<SMToolBoxScene> m_Diagram;
    FakeConnectable* m_From;
    FakeConnectable* m_To;
    CONNECTOR* m_Connector;
};

// Returns the first item of the given type into a group
template <class ITEM> ITEM* findItem(const QGraphicsItem* p_Group)
{
    for( QGraphicsItem* i_child: p_Group->childItems() )
    {
        ITEM* l_Item = dynamic_cast<ITEM*>(i_child);
        if( nullptr != l_Item )
        {
            return l_Item;
        }
    }
    return nullptr;
}

template <class CONNECTOR, class CONFIGURATION> void checkConnectorSelection()
{
    ConnectedItems<CONNECTOR> f;
    QWidget& l_ConfigWidget = ConfigWidget::getInstance();
    CONFIGURATION& l_Config = f.m_Connector->template getConfig<CONFIGURATION>();

    // One end only
    f.m_Connector->select(f.m_From->handlePos(eConnectionDirection_Right));
    QVERIFY(f.m_Connector->isSelected());
    QVERIFY(!f.m_Connector->isFullySelected());
    QVERIFY(!l_ConfigWidget.isAncestorOf(&l_Config));
    f.m_Connector->unselect();
    QVERIFY(!f.m_Connector->isSelected());

    f.m_Connector->select(f.middle());
    QVERIFY(f.m_Connector->isFullySelected());
    QVERIFY(l_ConfigWidget.isAncestorOf(&l_Config));
    QCOMPARE(l_Config.getListener(), static_cast<I_Configurable*>(f.m_Connector));
    f.m_Connector->unselect();
    QVERIFY(!f.m_Connector->isSelected());

    f.m_Connector->select();
    QVERIFY(f.m_Connector->isFullySelected());
    findButton(l_Config, "Cancel")->click();
    QCOMPARE(f.m_Diagram.m_changedCount, 0U);
}

template <class CONNECTOR, class CONFIGURATION> void checkConnectorAutoRoute()
{
    ConnectedItems<CONNECTOR> f;
    const QList<QPoint> l_AutoPath = f.m_Connector->getPath();
    CONNECTOR* l_Forced = new CONNECTOR(f.m_From, f.m_To, l_AutoPath.first(), l_AutoPath.last(), &f.m_Diagram,
                                        QList<QPoint>() << QPoint(1500, 1300));
    f.add(l_Forced);
    CONFIGURATION& l_Config = l_Forced->template getConfig<CONFIGURATION>();
    QVERIFY(l_Forced->getPathIsForced());

    // Nothing modified: keeps its path
    l_Forced->select();
    QVERIFY(!l_Config.getAutoRoute());
    findButton(l_Config, "OK")->click();
    QCOMPARE(int(l_Forced->getPath().count()), 3);
    QCOMPARE(f.m_Diagram.m_changedCount, 1U);

    l_Forced->select();
    l_Config.setAutoRoute(true);
    findButton(l_Config, "OK")->click();
    QVERIFY(!l_Forced->getPathIsForced());
    QCOMPARE(l_Forced->getPath(), l_AutoPath);
    QCOMPARE(f.m_Diagram.m_changedCount, 2U);
}

template <class CONNECTOR> void checkConnectorReroute()
{
    ConnectedItems<CONNECTOR> f;
    QVERIFY(!f.m_Connector->needReroute());

    f.m_To->move(QPoint(2000, 1400));
    QVERIFY(f.m_Connector->needReroute());
    f.m_Connector->reroute();

    QVERIFY(!f.m_Connector->needReroute());
    QCOMPARE(f.m_Connector->getPath().last(), QPoint(1900, 1400));
}

#endif // CONNECTEDITEMS_H
