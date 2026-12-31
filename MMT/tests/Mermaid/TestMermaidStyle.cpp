#include <TestMermaidStyle.h>

#include <Mermaid/MermaidStyle.h>

QTEST_APPLESS_MAIN(TestMermaidStyle)

void TestMermaidStyle::fill_data()
{
    QTest::addColumn<QString>("style");
    QTest::addColumn<QString>("fill");
    QTest::addColumn<QString>("color");
    QTest::addColumn<QString>("others");
    QTest::newRow("nothing") << "" << "" << "" << "";
    QTest::newRow("name") << "fill:pink" << "pink" << "pink" << "";
    QTest::newRow("RGB") << "stroke:#333, fill: #f96" << "#f96" << "#f96" << "stroke:#333";
    QTest::newRow("function") << "fill:rgb(1,2,3),stroke:red" << "rgb(1,2,3)" << "" << "stroke:red";
    QTest::newRow("none") << "fill:none" << "none" << "" << "";
    QTest::newRow("no background") << "stroke:red,fill-opacity:0.5" << "" << "" << "stroke:red,fill-opacity:0.5";
}
void TestMermaidStyle::fill()
{
    QFETCH(QString, style);
    QFETCH(QString, fill);
    QCOMPARE(MermaidStyle::getFill(style), fill);
    QTEST(MermaidStyle::toColor(fill), "color");
    QTEST(MermaidStyle::withoutFill(style), "others");
}

void TestMermaidStyle::merge()
{
    QCOMPARE(MermaidStyle::merge("", "fill:red"), QString("fill:red"));
    QCOMPARE(MermaidStyle::merge("fill:red", ""), QString("fill:red"));
    QCOMPARE(MermaidStyle::merge("fill:red,stroke:blue", "stroke:pink,color:black"), QString("fill:red,stroke:pink,color:black"));
}

void TestMermaidStyle::inheritedColor()
{
    const QJsonObject l_Styles{{"default", "fill:gray"}, {"a", "fill:red"}, {"b", "fill:blue"}, {"c", "stroke:pink"}};
    QCOMPARE(MermaidStyle::getInheritedColor(QStringList(), l_Styles, false), QString());
    QCOMPARE(MermaidStyle::getInheritedColor(QStringList(), l_Styles, true), QString("gray"));
    // The last one which has a color
    QCOMPARE(MermaidStyle::getInheritedColor(QStringList() << "a" << "b" << "c", l_Styles, true), QString("blue"));
    QCOMPARE(MermaidStyle::getInheritedColor(QStringList() << "c" << "unknown", l_Styles, false), QString());
}
