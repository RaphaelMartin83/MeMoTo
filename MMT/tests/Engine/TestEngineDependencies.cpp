#include <TestEngineDependencies.h>

#include <tests/stubs/DependencyChecker.h>

QTEST_MAIN(TestEngineDependencies)

// Engine is the base of the other folders, except Model: it must not include any of them.
// When it needs something from them, it has to be through an interface of Engine.
void TestEngineDependencies::includesOnlyEngine()
{
    // Otherwise the test would not detect anything
    QVERIFY(!getForbiddenIncludes(QFINDTESTDATA("../../Model") + "/..", "Engine").isEmpty());

    const QStringList l_Forbidden = getForbiddenIncludes(QFINDTESTDATA("../../Model") + "/..", "Engine", QStringList("Model"));
    QVERIFY2(l_Forbidden.isEmpty(), qPrintable(l_Forbidden.join(", ")));
}
