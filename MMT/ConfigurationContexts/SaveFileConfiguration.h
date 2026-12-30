#ifndef SAVEFILECONFIGURATION_H
#define SAVEFILECONFIGURATION_H

#include <ConfigurationContexts/I_FileDestinationConfiguration.h>

#include <Engine/I_SaveFileConfigurationListener.h>

class SaveFileConfiguration:
        public I_FileDestinationConfiguration
{
    Q_OBJECT

public:
    SaveFileConfiguration();

    void registerConfigListener(I_SaveFileConfigurationListener* p_Listener);

protected:
    // I_FileDestinationConfiguration
    void destinationSelected(const QString& p_File);
    void destinationCanceled();

private:
    I_SaveFileConfigurationListener* m_Listener;
};

#endif // SAVEFILECONFIGURATION_H
