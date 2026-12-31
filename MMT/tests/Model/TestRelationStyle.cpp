#include <TestRelationStyle.h>

#include <Model/ItemTypes.h>
#include <Model/RelationStyle.h>

QTEST_APPLESS_MAIN(TestRelationStyle)

void TestRelationStyle::tips()
{
    QStringList l_Names;
    for( int i_tip = 0; i_tip < eRelationTip_Max; i_tip++ )
    {
        const QString l_Name = RelationStyle::tipToString(static_cast<eRelationTip>(i_tip));
        QVERIFY(!l_Name.isEmpty());
        QCOMPARE(int(RelationStyle::tipFromString(l_Name)), i_tip);
        l_Names.append(l_Name);
    }
    QCOMPARE(int(l_Names.removeDuplicates()), 0);
    QCOMPARE(RelationStyle::tipFromString("Unknown"), eRelationTip_None);
}

void TestRelationStyle::types()
{
    const RelationStyle l_Generalization = RelationStyle::ofType(ItemTypes::GENERALIZATION);
    QCOMPARE(l_Generalization.m_FromTip, eRelationTip_None);
    QCOMPARE(l_Generalization.m_ToTip, eRelationTip_Triangle);
    QVERIFY(!l_Generalization.m_isDashed);
    QVERIFY(RelationStyle::ofType(ItemTypes::IMPLEMENTATION).m_isDashed);
    QCOMPARE(RelationStyle::ofType(ItemTypes::AGGREGATION).m_FromTip, eRelationTip_EmptyDiamond);
    QCOMPARE(RelationStyle::ofType(ItemTypes::COMPOSITION).m_FromTip, eRelationTip_FilledDiamond);
    // The one of a new association
    QVERIFY(RelationStyle::ofType(ItemTypes::ASSOCIATION) == RelationStyle());
}

void TestRelationStyle::comparison()
{
    const RelationStyle l_Style{eRelationTip_Circle, eRelationTip_Arrow, true};
    QVERIFY(l_Style == (RelationStyle{eRelationTip_Circle, eRelationTip_Arrow, true}));
    QVERIFY(!(l_Style == (RelationStyle{eRelationTip_None, eRelationTip_Arrow, true})));
    QVERIFY(!(l_Style == (RelationStyle{eRelationTip_Circle, eRelationTip_None, true})));
    QVERIFY(!(l_Style == (RelationStyle{eRelationTip_Circle, eRelationTip_Arrow, false})));
}
