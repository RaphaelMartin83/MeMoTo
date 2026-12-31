#ifndef REGIONGRAPHICSITEM_H
#define REGIONGRAPHICSITEM_H

#include <CommonGraphics/I_SquarishGraphicsItem.h>

// A part of a state. The regions of a state are active at the same time, each one has its own initial state.
class RegionGraphicsItem:
        public I_SquarishGraphicsItem
{
public:
    RegionGraphicsItem(const QPoint& p_Pos);
    RegionGraphicsItem(const QJsonObject& p_Json);

    // I_Connectable: only its content can be connected
    QString getConnectableType() const;
    bool wouldYouConnect(QPoint p_Pos) const;

    // I_Selectable
    QString getSelectableType() const;
    QStringList getSearchFields() const;
    QString getDataFromField(const QString& p_FieldName) const;

    // I_Serializable
    QString getSerializableName() const;

    static const char* SERIALIZABLE_NAME;
};

#endif // REGIONGRAPHICSITEM_H
