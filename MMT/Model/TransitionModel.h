#ifndef TRANSITIONMODEL_H
#define TRANSITIONMODEL_H

#include <Model/ConnectorModel.h>

class TransitionModel:
        public ConnectorModel
{
public:
    QJsonObject toJson() const;
    void fromJson(const QJsonObject& p_Json);

    QString m_Event;
    QString m_Guard;
    QString m_Action;
    QString m_Stereotype;
};

#endif // TRANSITIONMODEL_H
