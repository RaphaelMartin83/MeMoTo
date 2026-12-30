#include <TestMeMoToLoader.h>

#include <QTemporaryDir>

#include <Engine/MeMoToLoader.h>

#include <tests/stubs/Engine/ErrorDisplayerStub.h>

QTEST_MAIN(TestMeMoToLoader)

static QJsonObject sample()
{
    QJsonObject l_Child;
    l_Child.insert("Name", "MyClass");
    QJsonObject l_Ret;
    l_Ret.insert("ClassDiagram", l_Child);
    l_Ret.insert("Count", 3);
    return l_Ret;
}

void TestMeMoToLoader::init()
{
    ErrorDisplayer_count = 0U;
}

void TestMeMoToLoader::arrayRoundTrip()
{
    QByteArray l_Array;
    MeMoToLoader::JsonToArray(sample(), l_Array);

    QCOMPARE(MeMoToLoader::loadFromArray(l_Array), sample());
    QCOMPARE(ErrorDisplayer_count, 0U);
}

void TestMeMoToLoader::windowsEndOfLines()
{
    QByteArray l_Array;
    MeMoToLoader::JsonToArray(sample(), l_Array);

    QVERIFY(l_Array.count('\n') > 1);
    QCOMPARE(l_Array.count("\r\n"), l_Array.count('\n'));
}

void TestMeMoToLoader::invalidArray()
{
    QVERIFY(MeMoToLoader::loadFromArray("{\n\"Name\": \"A\",\n oops }").isEmpty());

    QCOMPARE(ErrorDisplayer_count, 1U);
    QCOMPARE(ErrorDisplayer_lastTitle, QString("JSON ERROR"));
    QVERIFY(ErrorDisplayer_lastText.endsWith("at line 2"));
}

void TestMeMoToLoader::fileRoundTrip()
{
    QTemporaryDir l_Dir;
    QVERIFY(l_Dir.isValid());
    QFile l_File(l_Dir.filePath("sample.memoto"));

    MeMoToLoader::saveToFile(l_File, sample());
    QVERIFY(l_File.exists());
    QVERIFY(!l_File.isOpen());

    QCOMPARE(MeMoToLoader::loadFromFile(l_File), sample());
    QVERIFY(!l_File.isOpen());
    QCOMPARE(ErrorDisplayer_count, 0U);
}

void TestMeMoToLoader::missingFile()
{
    QTemporaryDir l_Dir;
    QFile l_File(l_Dir.filePath("missing.memoto"));

    QVERIFY(MeMoToLoader::loadFromFile(l_File).isEmpty());

    QCOMPARE(ErrorDisplayer_count, 1U);
    QCOMPARE(ErrorDisplayer_lastTitle, QString("File not found!"));
    QCOMPARE(ErrorDisplayer_lastText, l_File.fileName());
}
