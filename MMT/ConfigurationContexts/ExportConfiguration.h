#ifndef EXPORTCONFIGURATION_H
#define EXPORTCONFIGURATION_H

#include <QComboBox>

#include <ConfigurationContexts/I_FileDestinationConfiguration.h>

#include <Engine/I_ExportConfigurationListener.h>

// Asks the format of the export and where to write it
class ExportConfiguration:
        public I_FileDestinationConfiguration
{
    Q_OBJECT

public:
    ExportConfiguration();

    void registerConfigListener(I_ExportConfigurationListener* p_Listener);

protected:
    // I_FileDestinationConfiguration
    void destinationSelected(const QString& p_File);
    void destinationCanceled();

private slots:
    void formatChanged();

private:
    ExportFormat getFormat() const;

    QComboBox* m_FormatSelection;
    I_ExportConfigurationListener* m_Listener;
};

#endif // EXPORTCONFIGURATION_H
