#include <TestConfigList.h>

#include <CommonGraphics/ConfigList.h>

QTEST_MAIN(TestConfigList)

void TestConfigList::dragAndDrop()
{
    ConfigList l_List(this);
    QCOMPARE(l_List.dragDropMode(), QAbstractItemView::InternalMove);
}

void TestConfigList::escape()
{
    m_escapeCount = 0U;
    ConfigList l_List(this);
    QTest::keyClick(&l_List, Qt::Key_Escape);
    QCOMPARE(m_escapeCount, 1U);

    // Nobody to tell, nothing happens
    ConfigList l_ListWithoutListener(nullptr);
    QTest::keyClick(&l_ListWithoutListener, Qt::Key_Escape);
    QCOMPARE(m_escapeCount, 1U);
}

void TestConfigList::enterIsNotForwarded()
{
    m_enterCount = 0U;
    ConfigList l_List(this);

    // Enter validates the item being edited, not the whole configuration
    QTest::keyClick(&l_List, Qt::Key_Enter);
    QTest::keyClick(&l_List, Qt::Key_Return);

    QCOMPARE(m_enterCount, 0U);
}

void TestConfigList::deleteIsIgnored()
{
    ConfigList l_List(this);
    l_List.addItem("item");
    l_List.setCurrentRow(0);

    QKeyEvent l_Event(QEvent::KeyPress, Qt::Key_Delete, Qt::NoModifier);
    l_List.keyPressEvent(&l_Event);

    QVERIFY(!l_Event.isAccepted());
    QCOMPARE(l_List.count(), 1);
}

void TestConfigList::regularKeys()
{
    ConfigList l_List(this);
    l_List.addItems(QStringList() << "first" << "second");
    l_List.setCurrentRow(0);

    QTest::keyClick(&l_List, Qt::Key_Down);

    QCOMPARE(l_List.currentRow(), 1);
}
