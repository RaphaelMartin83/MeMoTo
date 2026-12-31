#ifndef ASSOCIATIONMODEL_H
#define ASSOCIATIONMODEL_H

#include <Model/RelationModel.h>
#include <Model/RelationStyle.h>

// The relations whose tips and line can be chosen: associations, dependencies, links, two-way relations...
class AssociationModel:
        public RelationModel
{
public:
    QJsonObject toJson() const;
    void fromJson(const QJsonObject& p_Json);

    RelationStyle m_Style;
};

#endif // ASSOCIATIONMODEL_H
