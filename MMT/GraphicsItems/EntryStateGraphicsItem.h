#ifndef ENTRYSTATEGRAPHICSITEM_H
#define ENTRYSTATEGRAPHICSITEM_H

#include <GraphicsItems/I_CircleStateGraphicsItem.h>

class EntryStateGraphicsItem:
        public I_CircleStateGraphicsItem
{
public:
    EntryStateGraphicsItem(const QPoint& p_Pos);
    EntryStateGraphicsItem(const QJsonObject& p_JsonObject);

    // I_Connectable interface
    QString getConnectableType() const;

    // I_Serializable
    QJsonObject toJson() const;
    void fromJson(const QJsonObject& p_Json);
    QString getSerializableName() const;

    static const char* SERIALIZABLE_NAME;

private:
    QString m_Name;
};

#endif // ENTRYSTATEGRAPHICSITEM_H
