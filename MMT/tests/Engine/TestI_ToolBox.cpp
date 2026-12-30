#include <TestI_ToolBox.h>

#include <Engine/I_ToolBox.h>

#include <tests/stubs/Engine/FakeItems.h>

QTEST_MAIN(TestI_ToolBox)

class FakeTool: public I_Tool
{
public:
    virtual void use(const QJsonObject&, I_ToolListener*) {}
    virtual void use(QPoint p_Pos, I_ToolListener* p_Target, Qt::MouseButtons p_How)
    {
        m_Pos = p_Pos;
        m_Target = p_Target;
        m_How = p_How;
    }
    virtual void paste(const QJsonObject&, QPoint, I_ToolListener*, QUuid* = nullptr, QUuid* = nullptr) {}
    virtual QString getItemName() const { return "FakeTool"; }
    virtual bool createsContainers() const { return false; }
    virtual bool createsConnectors() const { return false; }

    QPoint m_Pos;
    I_ToolListener* m_Target = nullptr;
    Qt::MouseButtons m_How;
};

class FakeToolBox: public I_ToolBox
{
public:
    FakeToolBox() { m_List << &m_Tools[0] << &m_Tools[1] << &m_Tools[2]; }
    virtual unsigned short getToolsQuantity() const { return 3U; }
    virtual const QList<I_Tool*>& getToolsList() const { return m_List; }

    using I_ToolBox::informToolChanged;

    FakeTool m_Tools[3U];
private:
    QList<I_Tool*> m_List;
};

void TestI_ToolBox::selectByID()
{
    FakeToolListener l_Listener;
    FakeToolBox l_ToolBox;
    l_ToolBox.registerToolBoxListener(&l_Listener);
    QCOMPARE(l_ToolBox.getCurrentToolID(), ushort(0));

    l_ToolBox.selectByID(1U);
    QCOMPARE(l_ToolBox.getCurrentToolID(), ushort(1));
    QCOMPARE(l_Listener.m_toolChangedCount, 1U);

    // Not a change
    l_ToolBox.selectByID(1U);
    QCOMPARE(l_Listener.m_toolChangedCount, 1U);

    // Limited to the last tool
    l_ToolBox.selectByID(12U);
    QCOMPARE(l_ToolBox.getCurrentToolID(), ushort(2));
    QCOMPARE(l_Listener.m_toolChangedCount, 2U);
    l_ToolBox.selectByID(13U);
    QCOMPARE(l_Listener.m_toolChangedCount, 2U);

    l_ToolBox.informToolChanged();
    QCOMPARE(l_Listener.m_toolChangedCount, 3U);
}

void TestI_ToolBox::useTool()
{
    FakeToolListener l_Listener;
    FakeToolBox l_ToolBox;
    l_ToolBox.registerToolBoxListener(&l_Listener);
    l_ToolBox.selectByID(1U);

    l_ToolBox.useTool(QPoint(12, 34), Qt::RightButton);

    QCOMPARE(l_ToolBox.m_Tools[1U].m_Pos, QPoint(12, 34));
    QCOMPARE(l_ToolBox.m_Tools[1U].m_Target, static_cast<I_ToolListener*>(&l_Listener));
    QCOMPARE(l_ToolBox.m_Tools[1U].m_How, Qt::MouseButtons(Qt::RightButton));
    QCOMPARE(l_ToolBox.m_Tools[0U].m_Target, static_cast<I_ToolListener*>(nullptr));
}

void TestI_ToolBox::withoutListener()
{
    FakeToolBox l_ToolBox;
    l_ToolBox.selectByID(1U);
    l_ToolBox.selectByID(12U);
    l_ToolBox.informToolChanged();
    QCOMPARE(l_ToolBox.getCurrentToolID(), ushort(2));
}
