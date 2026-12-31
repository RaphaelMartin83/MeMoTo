#ifndef CLASSMODEL_H
#define CLASSMODEL_H

#include <QList>

#include <Model/BoxModel.h>

class ClassModel:
        public BoxModel
{
public:
    QJsonObject toJson() const;
    void fromJson(const QJsonObject& p_Json);

    QString m_Stereotype;
    QList<QString> m_Methods;
    QList<QString> m_Attributes;
    bool m_isContentToHide = false;
};

#endif // CLASSMODEL_H
