#ifndef OWNERSHIPMODEL_H
#define OWNERSHIPMODEL_H

#include <Model/ConnectorModel.h>

// The aggregations and the compositions
class OwnershipModel:
        public ConnectorModel
{
public:
    QJsonObject toJson() const;
    void fromJson(const QJsonObject& p_Json);

    QList<QString> m_AttributeNames;
};

#endif // OWNERSHIPMODEL_H
