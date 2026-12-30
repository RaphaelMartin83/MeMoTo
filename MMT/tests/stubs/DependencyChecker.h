#ifndef DEPENDENCYCHECKER_H
#define DEPENDENCYCHECKER_H

#include <QDir>
#include <QRegularExpression>
#include <QStringList>

// Returns what a folder of the product includes from the other folders, except from the allowed ones
static inline QStringList getForbiddenIncludes(const QString& p_RootPath, const QString& p_Folder,
                                               const QStringList& p_AllowedFolders = QStringList())
{
    const QDir l_Root(p_RootPath);
    const QDir l_Folder(l_Root.filePath(p_Folder));
    const QFileInfoList l_Sources = l_Folder.entryInfoList(QStringList() << "*.h" << "*.cpp", QDir::Files);

    QStringList l_Ret;
    if( l_Sources.isEmpty() )
    {
        l_Ret.append("No source found in " + l_Folder.path());
    }

    static const QRegularExpression s_Include("^\\s*#\\s*include\\s*[<\"]([^>\"]+)[>\"]",
                                              QRegularExpression::MultilineOption);
    for( const QFileInfo& i_source: l_Sources )
    {
        QFile l_File(i_source.filePath());
        if( !l_File.open(QIODevice::ReadOnly | QIODevice::Text) )
        {
            l_Ret.append(i_source.fileName() + " can't be read");
            continue;
        }
        QRegularExpressionMatchIterator l_Includes = s_Include.globalMatch(QString::fromUtf8(l_File.readAll()));
        while( l_Includes.hasNext() )
        {
            const QString l_Include = l_Includes.next().captured(1);
            // Anything which is not in the project comes from Qt or from the standard library
            const QString l_IncludedFolder = l_Include.section('/', 0, 0);
            const bool l_isAllowed = l_Folder.exists(l_Include) || (p_Folder == l_IncludedFolder) ||
                                     p_AllowedFolders.contains(l_IncludedFolder);
            if( !l_isAllowed && l_Root.exists(l_Include) )
            {
                l_Ret.append(i_source.fileName() + " includes " + l_Include);
            }
        }
    }
    return l_Ret;
}

#endif // DEPENDENCYCHECKER_H
