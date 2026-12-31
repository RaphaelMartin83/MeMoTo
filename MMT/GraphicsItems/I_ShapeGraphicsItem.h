#ifndef I_SHAPEGRAPHICSITEM_H
#define I_SHAPEGRAPHICSITEM_H

#include <QAbstractGraphicsShapeItem>
#include <QPoint>

#include <Engine/I_Connectable.h>

#include <CommonGraphics/HandleGraphicsItem.h>

// An item which is only a shape, without any content: it can be connected, moved, and resized from its sides.
//
// The classes which inherit from it have to call refreshDisplay at the end of their constructors.
class I_ShapeGraphicsItem:
        public I_Connectable
{
public:
    // The item becomes responsible for the memory of p_Shape
    I_ShapeGraphicsItem(const QPoint& p_Pos, QAbstractGraphicsShapeItem* p_Shape, ItemModel* p_Model);
    I_ShapeGraphicsItem(const QJsonObject& p_JsonObject, QAbstractGraphicsShapeItem* p_Shape, ItemModel* p_Model);
    ~I_ShapeGraphicsItem();

    void refreshDisplay();
    void translateTo(QPoint p_Pos);

    // I_Selectable interface
    void select();
    void select(QPoint p_Pos);
    void unselect();
    void move(QPoint p_Pos);
    bool isItYou(QPoint p_Pos) const;
    bool isSelected() const;
    bool isFullySelected() const;
    QPoint getFocusPosition() const;
    QString getSelectableType() const;
    QStringList getSearchFields() const;
    QString getDataFromField(const QString& p_FieldName) const;

    // I_Connectable interface
    virtual QList<I_ConnectionHandle*> getConnectableHandles() const;
    virtual QString getConnectableName() const;

    // I_Serializable
    void fromJson(const QJsonObject& p_Json);

protected:
    // Gives its size to the shape
    virtual void updateShape() = 0;
    virtual void setupHandles() = 0;
    // The one to resize when p_Pos is selected, or none. By default, the one of the closest handle.
    virtual eConnectDirection findSide(const QPoint& p_Pos) const;
    // p_Side is the one which is moved to p_Pos
    virtual void resizeTo(eConnectDirection p_Side, QPoint p_Pos) = 0;
    // Shows what can be moved. By default, these are the handles used for the connections.
    virtual void displaySelection();

    // All of them are when the item is fully selected
    bool isSideSelected(eConnectDirection p_Side) const;

    QAbstractGraphicsShapeItem* getShape() const;
    void addHandle(const QPoint& p_Position, eConnectDirection p_Side);

private:
    void deleteHandles();

    bool m_isFullySelected;
    eConnectDirection m_SelectedHandlesDirection;

    QAbstractGraphicsShapeItem* m_Shape;
    QList<HandleGraphicsItem*> m_Handles;
};

#endif // I_SHAPEGRAPHICSITEM_H
