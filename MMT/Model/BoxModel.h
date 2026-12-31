#ifndef BOXMODEL_H
#define BOXMODEL_H

#include <Model/ContainerModel.h>

// Base of the items which are a box with a name: states and classes.
class BoxModel:
        public ContainerModel
{
public:
    QJsonObject toJson() const;
    void fromJson(const QJsonObject& p_Json);

    QString m_Name;
    unsigned short m_Width = 0U;
    unsigned short m_Height = 0U;
    // As it is written in the files: the name of the color, or its RGB value
    QString m_Color;
};

#endif // BOXMODEL_H
