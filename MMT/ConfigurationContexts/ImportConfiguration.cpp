#include <ConfigurationContexts/ImportConfiguration.h>

ImportConfiguration::ImportConfiguration():
    I_FileSourceConfiguration("Enter mermaid file import path:", QStringList() << ".mmd" << ".mermaid")
  , m_Listener(nullptr)
{
}

void ImportConfiguration::registerConfigListener(I_ImportConfigurationListener* p_Listener)
{
    m_Listener = p_Listener;
}

void ImportConfiguration::sourceSelected(const QString& p_File)
{
    if( nullptr != m_Listener )
    {
        m_Listener->fileSelectedForImport(p_File);
    }
}
void ImportConfiguration::sourceCanceled()
{
    if( nullptr != m_Listener )
    {
        m_Listener->importCanceled();
    }
}
