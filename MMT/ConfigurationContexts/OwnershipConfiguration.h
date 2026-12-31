#ifndef OWNERSHIPCONFIGURATION_H
#define OWNERSHIPCONFIGURATION_H

#include <CommonGraphics/ConfigList.h>

#include <ConfigurationContexts/RelationConfiguration.h>

// The form of the aggregations and the compositions
class OwnershipConfiguration:
        public RelationConfiguration
{
    Q_OBJECT

public:
    OwnershipConfiguration();

    QList<QString> getAttributes() const;
    void setAttributes(const QList<QString>& p_Attributes);

    // I_ConfigurationContent
    void setFocusOnFirstZone();

public slots:
    void attributesChanged();

private:
    ConfigList* m_AttributesList;
};

#endif // OWNERSHIPCONFIGURATION_H
