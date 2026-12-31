#include <TestMermaidRelation.h>

#include <QRegularExpression>

#include <Mermaid/MermaidRelation.h>

QTEST_APPLESS_MAIN(TestMermaidRelation)

void TestMermaidRelation::relations_data()
{
    QTest::addColumn<QString>("mermaid");
    QTest::addColumn<int>("from");
    QTest::addColumn<int>("to");
    QTest::addColumn<bool>("isDashed");
    QTest::newRow("link") << "--" << int(eRelationTip_None) << int(eRelationTip_None) << false;
    QTest::newRow("dashed link") << ".." << int(eRelationTip_None) << int(eRelationTip_None) << true;
    QTest::newRow("arrow") << "-->" << int(eRelationTip_None) << int(eRelationTip_Arrow) << false;
    QTest::newRow("arrows") << "<..>" << int(eRelationTip_Arrow) << int(eRelationTip_Arrow) << true;
    QTest::newRow("triangles") << "<|--|>" << int(eRelationTip_Triangle) << int(eRelationTip_Triangle) << false;
    QTest::newRow("diamonds") << "*--o" << int(eRelationTip_FilledDiamond) << int(eRelationTip_EmptyDiamond) << false;
    QTest::newRow("circle") << "()--" << int(eRelationTip_Circle) << int(eRelationTip_None) << false;
}
void TestMermaidRelation::relations()
{
    QFETCH(QString, mermaid);
    QFETCH(int, from);
    QFETCH(int, to);
    QFETCH(bool, isDashed);

    const QRegularExpressionMatch l_Match =
        QRegularExpression("^" + MermaidRelation::getExpression() + " B$").match(mermaid + " B");
    QVERIFY(l_Match.hasMatch());
    const RelationStyle l_Style = MermaidRelation::fromMermaid(l_Match.captured(1), l_Match.captured(2), l_Match.captured(3));
    QCOMPARE(int(l_Style.m_FromTip), from);
    QCOMPARE(int(l_Style.m_ToTip), to);
    QCOMPARE(l_Style.m_isDashed, isDashed);
    QCOMPARE(MermaidRelation::toMermaid(l_Style), mermaid);
}

void TestMermaidRelation::expression()
{
    const QRegularExpression l_Expression("^" + MermaidRelation::getExpression() + "$");
    for( const char* i_text: {"", "-", "==", "->", "-.", "|--"} )
    {
        QVERIFY2(!l_Expression.match(i_text).hasMatch(), i_text);
    }
}
