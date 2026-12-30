#ifndef ENTRYSTATEMODEL_H
#define ENTRYSTATEMODEL_H

#include <Model/CircleStateModel.h>

class EntryStateModel:
        public CircleStateModel
{
public:
    QJsonObject toJson() const;
    void fromJson(const QJsonObject& p_Json);

    QString m_Name;
};

#endif // ENTRYSTATEMODEL_H
