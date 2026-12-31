#ifndef CONNECTORMODEL_H
#define CONNECTORMODEL_H

#include <QList>

#include <Model/ConnectionDefinitions.h>
#include <Model/ItemModel.h>

// Has everything the implementations need, and is the base of the other connectors
class ConnectorModel:
        public ItemModel
{
public:
    QJsonObject toJson() const;
    void fromJson(const QJsonObject& p_Json);

    // Where an end of the connector is attached
    struct End
    {
        QString m_ItemType;
        QUuid m_ItemID;
        eConnectDirection m_Direction = eConnectionDirection_None;
        // The number of the handle in this direction
        unsigned short m_HandleNumber = 0U;
    };

    End m_From;
    End m_To;

    // The points between both ends, when they have been chosen by the user.
    // Otherwise the path is not saved, it is computed when the connector is displayed.
    bool m_isPathForced = false;
    QList<QPoint> m_ForcedPath;

    // Only saved by the connectors for which the user can choose it
    bool m_isCurved = false;

protected:
    void routeTypeToJson(QJsonObject& p_rJson) const;
};

#endif // CONNECTORMODEL_H
