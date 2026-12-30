#ifndef IMPORTCONFIGURATION_H
#define IMPORTCONFIGURATION_H

#include <ConfigurationContexts/I_FileSourceConfiguration.h>

#include <Engine/I_ImportConfigurationListener.h>

class ImportConfiguration:
        public I_FileSourceConfiguration
{
    Q_OBJECT

public:
    ImportConfiguration();

    void registerConfigListener(I_ImportConfigurationListener* p_Listener);

protected:
    // I_FileSourceConfiguration
    void sourceSelected(const QString& p_File);
    void sourceCanceled();

private:
    I_ImportConfigurationListener* m_Listener;
};

#endif // IMPORTCONFIGURATION_H
