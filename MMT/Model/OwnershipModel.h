#ifndef OWNERSHIPMODEL_H
#define OWNERSHIPMODEL_H

#include <Model/RelationModel.h>

// The aggregations and the compositions
class OwnershipModel:
        public RelationModel
{
public:
    QJsonObject toJson() const;
    void fromJson(const QJsonObject& p_Json);

    // The text is made of the names of the attributes
    QString getText() const;
    void setText(const QString& p_Text);
    QString getDisplayedText() const;

    QList<QString> m_AttributeNames;
};

#endif // OWNERSHIPMODEL_H
