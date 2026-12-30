#ifndef ITEMMODEL_H
#define ITEMMODEL_H

#include <QJsonObject>
#include <QPoint>
#include <QString>
#include <QUuid>

// Data of an item of a diagram, that is to say what is saved in the files.
//
// The models do not know anything about how items are displayed: they only need Qt Core, so diagrams can be
// read, modified and written without any graphics.
// They hold the values as they are: placing on the grid or choosing the default values of a new item is up
// to the graphics items.
class ItemModel
{
public:
    ItemModel();
    virtual ~ItemModel();

    virtual QJsonObject toJson() const;
    virtual void fromJson(const QJsonObject& p_Json);

    QUuid m_ID;
    QPoint m_Position;
};

#endif // ITEMMODEL_H
