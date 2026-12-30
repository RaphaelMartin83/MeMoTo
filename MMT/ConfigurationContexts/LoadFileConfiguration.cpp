#include <MeMoToApplication.h>

#include <ConfigurationContexts/LoadFileConfiguration.h>

LoadFileConfiguration::LoadFileConfiguration():
    I_FileSourceConfiguration("Enter file loading path:", QStringList(MeMoToApplication::FileExtension()))
  , m_Listener(nullptr)
{
}

void LoadFileConfiguration::registerConfigListener(I_LoadFileConfigurationListener* p_Listener)
{
    m_Listener = p_Listener;
}

void LoadFileConfiguration::sourceSelected(const QString& p_File)
{
    if( nullptr != m_Listener )
    {
        m_Listener->fileSelectedForLoading(p_File);
    }
}
void LoadFileConfiguration::sourceCanceled()
{
    if( nullptr != m_Listener )
    {
        m_Listener->fileLoadingCanceled();
    }
}
