#ifndef RELATIONMODEL_H
#define RELATIONMODEL_H

#include <Model/ConnectorModel.h>

// What all the relations between classes have. It is enough for the implementations.
class RelationModel:
        public ConnectorModel
{
public:
    QJsonObject toJson() const;
    void fromJson(const QJsonObject& p_Json);

    virtual QString getText() const;
    virtual void setText(const QString& p_Text);
    // There may not be enough room for the whole text
    virtual QString getDisplayedText() const;

    // Any text: 1, 0..*, many...
    QString m_FromCardinality;
    QString m_ToCardinality;

private:
    QString m_Text;
};

#endif // RELATIONMODEL_H
