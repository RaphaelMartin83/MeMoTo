#include <TestTransitionGraphicsItem.h>

#include <ConfigurationContexts/TransitionConfiguration.h>
#include <GraphicsItems/TransitionGraphicsItem.h>
#include <GraphicsItems/TransitionGraphicsLabel.h>

#include <tests/stubs/Engine/ConnectedItems.h>

QTEST_MAIN(TestTransitionGraphicsItem)

typedef ConnectedItems<TransitionGraphicsItem> Fixture;

static const TransitionGraphicsLabel* label(const TransitionGraphicsItem* p_Item)
{
    return findItem<TransitionGraphicsLabel>(p_Item);
}

void TestTransitionGraphicsItem::init()
{
    Fixture f;
    QCOMPARE(f.m_Connector->getSelectableType(), QString("Transitions"));
    QCOMPARE(f.m_Connector->getSerializableName(), QString("Transitions"));
    QCOMPARE(f.m_Connector->getEvent(), QString());
    QCOMPARE(::label(f.m_Connector)->toPlainText(), QString());
    QVERIFY(!f.m_Connector->isCurved());
}

void TestTransitionGraphicsItem::label()
{
    Fixture f;
    const TransitionGraphicsLabel* l_Label = ::label(f.m_Connector);
    const qreal l_emptyWidth = l_Label->boundingRect().width();

    f.m_Connector->setEvent("event");
    QCOMPARE(l_Label->toPlainText(), QString("event"));
    f.m_Connector->setGuard("x > 0");
    QCOMPARE(l_Label->toPlainText(), QString("[x > 0]event"));
    f.m_Connector->setAction("run()");
    QCOMPARE(l_Label->toPlainText(), QString("[x > 0]event/run()"));
    // Not displayed
    f.m_Connector->setStereotype("<<stereotype>>");
    QCOMPARE(l_Label->toPlainText(), QString("[x > 0]event/run()"));

    QVERIFY(l_Label->boundingRect().width() > l_emptyWidth);
    QCOMPARE(l_Label->boundingRect().height(), 40.0);
}

void TestTransitionGraphicsItem::labelPosition_data()
{
    QTest::addColumn<int>("from");
    QTest::addColumn<QPoint>("expected");
    // To which side the text goes, from there
    QTest::addColumn<int>("widthFactor");

    QTest::newRow("left") << int(eConnectionDirection_Left) << QPoint(900, 1000) << -1;
    QTest::newRow("right") << int(eConnectionDirection_Right) << QPoint(1100, 1000) << 0;
    QTest::newRow("top") << int(eConnectionDirection_Top) << QPoint(1000, 870) << 0;
    QTest::newRow("bottom") << int(eConnectionDirection_Bottom) << QPoint(1000, 1100) << 0;
    QTest::newRow("top right") << int(eConnectionDirection_TopRight) << QPoint(1100, 900) << 0;
    QTest::newRow("bottom right") << int(eConnectionDirection_BotRight) << QPoint(1100, 1100) << 0;
}
void TestTransitionGraphicsItem::labelPosition()
{
    QFETCH(int, from);
    QFETCH(QPoint, expected);
    QFETCH(int, widthFactor);
    Fixture f(static_cast<eConnectDirection>(from));

    f.m_Connector->setEvent("event");

    const TransitionGraphicsLabel* l_Label = ::label(f.m_Connector);
    const QPointF l_Expected = QPointF(expected) + QPointF(widthFactor*l_Label->boundingRect().width(), 0);
    QCOMPARE(l_Label->pos().toPoint(), l_Expected.toPoint());
}

void TestTransitionGraphicsItem::selection()
{
    checkConnectorSelection<TransitionGraphicsItem, TransitionConfiguration>();
}

void TestTransitionGraphicsItem::autoRoute()
{
    checkConnectorAutoRoute<TransitionGraphicsItem, TransitionConfiguration>();
}

void TestTransitionGraphicsItem::configuration()
{
    Fixture f;
    f.m_Connector->setEvent("event");
    f.m_Connector->setCurved(true);
    TransitionConfiguration& l_Config = f.m_Connector->getConfig<TransitionConfiguration>();
    f.m_Connector->select();
    QCOMPARE(l_Config.getEvent(), QString("event"));
    QVERIFY(l_Config.getCurvedInfo());
    QVERIFY(l_Config.getAutoRoute());

    l_Config.setEvent("other");
    l_Config.setAction("run()");
    l_Config.setGuard("x > 0");
    l_Config.setStereotype("<<stereotype>>");
    l_Config.setCurvedInfo(false);
    findButton(l_Config, "OK")->click();

    QCOMPARE(f.m_Connector->getEvent(), QString("other"));
    QCOMPARE(f.m_Connector->getAction(), QString("run()"));
    QCOMPARE(f.m_Connector->getGuard(), QString("x > 0"));
    QCOMPARE(f.m_Connector->getStereotype(), QString("<<stereotype>>"));
    QVERIFY(!f.m_Connector->isCurved());
    QCOMPARE(f.m_Diagram.m_changedCount, 1U);
}

void TestTransitionGraphicsItem::selfTransition()
{
    // Curved by default
    Fixture f;
    const QPoint l_Top = f.m_From->handlePos(eConnectionDirection_Top);
    const QPoint l_Right = f.m_From->handlePos(eConnectionDirection_Right);
    TransitionGraphicsItem l_Self(f.m_From, f.m_From, l_Top, l_Right, &f.m_Diagram);
    TransitionGraphicsItem l_Forced(f.m_From, f.m_From, l_Top, l_Right, &f.m_Diagram,
                                    QList<QPoint>() << QPoint(1300, 700));
    TransitionGraphicsItem l_Loaded(l_Self.toJson(), &f.m_Diagram);

    QVERIFY(l_Self.isCurved());
    QVERIFY(l_Forced.isCurved());
    QVERIFY(l_Loaded.isCurved());
}

void TestTransitionGraphicsItem::reroute()
{
    checkConnectorReroute<TransitionGraphicsItem>();
}

void TestTransitionGraphicsItem::search()
{
    Fixture f;
    f.m_Connector->setEvent("event");
    f.m_Connector->setAction("run()");
    f.m_Connector->setGuard("x > 0");
    f.m_Connector->setStereotype("<<stereotype>>");

    QCOMPARE(f.m_Connector->getSearchFields(), QStringList() << "Event" << "Action" << "Guard" << "Stereotype");
    QCOMPARE(f.m_Connector->getDataFromField("Event"), QString("event"));
    QCOMPARE(f.m_Connector->getDataFromField("Action"), QString("run()"));
    QCOMPARE(f.m_Connector->getDataFromField("Guard"), QString("x > 0"));
    QCOMPARE(f.m_Connector->getDataFromField("Stereotype"), QString("<<stereotype>>"));
    QCOMPARE(f.m_Connector->getDataFromField("Unknown"), QString());
}

void TestTransitionGraphicsItem::json()
{
    Fixture f;
    f.m_Connector->setEvent("event");
    f.m_Connector->setAction("run()");
    f.m_Connector->setGuard("x > 0");
    f.m_Connector->setStereotype("<<stereotype>>");
    f.m_Connector->setCurved(true);

    TransitionGraphicsItem l_Loaded(f.m_Connector->toJson(), &f.m_Diagram);

    QCOMPARE(l_Loaded.toJson(), f.m_Connector->toJson());
    QVERIFY(l_Loaded.isCurved());
    QCOMPARE(::label(&l_Loaded)->toPlainText(), QString("[x > 0]event/run()"));
}

void TestTransitionGraphicsItem::jsonWithoutContent()
{
    Fixture f;
    QJsonObject l_Json = f.m_Connector->toJson();
    for( const char* i_field: {"Event", "Action", "Guard", "Stereotype", "RouteType"} )
    {
        l_Json.remove(i_field);
    }

    TransitionGraphicsItem l_Loaded(l_Json, &f.m_Diagram);

    QCOMPARE(l_Loaded.getPath(), f.m_Connector->getPath());
    QCOMPARE(l_Loaded.getEvent(), QString());
    QVERIFY(!l_Loaded.isCurved());
}
