#ifndef I_SQUARISHGRAPHICSITEM_H
#define I_SQUARISHGRAPHICSITEM_H

#include <QGraphicsItem>
#include <QGraphicsItemGroup>
#include <QGraphicsTextItem>
#include <QGraphicsLineItem>
#include <QPoint>

#include <Engine/I_ContainerGraphicsItem.h>
#include <Model/ConnectionDefinitions.h>
#include <Engine/GridReferential.h>

#include <CommonGraphics/GraphicsRoundedRectItem.h>
#include <CommonGraphics/HandleGraphicsItem.h>
#include <CommonGraphics/DoubleArrowGraphicsItem.h>

#include <Model/BoxModel.h>

static const unsigned short DEFAULT_SQUARE_WIDTH =
        static_cast<unsigned short>(GridReferential::getGridDistance(140U));
static const unsigned short DEFAULT_SQUARE_HEIGHT =
        static_cast<unsigned short>(GridReferential::getGridDistance(140U));

class I_SquarishGraphicsItem:
        public I_ContainerGraphicsItem
{
public:
    I_SquarishGraphicsItem(const QPoint& p_Pos, const QString& p_Name,
                            unsigned short p_Width = DEFAULT_SQUARE_WIDTH,
                            unsigned short p_Height = DEFAULT_SQUARE_HEIGHT,
                            BoxModel* p_Model = nullptr);
    I_SquarishGraphicsItem(const QJsonObject& p_JSon, BoxModel* p_Model = nullptr);
    ~I_SquarishGraphicsItem();

    // I'm a graphic class after all
    virtual void refreshDisplay();

    // Squarish business
    void setWidth(unsigned short p_Width);
    void setHeight(unsigned short p_Height);
    unsigned short getWidth() const;
    unsigned short getHeight() const;
    void setName(const QString& p_Name);
    const QString& getName() const;
    void setColor(QColor p_Color);
    QColor getColor() const;
    QString getColorName() const;

    // Handling methods
    void setupHandles();
    void deleteHandles();
    void selectAllHandles();
    void selectHandlesOnSide(eConnectDirection p_Direction);
    void resizeTo(const QPoint& p_Pos);

    void translateTo(const QPoint& p_Pos);
    void resizeToContain(QRect p_Rect);

    // I_ContainerGraphicsItem
    virtual void resizeToFitContent();

    // I_Selectable interface
    void select();
    void select(QPoint p_Pos);
    void unselect();
    void move(QPoint p_Pos);
    bool isItYou(QPoint p_Pos) const;
    bool isSelected() const;
    bool isFullySelected() const;
    QPoint getFocusPosition() const;

    // I_Connectable
    // NOTE: getConnectableType is not implemented because this object shall not be used
    QList<I_ConnectionHandle*> getConnectableHandles() const;
    QRect getCollisionRectangle() const;
    virtual QString getConnectableName() const;

    // I_Serializable
    void fromJson(const QJsonObject& p_Json);

    // I_GraphicsItem overrides
    virtual void setPlan(unsigned short p_Plan);

protected:
    // Only has a dashed border: no name and no color
    void displayAsFrame();
    // Displayed when no color has been chosen
    void setDefaultColor(const QColor& p_Color);

private:
    void displayModelColor();

    // Belongs to I_GraphicsItem
    BoxModel* m_Model;

    QColor m_DefaultColor;
    bool m_isFrame = false;

    // Basic graphics
    GraphicsRoundedRectItem* m_Rect;
    QGraphicsTextItem* m_NameGraphicsItem;
    QGraphicsLineItem* m_LineUnderTitle;
    QList<HandleGraphicsItem*> m_Handles;

    // Selection Items
    DoubleArrowGraphicsItem* m_LeftDoubleArrow;
    DoubleArrowGraphicsItem* m_RightDoubleArrow;
    DoubleArrowGraphicsItem* m_TopDoubleArrow;
    DoubleArrowGraphicsItem* m_BotDoubleArrow;

    // Selection mecanisms
    bool m_isFullySelected = false;
    eConnectDirection m_SelectedHandlesDirection = eConnectionDirection_None;
    HandleGraphicsItem* m_SelectedHandleForConnectionFrom = nullptr;
    HandleGraphicsItem* m_SelectedHandleForConnectionTo = nullptr;
};

#endif // I_SQUARISHGRAPHICSITEM_H
