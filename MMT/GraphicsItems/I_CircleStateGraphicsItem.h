#ifndef I_CIRCLESTATEGRAPHICSITEM_H
#define I_CIRCLESTATEGRAPHICSITEM_H

#include <QGraphicsItemGroup>
#include <QPoint>

#include <Engine/I_Selectable.h>
#include <Engine/I_Connectable.h>

#include <CommonGraphics/HandleGraphicsItem.h>

#include <Model/CircleStateModel.h>

// A state which is only a circle, without any content
class I_CircleStateGraphicsItem:
        public I_Connectable
{
public:
    I_CircleStateGraphicsItem(const QPoint& p_Pos, Qt::GlobalColor p_Color, CircleStateModel* p_Model);
    I_CircleStateGraphicsItem(const QJsonObject& p_JsonObject, Qt::GlobalColor p_Color, CircleStateModel* p_Model);
    ~I_CircleStateGraphicsItem();

    void setDiameter(unsigned short p_Diameter);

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
    virtual QRect getCollisionRectangle() const;
    virtual QString getConnectableName() const;

    // I_Serializable
    void fromJson(const QJsonObject& p_Json);

private:
    void setupHandles();
    void deleteHandles();

    void selectAllHandles();
    void selectHandlesOnSide(eConnectDirection p_Side);
    void resizeTo(QPoint p_Pos);

    // Belongs to I_GraphicsItem
    CircleStateModel* m_Model;

    bool m_isFullySelected;
    eConnectDirection m_SelectedHandlesDirection;

    QGraphicsEllipseItem* m_Circle;
    QList<HandleGraphicsItem*> m_Handles;
};

#endif // I_CIRCLESTATEGRAPHICSITEM_H
