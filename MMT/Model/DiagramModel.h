#ifndef DIAGRAMMODEL_H
#define DIAGRAMMODEL_H

#include <QJsonObject>
#include <QList>
#include <QMap>
#include <QPoint>
#include <QString>

#include <memory>

class ItemModel;

// The items of a diagram, or those contained by an item, sorted by type as in the files.
//
// The items are shared: when the model comes from a displayed diagram, they are the ones of its graphics items.
// Use toJson then fromJson to get independent ones.
class DiagramModel
{
public:
    typedef std::shared_ptr<ItemModel> Item;

    // p_Type is one of the names of ItemTypes
    void add(const QString& p_Type, const Item& p_Item);

    QStringList getTypes() const;
    QList<Item> getItems(const QString& p_Type) const;
    bool isEmpty() const;

    // Moves every item, their content, and the paths which are forced
    void translate(const QPoint& p_Offset);

    QJsonObject toJson() const;
    // Replaces the content. The types which are not known are ignored.
    void fromJson(const QJsonObject& p_Json);

    // Adds what another diagram had in mermaid. What this one already has is not replaced.
    // Returns the names of what is different on both sides, for which the one of p_Other is ignored.
    QStringList mergeMermaid(const QJsonObject& p_Other);

    // What the diagram had in the mermaid file it comes from, and which MeMoTo does not display: title, direction...
    // Kept to be written back, see MermaidData. It is not an item: the diagram may still be empty.
    QJsonObject m_Mermaid;

    // Returns an empty item of the given type, or nullptr if the type is not known
    static Item createItem(const QString& p_Type);

private:
    QMap<QString, QList<Item>> m_Items;
};

#endif // DIAGRAMMODEL_H
