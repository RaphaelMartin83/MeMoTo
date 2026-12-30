#ifndef CONTAINERMODEL_H
#define CONTAINERMODEL_H

#include <Model/DiagramModel.h>
#include <Model/ItemModel.h>

// Base of the items which can contain others
class ContainerModel:
        public ItemModel
{
public:
    QJsonObject toJson() const;
    void fromJson(const QJsonObject& p_Json);

    DiagramModel m_Contained;
};

#endif // CONTAINERMODEL_H
