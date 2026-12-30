#include <TestConfigLineEdit.h>

#include <CommonGraphics/ConfigLineEdit.h>

QTEST_MAIN(TestConfigLineEdit)

void TestConfigLineEdit::init()
{
    m_enterCount = 0U;
    m_escapeCount = 0U;
}

void TestConfigLineEdit::enter_data()
{
    QTest::addColumn<int>("key");
    QTest::newRow("Enter") << int(Qt::Key_Enter);
    QTest::newRow("Return") << int(Qt::Key_Return);
}
void TestConfigLineEdit::enter()
{
    QFETCH(int, key);
    ConfigLineEdit l_Edit(this);

    QTest::keyClick(&l_Edit, static_cast<Qt::Key>(key));

    QCOMPARE(m_enterCount, 1U);
    QCOMPARE(m_escapeCount, 0U);
}

void TestConfigLineEdit::escape()
{
    ConfigLineEdit l_Edit(this);

    QTest::keyClick(&l_Edit, Qt::Key_Escape);

    QCOMPARE(m_enterCount, 0U);
    QCOMPARE(m_escapeCount, 1U);
}

void TestConfigLineEdit::ignoredKeys_data()
{
    QTest::addColumn<int>("key");
    QTest::addColumn<int>("modifier");
    QTest::newRow("Delete, to delete the selected object") << int(Qt::Key_Delete) << int(Qt::NoModifier);
    QTest::newRow("Alt, to switch context") << int(Qt::Key_F1) << int(Qt::AltModifier);
}
void TestConfigLineEdit::ignoredKeys()
{
    QFETCH(int, key);
    QFETCH(int, modifier);
    ConfigLineEdit l_Edit(this);
    l_Edit.setText("text");
    l_Edit.setCursorPosition(0);

    QKeyEvent l_Event(QEvent::KeyPress, key, static_cast<Qt::KeyboardModifier>(modifier));
    l_Edit.keyPressEvent(&l_Event);

    // Left to the parent
    QVERIFY(!l_Event.isAccepted());
    QCOMPARE(l_Edit.text(), QString("text"));
}

void TestConfigLineEdit::regularKeys()
{
    ConfigLineEdit l_Edit(this);

    QTest::keyClicks(&l_Edit, "Hello");

    QCOMPARE(l_Edit.text(), QString("Hello"));
    QCOMPARE(m_enterCount, 0U);
    QCOMPARE(m_escapeCount, 0U);
}

void TestConfigLineEdit::noListener()
{
    ConfigLineEdit l_Edit(nullptr);

    QTest::keyClick(&l_Edit, Qt::Key_Enter);
    QTest::keyClick(&l_Edit, Qt::Key_Escape);

    QCOMPARE(l_Edit.text(), QString(""));
}
