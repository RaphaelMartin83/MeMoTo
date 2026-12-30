#ifndef I_EXPORTCONFIGURATIONLISTENER_H
#define I_EXPORTCONFIGURATIONLISTENER_H

#include <QString>

enum class ExportFormat
{
    SVG,
    MERMAID
};

class I_ExportConfigurationListener
{
public:
    virtual void fileSelectedForExport(ExportFormat p_Format, QString p_File) = 0;
    virtual void exportCanceled() = 0;
};

#endif // I_EXPORTCONFIGURATIONLISTENER_H
