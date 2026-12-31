#ifndef NOTEMODEL_H
#define NOTEMODEL_H

#include <Model/RectangleModel.h>

// A comment about the diagram, or about the items it is linked to
class NoteModel:
        public RectangleModel
{
public:
    QJsonObject toJson() const;
    void fromJson(const QJsonObject& p_Json);

    // May have several lines, separated by \n
    QString m_Text;
};

#endif // NOTEMODEL_H
