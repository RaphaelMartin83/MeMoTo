#include <TestEngineDependencies.h>

#include <QDir>
#include <QRegularExpression>

QTEST_MAIN(TestEngineDependencies)

// Engine is the base of the other folders: it must not include any of them.
// When it needs something from them, it has to be through an interface of Engine.
void TestEngineDependencies::includesOnlyEngine()
{
    const QDir l_Engine(QFINDTESTDATA("../../Engine"));
    const QDir l_Root(l_Engine.filePath(".."));
    const QFileInfoList l_Sources = l_Engine.entryInfoList(QStringList() << "*.h" << "*.cpp", QDir::Files);
    QVERIFY(!l_Sources.isEmpty());

    static const QRegularExpression s_Include("^\\s*#\\s*include\\s*[<\"]([^>\"]+)[>\"]",
                                              QRegularExpression::MultilineOption);
    QStringList l_Forbidden;
    for( const QFileInfo& i_source: l_Sources )
    {
        QFile l_File(i_source.filePath());
        QVERIFY(l_File.open(QIODevice::ReadOnly | QIODevice::Text));
        QRegularExpressionMatchIterator l_Includes = s_Include.globalMatch(QString::fromUtf8(l_File.readAll()));
        while( l_Includes.hasNext() )
        {
            const QString l_Include = l_Includes.next().captured(1);
            // Anything which is not in the project comes from Qt or from the standard library
            const bool l_isInEngine = l_Engine.exists(l_Include) || l_Include.startsWith("Engine/");
            if( !l_isInEngine && l_Root.exists(l_Include) )
            {
                l_Forbidden.append(i_source.fileName() + " includes " + l_Include);
            }
        }
    }
    QVERIFY2(l_Forbidden.isEmpty(), qPrintable(l_Forbidden.join(", ")));
}
