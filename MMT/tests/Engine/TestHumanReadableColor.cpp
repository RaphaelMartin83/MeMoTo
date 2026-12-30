#include <TestHumanReadableColor.h>

#include <Engine/HumanReadableColor.h>

QTEST_MAIN(TestHumanReadableColor)

void TestHumanReadableColor::knownColor()
{
    QCOMPARE(HumanReadableColor(QColor("blanchedalmond")).getHumanReadableColor(), QString("blanchedalmond"));
    QCOMPARE(HumanReadableColor(QColor(255, 0, 0)).getHumanReadableColor(), QString("red"));
}

void TestHumanReadableColor::unknownColor()
{
    QCOMPARE(HumanReadableColor(QColor(1, 2, 3)).getHumanReadableColor(), QString(""));
}
