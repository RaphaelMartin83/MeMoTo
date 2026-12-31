#include <TestMermaidMember.h>

#include <Mermaid/MermaidMember.h>

QTEST_APPLESS_MAIN(TestMermaidMember)

void TestMermaidMember::members_data()
{
    QTest::addColumn<QString>("member");
    QTest::addColumn<bool>("isMethod");
    QTest::addColumn<QString>("mermaid");
    QTest::newRow("attribute") << "-int m_x" << false << "-int m_x";
    QTest::newRow("static attribute") << "+static int s_x" << false << "+int s_x$";
    QTest::newRow("template") << "List<int> m_List" << false << "List~int~ m_List";
    QTest::newRow("method") << "+run()" << true << "+run()";
    QTest::newRow("returned type") << "#size(int p_x) : int" << true << "#size(int p_x) int";
    QTest::newRow("abstract") << "+abstract stop()" << true << "+stop()*";
    QTest::newRow("abstract with type") << "+abstract stop() : bool" << true << "+stop() bool*";
    QTest::newRow("static") << "static create() : A" << true << "create() A$";
    QTest::newRow("const") << "isEmpty() const" << true << "isEmpty() const";
    QTest::newRow("pure") << "virtual void run() = 0" << true << "virtual void run() = 0";
}
void TestMermaidMember::members()
{
    QFETCH(QString, member);
    QFETCH(bool, isMethod);
    QFETCH(QString, mermaid);
    QCOMPARE(MermaidMember::toMermaid(member, isMethod), mermaid);
    bool l_isMethod = !isMethod;
    QCOMPARE(MermaidMember::fromMermaid(mermaid, l_isMethod), member);
    QCOMPARE(l_isMethod, isMethod);
}

void TestMermaidMember::onlyExported_data()
{
    QTest::addColumn<QString>("member");
    QTest::addColumn<QString>("mermaid");
    QTest::newRow("no parenthesis") << "start" << "start()";
    QTest::newRow("destructor") << "~Car()" << "~Car()";
    QTest::newRow("pointer") << "first(): Wheel*" << "first() Wheel#42;";
    QTest::newRow("name beginning as a keyword") << "statically()" << "statically()";
}
void TestMermaidMember::onlyExported()
{
    QFETCH(QString, member);
    QTEST(MermaidMember::toMermaid(member, true), "mermaid");
}

void TestMermaidMember::templates_data()
{
    QTest::addColumn<QString>("mermaid");
    QTest::addColumn<QString>("name");
    QTest::newRow("none") << "List" << "List";
    QTest::newRow("simple") << "List~int~" << "List<int>";
    QTest::newRow("package") << "~int x" << "~int x";
}
void TestMermaidMember::templates()
{
    QFETCH(QString, mermaid);
    QFETCH(QString, name);
    QCOMPARE(MermaidMember::templateFromMermaid(mermaid), name);
    QCOMPARE(MermaidMember::templateToMermaid(name), mermaid);
}

void TestMermaidMember::withoutTemplate()
{
    QCOMPARE(MermaidMember::withoutTemplate("List<int>"), QString("List"));
    QCOMPARE(MermaidMember::withoutTemplate("List"), QString("List"));
    QCOMPARE(MermaidMember::withoutTemplate("My List<int>"), QString("My List<int>"));
    QCOMPARE(MermaidMember::withoutTemplate("a < b"), QString("a < b"));
}
