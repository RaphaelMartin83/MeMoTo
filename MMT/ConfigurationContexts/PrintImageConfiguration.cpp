#include <ConfigurationContexts/PrintImageConfiguration.h>

PrintImageConfiguration::PrintImageConfiguration():
    I_FileDestinationConfiguration("Enter svg file printing path:", ".svg")
  , m_Listener(nullptr)
{
}

void PrintImageConfiguration::registerConfigListener(I_PrintImageConfigurationListener* p_Listener)
{
    m_Listener = p_Listener;
}

void PrintImageConfiguration::destinationSelected(const QString& p_File)
{
    if( nullptr != m_Listener )
    {
        m_Listener->imageSelectedForPrinting(p_File);
    }
}
void PrintImageConfiguration::destinationCanceled()
{
    if( nullptr != m_Listener )
    {
        m_Listener->imagePrintingCanceled();
    }
}
