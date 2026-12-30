#ifndef GENERALIZATIONMODEL_H
#define GENERALIZATIONMODEL_H

#include <Model/ConnectorModel.h>

class GeneralizationModel:
        public ConnectorModel
{
public:
    QJsonObject toJson() const;
    void fromJson(const QJsonObject& p_Json);
};

#endif // GENERALIZATIONMODEL_H
