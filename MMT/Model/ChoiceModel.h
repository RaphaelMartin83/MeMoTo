#ifndef CHOICEMODEL_H
#define CHOICEMODEL_H

#include <Model/ItemModel.h>

class ChoiceModel:
        public ItemModel
{
public:
    QJsonObject toJson() const;
    void fromJson(const QJsonObject& p_Json);

    QString m_Name;
    unsigned short m_Width = 0U;
    unsigned short m_Height = 0U;
};

#endif // CHOICEMODEL_H
