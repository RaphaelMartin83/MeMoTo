#ifndef I_FILEMANAGER_H
#define I_FILEMANAGER_H

#include <QString>

class I_FileManager
{
public:
    virtual bool hasChangesUnsaved() const = 0;
    // Both return false on failure, and then change nothing
    virtual bool saveDiagrams() = 0;
    virtual bool loadDiagrams() = 0;
    // Adds a mermaid diagram to the one of the same type.
    // Returns the position of this one among the diagrams, or -1 on failure.
    virtual int importMermaid(const QString& p_FileName) = 0;
    virtual void setFileName(const QString& p_FileName) = 0;
    virtual const QString& getFileName() const = 0;
};

#endif // I_FILEMANAGER_H
