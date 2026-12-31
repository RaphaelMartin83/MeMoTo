#ifndef GENERALIZATIONMODEL_H
#define GENERALIZATIONMODEL_H

#include <Model/RelationModel.h>

class GeneralizationModel:
        public RelationModel
{
public:
    QJsonObject toJson() const;
    void fromJson(const QJsonObject& p_Json);
};

#endif // GENERALIZATIONMODEL_H
