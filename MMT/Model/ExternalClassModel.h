#ifndef EXTERNALCLASSMODEL_H
#define EXTERNALCLASSMODEL_H

#include <Model/ClassModel.h>

// A class which is described in another file
class ExternalClassModel:
        public ClassModel
{
public:
    QJsonObject toJson() const;
    void fromJson(const QJsonObject& p_Json);

    // Where to find the file of the class
    QString m_Root;
    QString m_Path;
};

#endif // EXTERNALCLASSMODEL_H
