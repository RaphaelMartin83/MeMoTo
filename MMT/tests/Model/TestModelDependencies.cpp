#include <TestModelDependencies.h>

#include <tests/stubs/DependencyChecker.h>

QTEST_APPLESS_MAIN(TestModelDependencies)

// Model is under every other folder.
// That it only needs Qt Core is checked by the memoto_model library, which is linked to nothing else.
void TestModelDependencies::includesOnlyModel()
{
    const QStringList l_Forbidden = getForbiddenIncludes(QFINDTESTDATA("../../Model") + "/..", "Model");
    QVERIFY2(l_Forbidden.isEmpty(), qPrintable(l_Forbidden.join(", ")));
}
