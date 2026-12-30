#ifndef MEMOTOLOADER_H
#define MEMOTOLOADER_H

#include <QFile>
#include <QJsonObject>
#include <QByteArray>

class MeMoToLoader
{
public:
    // Version of the files written, to be incremented when older versions can't read them anymore
    static const int FORMAT_VERSION;

    // On failure: display the error, return false and leave p_rObject untouched
    static bool loadFromFile(const QFile& p_File, QJsonObject& p_rObject);
    static bool loadFromFile(const QFile& p_File, QByteArray& p_rContent);
    static bool loadFromArray(const QByteArray& p_Array, QJsonObject& p_rObject);

    // On failure: displays the error, returns false and leaves the existing file untouched
    static bool saveToFile(const QFile& p_File, const QJsonObject& p_Object);
    static bool saveToFile(const QFile& p_File, const QByteArray& p_Content);
    static void JsonToArray(const QJsonObject& p_Json, QByteArray& p_rArray);
};

#endif // MEMOTOLOADER_H
