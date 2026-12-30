#include <TestI_Undoable.h>

#include <tests/stubs/Engine/FakeItems.h>

QTEST_MAIN(TestI_Undoable)

// Its whole state is a number
class Counter: public FakeToolListener
{
public:
    virtual QJsonObject toJson() const
    {
        QJsonObject l_Ret;
        l_Ret.insert("Value", m_value);
        return l_Ret;
    }
    virtual void fromJson(const QJsonObject& p_Json) { m_value = p_Json["Value"].toInt(); }

    void change(int p_Value)
    {
        m_value = p_Value;
        this->saveUndoState();
    }

    int m_value = 0;
};

void TestI_Undoable::undoRedo()
{
    Counter l_Counter;

    // Nothing to do yet
    l_Counter.undo();
    l_Counter.redo();
    QCOMPARE(l_Counter.m_value, 0);

    l_Counter.change(1);
    l_Counter.change(2);

    l_Counter.undo();
    QCOMPARE(l_Counter.m_value, 1);
    l_Counter.redo();
    QCOMPARE(l_Counter.m_value, 2);
    // Already on the last change
    l_Counter.redo();
    QCOMPARE(l_Counter.m_value, 2);

    // Down to the initial (empty) state, not further
    for( int i_undo = 0; i_undo < 5; i_undo++ )
    {
        l_Counter.undo();
    }
    QCOMPARE(l_Counter.m_value, 0);
    l_Counter.redo();
    QCOMPARE(l_Counter.m_value, 1);
}

void TestI_Undoable::newChangeDropsRedo()
{
    Counter l_Counter;
    l_Counter.change(1);
    l_Counter.change(2);
    l_Counter.undo();
    l_Counter.change(3);

    l_Counter.redo();
    QCOMPARE(l_Counter.m_value, 3);
    l_Counter.undo();
    QCOMPARE(l_Counter.m_value, 1);
}

void TestI_Undoable::limitedHistory()
{
    // Makes the circular buffer wrap several times
    Counter l_Counter;
    const int l_Last = 3 * UNDO_STACK_SIZE;
    for( int i_change = 1; i_change <= l_Last; i_change++ )
    {
        l_Counter.change(i_change);
    }

    for( int i_undo = 1; i_undo < UNDO_STACK_SIZE; i_undo++ )
    {
        l_Counter.undo();
        QCOMPARE(l_Counter.m_value, l_Last - i_undo);
    }
    // History is full
    l_Counter.undo();
    QCOMPARE(l_Counter.m_value, l_Last - UNDO_STACK_SIZE + 1);

    for( int i_redo = UNDO_STACK_SIZE - 2; i_redo >= 0; i_redo-- )
    {
        l_Counter.redo();
        QCOMPARE(l_Counter.m_value, l_Last - i_redo);
    }
}
