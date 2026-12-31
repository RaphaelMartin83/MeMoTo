#ifndef RECTANGLEMODEL_H
#define RECTANGLEMODEL_H

#include <Model/ItemModel.h>

// The items which are a rectangle without content. Has everything the forks and the joins need.
class RectangleModel:
        public ItemModel
{
public:
    QJsonObject toJson() const;
    void fromJson(const QJsonObject& p_Json);

    unsigned short m_Width = 0U;
    unsigned short m_Height = 0U;
};

#endif // RECTANGLEMODEL_H
