#include <QJsonParseError>
#include <QSaveFile>

#include "MeMoToLoader.h"
#include "ErrorDisplayer.h"

// 2: associations, texts and cardinalities of the relations. The previous MeMoTo would lose them.
const int MeMoToLoader::FORMAT_VERSION = 2;

static const char* s_FormatVersionKey = "FormatVersion";

// The version only concerns the file, it is removed from the content
static bool checkAndRemoveVersion(const QString& p_FileName, QJsonObject& p_rObject)
{
    // Files written before the version was introduced have the same content as version 1
    const QJsonValue l_Version = p_rObject.contains(s_FormatVersionKey) ?
        p_rObject.take(s_FormatVersionKey) : QJsonValue(1);

    if( l_Version.toInt() < 1 )
    {
        ErrorDisplayer::displayError("Invalid format version!", p_FileName);
        return false;
    }
    if( l_Version.toInt() > MeMoToLoader::FORMAT_VERSION )
    {
        ErrorDisplayer::displayError("File too recent!",
                                     p_FileName + " has format version " + QString::number(l_Version.toInt()) +
                                     ", this MeMoTo only reads up to version " +
                                     QString::number(MeMoToLoader::FORMAT_VERSION));
        return false;
    }
    return true;
}

bool MeMoToLoader::loadFromFile(const QFile& p_File, QByteArray& p_rContent)
{
    QFile l_File(p_File.fileName());
    if( !l_File.exists() )
    {
        ErrorDisplayer::displayError("File not found!", l_File.fileName());
        return false;
    }

    QByteArray l_FileContent;
    if( l_File.open(QIODevice::ReadOnly | QIODevice::Text) )
    {
        l_FileContent = l_File.readAll();
    }
    if( QFileDevice::NoError != l_File.error() )
    {
        ErrorDisplayer::displayError("File can't be read!", l_File.fileName() + ": " + l_File.errorString());
        return false;
    }

    p_rContent = l_FileContent;
    return true;
}
bool MeMoToLoader::loadFromFile(const QFile& p_File, QJsonObject& p_rObject)
{
    QByteArray l_FileContent;
    if( !MeMoToLoader::loadFromFile(p_File, l_FileContent) )
    {
        return false;
    }

    QJsonObject l_Object;
    if( !MeMoToLoader::loadFromArray(l_FileContent, l_Object) ||
        !checkAndRemoveVersion(p_File.fileName(), l_Object) )
    {
        return false;
    }

    p_rObject = l_Object;
    return true;
}
bool MeMoToLoader::loadFromArray(const QByteArray& p_Array, QJsonObject& p_rObject)
{
    QJsonParseError l_Error;
    const QJsonDocument l_JsonDoc = QJsonDocument::fromJson(p_Array, &l_Error);

    if( QJsonParseError::NoError != l_Error.error )
    {
        // The first line is the number 1, as in text editors
        const qsizetype l_line = p_Array.left(l_Error.offset).count('\n') + 1;
        ErrorDisplayer::displayError("JSON ERROR",
                                     l_Error.errorString() + " at line " + QString::number(l_line));
        return false;
    }
    if( !l_JsonDoc.isObject() )
    {
        ErrorDisplayer::displayError("JSON ERROR", "An object is expected");
        return false;
    }

    p_rObject = l_JsonDoc.object();
    return true;
}

bool MeMoToLoader::saveToFile(const QFile& p_File, const QJsonObject& p_Object)
{
    QJsonObject l_Object = p_Object;
    l_Object.insert(s_FormatVersionKey, MeMoToLoader::FORMAT_VERSION);

    QByteArray l_Array;
    MeMoToLoader::JsonToArray(l_Object, l_Array);

    return MeMoToLoader::saveToFile(p_File, l_Array);
}
bool MeMoToLoader::saveToFile(const QFile& p_File, const QByteArray& p_Content)
{
    // Replaces the existing file only once everything has been written
    QSaveFile l_File(p_File.fileName());
    // Allows to save an existing file when its directory is read only
    l_File.setDirectWriteFallback(true);
    if( !l_File.open(QIODevice::WriteOnly | QIODevice::Text) ||
        (p_Content.size() != l_File.write(p_Content)) ||
        !l_File.commit() )
    {
        ErrorDisplayer::displayError("File not saved!", l_File.fileName() + ": " + l_File.errorString());
        return false;
    }
    return true;
}
void MeMoToLoader::JsonToArray(const QJsonObject& p_Json, QByteArray& p_rArray)
{
    QJsonDocument l_JSonDoc;
    l_JSonDoc.setObject(p_Json);
    p_rArray = l_JSonDoc.toJson(QJsonDocument::Indented);

    // To avoid portability issues
    p_rArray.replace('\n', QByteArray("\r\n"));
}
