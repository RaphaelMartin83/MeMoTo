#ifndef I_CONNECTABLE_H
#define I_CONNECTABLE_H

#include <QString>
#include <QPoint>
#include <QRect>
#include <QGraphicsItem>

#include <cmath>

#include "I_Selectable.h"

#include <Model/ConnectionDefinitions.h>
#include "I_ConnectionHandle.h"

static const unsigned short CONNECTION_MAGNETIC_SELECTION_MIN_DIST = 50U;

class I_Connectable: public I_Selectable
{
public:
    I_Connectable(const QPoint& p_Pos, ItemModel* p_Model = nullptr):
        I_Selectable(p_Pos, false, p_Model)
    {

    }
    I_Connectable(const QJsonObject& p_Json, ItemModel* p_Model = nullptr):
        I_Selectable(p_Json, p_Model)
    {

    }

    QJsonObject toJson() const
    {
        return I_Selectable::toJson();
    }
    void fromJson(const QJsonObject& p_Json)
    {
        I_Selectable::fromJson(p_Json);
    }

    virtual QString getConnectableType() const = 0;
    virtual QList<I_ConnectionHandle*> getConnectableHandles() const = 0;
    // Assuming every connectable is contained into a rectangle
    // A connector shall be able to wrap around the connectable
    virtual QString getConnectableName() const = 0;
    virtual bool isConnectable() const {return true;}
    virtual const I_Connectable* getConnectable(const QString& p_ConnectableType,
                                                const QUuid& p_connectableID) const
    {
        if( (this->getConnectableType() == p_ConnectableType) &&
                (this->getID() == p_connectableID) )
        {
            return this;
        }
        else
        {
            return nullptr;
        }
    }

    virtual eConnectDirection getConnectDirectionFromPos(QPoint p_Pos) const
    {
        const QList<I_ConnectionHandle*> l_Handles = this->getConnectableHandles();
        const int l_handleID = I_Connectable::getNearestHandleID(l_Handles, p_Pos);

        return (-1 != l_handleID) ? l_Handles[l_handleID]->getHandlePosition() : eConnectionDirection_None;
    }

    virtual unsigned short getConnectionIDFromPos(QPoint p_Pos) const
    {
        // This method makes the hypothesis that (for comprehension)
        // All sub objects will create their handles from top to bottom and left to right
        const QList<I_ConnectionHandle*> l_Handles = this->getConnectableHandles();
        const int l_handleID = I_Connectable::getNearestHandleID(l_Handles, p_Pos);
        eConnectDirection l_ConnecDirection = eConnectionDirection_None;

        unsigned int l_ConnectorID = 0U;
        bool l_found = false;
        if( -1 != l_handleID )
        {
            l_ConnecDirection = l_Handles[l_handleID]->getHandlePosition();
            while( (false == l_found) && (l_handleID >= l_ConnectorID) )
            {
                if( l_Handles[l_handleID - l_ConnectorID]->getHandlePosition() != l_ConnecDirection )
                {
                    l_found = true;
                }
                else
                {
                    l_ConnectorID++;
                }
            }
            l_ConnectorID--;
        }
        else
        {
            l_ConnectorID = 0U;
        }

        return l_ConnectorID;
    }

    virtual QPoint getConnectionPosFromIDAndDirection(unsigned short p_ID, eConnectDirection p_Direction) const
    {
        // If the ID doesn't exist for this direction (resize), returns the max ID possible
        const QList<I_ConnectionHandle*> l_Handles = this->getConnectableHandles();
        unsigned short l_IDCounter = 0U;
        bool l_found = false;
        QPoint l_Pos;

        for( unsigned short i_Handles = 0U;
             (i_Handles < l_Handles.count()) && (false == l_found);
             i_Handles++)
        {
            if( p_Direction == l_Handles[i_Handles]->getHandlePosition() )
            {
                if( 0U == i_Handles)
                {
                    // Just in case we don't find it
                    l_Pos = l_Handles[i_Handles]->getHandleCoordinates();
                }

                if( l_IDCounter == p_ID )
                {
                    l_Pos = l_Handles[i_Handles]->getHandleCoordinates();
                    l_found = true;
                }
                else
                {
                    l_IDCounter++;
                }
            }
        }
        return l_Pos;
    }

    virtual bool wouldYouConnect(QPoint p_Pos) const
    {
        return (-1 != I_Connectable::getNearestHandleID(this->getConnectableHandles(), p_Pos));
    }
    virtual bool selectForConnection(QPoint p_Pos, eConnectionPoint p_ConnectPoint) const
    {
        bool l_ret = false;

        const QList<I_ConnectionHandle*> l_Handles = this->getConnectableHandles();
        const int l_handleID = I_Connectable::getNearestHandleID(l_Handles, p_Pos);
        I_ConnectionHandle* l_HandleCandidate = (-1 != l_handleID) ? l_Handles[l_handleID] : nullptr;

        if( (p_ConnectPoint == eConnectionPoint::eConnectionPoint_From) &&
                (nullptr != l_HandleCandidate) )
        {
            m_SelectedHandleForConnectionFrom = l_HandleCandidate;
            m_SelectedHandleForConnectionFrom->selectForConnection();
            l_ret = true;
        }
        else if ( nullptr != l_HandleCandidate )
        {
            m_SelectedHandleForConnectionTo = l_HandleCandidate;
            m_SelectedHandleForConnectionTo->selectForConnection();
            l_ret = true;
        }

        return l_ret;
    }
    virtual void unselectForConnection() const
    {
        if( nullptr != m_SelectedHandleForConnectionFrom )
        {
            // Uses the one from another interface but works for now
            m_SelectedHandleForConnectionFrom->unselect();
            m_SelectedHandleForConnectionFrom = nullptr;
        }
        if( nullptr != m_SelectedHandleForConnectionTo )
        {
            // Uses the one from another interface but works for now
            m_SelectedHandleForConnectionTo->unselect();
            m_SelectedHandleForConnectionTo = nullptr;
        }
    }
    virtual QPoint getSelectedConnectionPositionFrom() const
    {
        QPoint l_ret;

        if( nullptr != m_SelectedHandleForConnectionFrom )
        {
            l_ret = m_SelectedHandleForConnectionFrom->getHandleCoordinates();
        }
        else
        {
            // Woops
            l_ret.setX(0);
            l_ret.setY(0);
        }

        return l_ret;
    }
    virtual QPoint getSelectedConnectionPositionTo() const
    {
        QPoint l_ret;

        if( nullptr != m_SelectedHandleForConnectionTo )
        {
            l_ret = m_SelectedHandleForConnectionTo->getHandleCoordinates();
        }
        else
        {
            // Woops
            l_ret.setX(0);
            l_ret.setY(0);
        }

        return l_ret;
    }

private:
    // Returns -1 if there is no handle close enough
    static int getNearestHandleID(const QList<I_ConnectionHandle*>& p_Handles, const QPoint& p_Pos)
    {
        int l_Ret = -1;
        int l_dist = CONNECTION_MAGNETIC_SELECTION_MIN_DIST;
        for( int i_handles = 0; i_handles < p_Handles.count(); i_handles++ )
        {
            const QPoint l_Coordinates = p_Handles[i_handles]->getHandleCoordinates();
            const int l_tmpDist = std::sqrt(std::pow(p_Pos.x() - l_Coordinates.x(), 2) +
                                            std::pow(p_Pos.y() - l_Coordinates.y(), 2));
            if( l_tmpDist < l_dist )
            {
                l_dist = l_tmpDist;
                l_Ret = i_handles;
            }
        }
        return l_Ret;
    }

    mutable I_ConnectionHandle* m_SelectedHandleForConnectionFrom = nullptr;
    mutable I_ConnectionHandle* m_SelectedHandleForConnectionTo = nullptr;
};

#endif // I_CONNECTABLE_H
