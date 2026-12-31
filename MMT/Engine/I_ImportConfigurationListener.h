#ifndef I_IMPORTCONFIGURATIONLISTENER_H
#define I_IMPORTCONFIGURATIONLISTENER_H

#include <QString>

class I_ImportConfigurationListener
{
public:
    virtual void fileSelectedForImport(QString p_File) = 0;
    virtual void importCanceled() = 0;
};

#endif // I_IMPORTCONFIGURATIONLISTENER_H
