#ifndef LOADFILECONFIGURATION_H
#define LOADFILECONFIGURATION_H

#include <ConfigurationContexts/I_FileSourceConfiguration.h>

#include <Engine/I_LoadFileConfigurationListener.h>

class LoadFileConfiguration:
        public I_FileSourceConfiguration
{
    Q_OBJECT

public:
    LoadFileConfiguration();

    void registerConfigListener(I_LoadFileConfigurationListener* p_Listener);

protected:
    // I_FileSourceConfiguration
    void sourceSelected(const QString& p_File);
    void sourceCanceled();

private:
    I_LoadFileConfigurationListener* m_Listener;
};

#endif // LOADFILECONFIGURATION_H
