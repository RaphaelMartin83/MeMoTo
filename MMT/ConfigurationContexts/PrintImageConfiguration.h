#ifndef PRINTIMAGECONFIGURATION_H
#define PRINTIMAGECONFIGURATION_H

#include <ConfigurationContexts/I_FileDestinationConfiguration.h>

#include <Engine/I_PrintImageConfigurationListener.h>

class PrintImageConfiguration:
        public I_FileDestinationConfiguration
{
    Q_OBJECT

public:
    PrintImageConfiguration();

    void registerConfigListener(I_PrintImageConfigurationListener* p_Listener);

protected:
    // I_FileDestinationConfiguration
    void destinationSelected(const QString& p_File);
    void destinationCanceled();

private:
    I_PrintImageConfigurationListener* m_Listener;
};

#endif // PRINTIMAGECONFIGURATION_H
