#include <MeMoToApplication.h>

#include <ConfigurationContexts/SaveFileConfiguration.h>

SaveFileConfiguration::SaveFileConfiguration():
    I_FileDestinationConfiguration("Enter file saving path:", MeMoToApplication::FileExtension())
  , m_Listener(nullptr)
{
}

void SaveFileConfiguration::registerConfigListener(I_SaveFileConfigurationListener* p_Listener)
{
    m_Listener = p_Listener;
}

void SaveFileConfiguration::destinationSelected(const QString& p_File)
{
    if( nullptr != m_Listener )
    {
        m_Listener->fileSelectedForSaving(p_File);
    }
}
void SaveFileConfiguration::destinationCanceled()
{
    if( nullptr != m_Listener )
    {
        m_Listener->fileSavingCanceled();
    }
}
