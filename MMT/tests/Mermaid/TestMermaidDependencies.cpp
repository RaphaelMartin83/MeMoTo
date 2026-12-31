#include <TestMermaidDependencies.h>

#include <tests/stubs/DependencyChecker.h>

QTEST_APPLESS_MAIN(TestMermaidDependencies)

void TestMermaidDependencies::includesOnlyModel()
{
    const QStringList l_Forbidden = getForbiddenIncludes(QFINDTESTDATA("../../Mermaid") + "/..", "Mermaid",
                                                         QStringList("Model"));
    QVERIFY2(l_Forbidden.isEmpty(), qPrintable(l_Forbidden.join(", ")));
}
