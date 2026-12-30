#ifndef I_ARROWGRAPHICSITEM_H
#define I_ARROWGRAPHICSITEM_H

#include <GraphicsItems/I_ConfigurableConnectorGraphicsItem.h>

// A connector with an arrow on its end
class I_ArrowGraphicsItem:
        public I_ConfigurableConnectorGraphicsItem
{
public:
    I_ArrowGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container,
            ConnectorModel* p_Model,
            Qt::PenStyle p_LineStyle = Qt::SolidLine);
    I_ArrowGraphicsItem(
            const I_Connectable* p_ConnectFrom,
            const I_Connectable* p_ConnectTo,
            const QPoint& p_fromPoint,
            const QPoint& p_toPoint,
            I_ConnectableContainer* p_Container,
            const QList<QPoint>& p_ForcedPath,
            ConnectorModel* p_Model,
            Qt::PenStyle p_LineStyle = Qt::SolidLine);
    I_ArrowGraphicsItem(const QJsonObject& p_JsonObject,
            I_ConnectableContainer* p_Container,
            ConnectorModel* p_Model,
            Qt::PenStyle p_LineStyle = Qt::SolidLine);

    // I_Selectable
    QStringList getSearchFields() const;
    QString getDataFromField(const QString& p_FieldName) const;

protected:
    void refreshDisplay();
    void clear();

private:
    void setupArrow();

    Qt::PenStyle m_LineStyle;
    QList<QGraphicsLineItem*> m_Arrow;
};

#endif // I_ARROWGRAPHICSITEM_H
