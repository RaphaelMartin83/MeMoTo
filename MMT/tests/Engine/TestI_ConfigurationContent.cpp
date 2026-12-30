#include <TestI_ConfigurationContent.h>

#include <GraphicsItems/StateGraphicsItem.h>
#include <ToolBoxScenes/SMToolBoxScene.h>

#include <tests/stubs/Engine/FakeDiagram.h>
#include <tests/stubs/Engine/FakeItems.h>

QTEST_MAIN(TestI_ConfigurationContent)

class FakeContent: public I_ConfigurationContent
{
public:
    virtual void setFocusOnFirstZone() {}
    virtual void OKPressed() { m_okCount++; }

    unsigned int m_okCount = 0U;
};

void TestI_ConfigurationContent::keyboard()
{
    FakeContent l_Content;

    QTest::keyClick(&l_Content, Qt::Key_Enter);
    QCOMPARE(l_Content.m_okCount, 1U);
    QTest::keyClick(&l_Content, Qt::Key_Return);
    QCOMPARE(l_Content.m_okCount, 2U);

    // Everything else is left to the main window
    QKeyEvent l_Event(QEvent::KeyPress, Qt::Key_F1, Qt::NoModifier);
    l_Content.keyPressEvent(&l_Event);
    QVERIFY(!l_Event.isAccepted());
    QCOMPARE(l_Content.m_okCount, 2U);
}

void TestI_ConfigurationContent::listener()
{
    I_Configurable* const l_None = nullptr;
    FakeDiagram<SMToolBoxScene> l_Diagram;
    StateGraphicsItem* l_State = new StateGraphicsItem(QPoint(1000, 1000));
    FakeSelectable* l_NotConfigurable = new FakeSelectable(QPoint(3000, 3000));
    l_Diagram.addContainer(l_State);
    l_Diagram.addSelectable(l_NotConfigurable);

    FakeContent l_Content;
    l_Content.registerDiagram(nullptr);
    QCOMPARE(l_Content.getListener(), l_None);

    l_Content.registerDiagram(&l_Diagram);
    l_Content.setListener(l_State->getSelectableType(), l_State->getID());
    QCOMPARE(l_Content.getListener(), static_cast<I_Configurable*>(l_State));

    l_Content.setListener(l_NotConfigurable->getSelectableType(), l_NotConfigurable->getID());
    QCOMPARE(l_Content.getListener(), l_None);

    // The item is not in the diagram anymore
    l_Content.setListener(l_State->getSelectableType(), l_State->getID());
    l_Diagram.clearAll();
    QCOMPARE(l_Content.getListener(), l_None);
}

void TestI_ConfigurationContent::width()
{
    FakeContent l_Content;
    QCOMPARE(l_Content.getWidth(), 200U);
    l_Content.setWidth(300U);
    QCOMPARE(l_Content.getWidth(), 300U);
}
