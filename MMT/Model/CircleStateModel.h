#ifndef CIRCLESTATEMODEL_H
#define CIRCLESTATEMODEL_H

#include <Model/ItemModel.h>

// The states which are only a circle: initial and entry states
class CircleStateModel:
        public ItemModel
{
public:
    QJsonObject toJson() const;
    void fromJson(const QJsonObject& p_Json);

    unsigned short m_Diameter = 0U;
};

#endif // CIRCLESTATEMODEL_H
