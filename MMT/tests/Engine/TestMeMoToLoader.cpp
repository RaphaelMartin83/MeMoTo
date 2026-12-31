#include <TestMeMoToLoader.h>

#include <QJsonDocument>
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

    QJsonObject l_Loaded;
    QVERIFY(MeMoToLoader::loadFromArray(l_Array, l_Loaded));
    QCOMPARE(l_Loaded, sample());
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
    QJsonObject l_Loaded = sample();
    QVERIFY(!MeMoToLoader::loadFromArray("{\n\"Name\": \"A\",\n oops }", l_Loaded));
    QCOMPARE(l_Loaded, sample());

    QCOMPARE(ErrorDisplayer_count, 1U);
    QCOMPARE(ErrorDisplayer_lastTitle, QString("JSON ERROR"));
    QVERIFY(ErrorDisplayer_lastText.endsWith("at line 3"));
}

void TestMeMoToLoader::arrayIsNotAnObject()
{
    QJsonObject l_Loaded = sample();
    QVERIFY(!MeMoToLoader::loadFromArray("[1, 2]", l_Loaded));
    QCOMPARE(l_Loaded, sample());
    QCOMPARE(ErrorDisplayer_count, 1U);
}

void TestMeMoToLoader::fileRoundTrip()
{
    QTemporaryDir l_Dir;
    QVERIFY(l_Dir.isValid());
    QFile l_File(l_Dir.filePath("sample.memoto"));

    QVERIFY(MeMoToLoader::saveToFile(l_File, sample()));
    QVERIFY(l_File.exists());

    QJsonObject l_Loaded;
    QVERIFY(MeMoToLoader::loadFromFile(l_File, l_Loaded));
    QCOMPARE(l_Loaded, sample());
    QCOMPARE(ErrorDisplayer_count, 0U);
}

void TestMeMoToLoader::missingFile()
{
    QTemporaryDir l_Dir;
    QFile l_File(l_Dir.filePath("missing.memoto"));

    QJsonObject l_Loaded = sample();
    QVERIFY(!MeMoToLoader::loadFromFile(l_File, l_Loaded));
    QCOMPARE(l_Loaded, sample());

    QCOMPARE(ErrorDisplayer_count, 1U);
    QCOMPARE(ErrorDisplayer_lastTitle, QString("File not found!"));
    QCOMPARE(ErrorDisplayer_lastText, l_File.fileName());
}

static void write(const QString& p_FileName, const QByteArray& p_Content)
{
    QFile l_File(p_FileName);
    QVERIFY(l_File.open(QIODevice::WriteOnly));
    QCOMPARE(l_File.write(p_Content), p_Content.size());
}
static QByteArray read(const QString& p_FileName)
{
    QFile l_File(p_FileName);
    return l_File.open(QIODevice::ReadOnly) ? l_File.readAll() : QByteArray();
}

void TestMeMoToLoader::unreadableFile()
{
    // A directory exists, but can't be opened
    QTemporaryDir l_Dir;
    QFile l_File(l_Dir.path());

    QJsonObject l_Loaded = sample();
    QVERIFY(!MeMoToLoader::loadFromFile(l_File, l_Loaded));
    QCOMPARE(l_Loaded, sample());
    QCOMPARE(ErrorDisplayer_count, 1U);
    QCOMPARE(ErrorDisplayer_lastTitle, QString("File can't be read!"));
}

void TestMeMoToLoader::invalidFile()
{
    // As left by a merge
    QTemporaryDir l_Dir;
    QFile l_File(l_Dir.filePath("conflict.memoto"));
    write(l_File.fileName(), "{\n<<<<<<< HEAD\n}");

    QJsonObject l_Loaded = sample();
    QVERIFY(!MeMoToLoader::loadFromFile(l_File, l_Loaded));
    QCOMPARE(l_Loaded, sample());
    QCOMPARE(ErrorDisplayer_count, 1U);
    QVERIFY(ErrorDisplayer_lastText.endsWith("at line 2"));
}

void TestMeMoToLoader::saveFailure()
{
    QTemporaryDir l_Dir;
    QFile l_File(l_Dir.filePath("missing/sample.memoto"));

    QVERIFY(!MeMoToLoader::saveToFile(l_File, sample()));
    QVERIFY(!l_File.exists());
    QCOMPARE(ErrorDisplayer_count, 1U);
    QCOMPARE(ErrorDisplayer_lastTitle, QString("File not saved!"));
    QVERIFY(ErrorDisplayer_lastText.startsWith(l_File.fileName()));
}

void TestMeMoToLoader::saveContent()
{
    QTemporaryDir l_Dir;
    QFile l_File(l_Dir.filePath("sample.txt"));

    // Written as is, replacing what was there
    QVERIFY(MeMoToLoader::saveToFile(l_File, QByteArray("a long first content")));
    QVERIFY(MeMoToLoader::saveToFile(l_File, QByteArray("second\n")));
    QCOMPARE(read(l_File.fileName()), QByteArray("second\n"));

    QFile l_Missing(l_Dir.filePath("missing/sample.txt"));
    QVERIFY(!MeMoToLoader::saveToFile(l_Missing, QByteArray("content")));
    QCOMPARE(ErrorDisplayer_count, 1U);
}

void TestMeMoToLoader::versionIsWritten()
{
    QTemporaryDir l_Dir;
    QFile l_File(l_Dir.filePath("sample.memoto"));
    QVERIFY(MeMoToLoader::saveToFile(l_File, sample()));

    const QJsonObject l_Written = QJsonDocument::fromJson(read(l_File.fileName())).object();
    QCOMPARE(l_Written["FormatVersion"].toInt(), MeMoToLoader::FORMAT_VERSION);
}

void TestMeMoToLoader::versionIsChecked_data()
{
    QTest::addColumn<QByteArray>("version");
    QTest::addColumn<QString>("error");
    QTest::newRow("before versions") << QByteArray() << QString();
    QTest::newRow("current") << QByteArray("\"FormatVersion\": 1,") << QString();
    QTest::newRow("too recent") << QByteArray("\"FormatVersion\": 1000,") << QString("File too recent!");
    QTest::newRow("zero") << QByteArray("\"FormatVersion\": 0,") << QString("Invalid format version!");
    QTest::newRow("text") << QByteArray("\"FormatVersion\": \"1\",") << QString("Invalid format version!");
}
void TestMeMoToLoader::versionIsChecked()
{
    QFETCH(QByteArray, version);
    QFETCH(QString, error);
    QTemporaryDir l_Dir;
    QFile l_File(l_Dir.filePath("sample.memoto"));
    write(l_File.fileName(), "{" + version + "\"ClassDiagram\": {}}");

    QJsonObject l_Loaded;
    QCOMPARE(MeMoToLoader::loadFromFile(l_File, l_Loaded), error.isEmpty());
    // The version is not a diagram
    QCOMPARE(l_Loaded.keys(), error.isEmpty() ? QStringList("ClassDiagram") : QStringList());
    QCOMPARE(ErrorDisplayer_count, error.isEmpty() ? 0U : 1U);
    if( !error.isEmpty() )
    {
        QCOMPARE(ErrorDisplayer_lastTitle, error);
    }
}

void TestMeMoToLoader::textFile()
{
    QTemporaryDir l_Dir;
    const QByteArray l_Text("not a json\n");
    QFile l_File(l_Dir.filePath("diagram.mmd"));
    QVERIFY(l_File.open(QIODevice::WriteOnly));
    l_File.write(l_Text);
    l_File.close();

    QByteArray l_Loaded;
    QVERIFY(MeMoToLoader::loadFromFile(l_File, l_Loaded));
    QCOMPARE(l_Loaded, l_Text);
    QCOMPARE(ErrorDisplayer_count, 0U);

    QVERIFY(!MeMoToLoader::loadFromFile(QFile(l_Dir.filePath("missing.mmd")), l_Loaded));
    QCOMPARE(l_Loaded, l_Text);
    QCOMPARE(ErrorDisplayer_count, 1U);
}
