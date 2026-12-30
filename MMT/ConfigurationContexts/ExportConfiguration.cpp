#include <ConfigurationContexts/ExportConfiguration.h>

ExportConfiguration::ExportConfiguration():
    I_FileDestinationConfiguration("Enter file export path:", "")
  , m_FormatSelection(new QComboBox())
  , m_Listener(nullptr)
{
    m_FormatSelection->addItem("svg", static_cast<int>(ExportFormat::SVG));
    m_FormatSelection->addItem("mermaid", static_cast<int>(ExportFormat::MERMAID));
    this->addFirstField("Format:", m_FormatSelection);

    connect(m_FormatSelection, &QComboBox::currentIndexChanged, this, &ExportConfiguration::formatChanged);
    this->formatChanged();
}

void ExportConfiguration::registerConfigListener(I_ExportConfigurationListener* p_Listener)
{
    m_Listener = p_Listener;
}

ExportFormat ExportConfiguration::getFormat() const
{
    return static_cast<ExportFormat>(m_FormatSelection->currentData().toInt());
}

void ExportConfiguration::formatChanged()
{
    this->setExtension((ExportFormat::MERMAID == this->getFormat()) ? ".mmd" : ".svg");
}

void ExportConfiguration::destinationSelected(const QString& p_File)
{
    if( nullptr != m_Listener )
    {
        m_Listener->fileSelectedForExport(this->getFormat(), p_File);
    }
}
void ExportConfiguration::destinationCanceled()
{
    if( nullptr != m_Listener )
    {
        m_Listener->exportCanceled();
    }
}
