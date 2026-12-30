#include <TestInstanceLauncher.h>

#include <QApplication>
#include <QFile>
#include <QTemporaryDir>

#include <Engine/InstanceLauncher.h>

static const char* s_ChildArgument = "--started-by-test";

// InstanceLauncher starts the current executable again, which is this test.
// The child shall only leave a trace of its arguments, not run the tests, otherwise it would never end
int main(int argc, char** argv)
{
    if( (3 == argc) && (QString(argv[1]) == s_ChildArgument) )
    {
        QFile l_Trace(QString::fromLocal8Bit(argv[2]));
        return l_Trace.open(QIODevice::WriteOnly) ? 0 : 1;
    }

    QApplication l_App(argc, argv);
    TestInstanceLauncher l_Test;
    return QTest::qExec(&l_Test, argc, argv);
}

void TestInstanceLauncher::singleton()
{
    QCOMPARE(&InstanceLauncher::getInstance(), &InstanceLauncher::getInstance());
}

void TestInstanceLauncher::executeStartsItselfWithArguments()
{
    QTemporaryDir l_Dir;
    QVERIFY(l_Dir.isValid());
    const QString l_Trace = l_Dir.filePath("trace");

    InstanceLauncher::getInstance().execute(QStringList() << s_ChildArgument << l_Trace);

    QTRY_VERIFY(QFile::exists(l_Trace));
}
