#ifndef OWNERSHIPCONFIGURATION_H
#define OWNERSHIPCONFIGURATION_H

#include <CommonGraphics/ConfigList.h>

#include <ConfigurationContexts/RouteConfiguration.h>

#include <Engine/I_ConfigLineEditListener.h>

// The form of the aggregations and the compositions
class OwnershipConfiguration:
        public RouteConfiguration,
        public I_ConfigLineEditListener
{
    Q_OBJECT

public:
    OwnershipConfiguration();

    QList<QString> getAttributes() const;
    void setAttributes(const QList<QString>& p_Attributes);

    // I_ConfigurationContent
    void setFocusOnFirstZone();

    // I_ConfigLineEditListener
    void enterPressed();
    void escapePressed();

public slots:
    void attributesChanged();

private:
    ConfigList* m_AttributesList;
};

#endif // OWNERSHIPCONFIGURATION_H
