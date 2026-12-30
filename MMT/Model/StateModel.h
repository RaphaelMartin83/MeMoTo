#ifndef STATEMODEL_H
#define STATEMODEL_H

#include <Model/BoxModel.h>

class StateModel:
        public BoxModel
{
public:
    QJsonObject toJson() const;
    void fromJson(const QJsonObject& p_Json);

    QString m_EntryAction;
    QString m_ExitAction;
    QString m_Stereotype;
};

#endif // STATEMODEL_H
