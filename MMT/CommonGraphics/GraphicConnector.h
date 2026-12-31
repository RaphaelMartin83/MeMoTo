#ifndef GRAPHICCONNECTOR_H
#define GRAPHICCONNECTOR_H

#include <Engine/Connector.h>
#include <CommonGraphics/HandleGraphicsItem.h>
#include <GraphicsItems/TransitionGraphicsLabel.h>
#include <CommonGraphics/GraphicsBezierCurve.h>

class GraphicConnector:
        public Connector
{
public:
    GraphicConnector(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container,
            ConnectorModel* p_Model = nullptr);
    GraphicConnector(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container,
            const QList<QPoint>& p_ForcedPath,
            ConnectorModel* p_Model = nullptr);
    GraphicConnector(const QJsonObject& p_JsonObject,
                     I_ConnectableContainer* p_Container,
                     ConnectorModel* p_Model = nullptr);

    bool isCurved() const;
    void setCurved(bool p_isCurved);

    void setEndReduction(int endReduction);
    void setStartReduction(int startReduction);

    // I_Selectable
    void select();
    void select(QPoint p_Pos);
    void unselect();
    void move(QPoint p_Pos);
    QPoint getPos() const;
    bool isItYou(QPoint p_Pos) const;
    bool isSelected() const;
    bool isFullySelected() const;
    QPoint getFocusPosition() const;
    virtual QRect getCollisionRectangle() const { return QRect(); }

    void route(QPoint p_From, QPoint p_To);
    virtual void reroute();

protected:
    void clear();
    void setupLines();
    void setupCurve();
    void setupHandles();
    void deleteHandles();
    virtual void refreshDisplay();
    void selectAllHandles();
    qreal getFirstAngle() const;
    qreal getLastLineAngle() const;
    void setLinesPen(QPen p_Pen);
    unsigned short getThickness() const;

private:
    QList<QGraphicsLineItem*> m_Lines;
    GraphicsBezierCurve* m_Curve;
    QList<HandleGraphicsItem*> m_Handles;

    int m_SelectedHandleID;
    bool m_isFullySelected;
    int m_endReduction;
    int m_startReduction;
};

#endif // GRAPHICCONNECTOR_H
