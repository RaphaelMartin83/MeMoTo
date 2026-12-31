#ifndef DIAGRAMLAYOUT_H
#define DIAGRAMLAYOUT_H

#include <QList>
#include <QMap>
#include <QRect>
#include <QSize>
#include <QUuid>

#include <Model/ConnectionDefinitions.h>
#include <Model/ConnectorModel.h>
#include <Model/DiagramModel.h>

#include "PathFinder.h"

class ItemModel;

// Gives a size, a position and paths to the items of a diagram which has none.
//
// Items are placed on layers, so that connectors go down as much as possible: from a state to the next one, and
// from a base class to the ones which inherit from it. Then the items of each layer are sorted to avoid crossings,
// and aligned with the ones they are connected to.
// The content of a container is placed first, then the container is only one big item.
//
// Between items of the same container, paths are only forced when the automatic ones would go through other items,
// or on each other. The other paths are found at the end, once everything is placed.
class DiagramLayout
{
public:
    // The top left corner of the items is at (0, 0). Paths may go a little further, to go round them.
    void arrange(DiagramModel& p_rModel);

private:
    struct Node
    {
        ItemModel* m_Item = nullptr; // Null for the ones which only let a long connector go through a layer
        bool m_isBox = false; // Otherwise it can only be connected in the middle of its sides
        bool m_isChoice = false;
        QSize m_Size;
        QSize m_Content;
        int m_right = 0; // Room needed on the right, for the connectors from the item to itself
        int m_layer = 0;
        int m_x = 0; // Middle
        int m_y = 0;

        int left() const { return m_x - m_Size.width() / 2; }
        int right() const { return m_x + m_Size.width() / 2; }
        int top() const { return m_y - m_Size.height() / 2; }
        int bottom() const { return m_y + m_Size.height() / 2; }
    };
    struct Edge
    {
        ConnectorModel* m_Connector = nullptr;
        // Whether the ends of the connector are the ones of the edge, otherwise these ones only contain them
        bool m_isFromHere = true;
        bool m_isToHere = true;
        bool m_isFromUpper = true;
        int m_label = 0; // Width
        int m_fromCardinality = 0; // Widths
        int m_toCardinality = 0;
        QList<int> m_Nodes; // From the upper one to the lower one
        int m_upperX = 0;
        int m_lowerX = 0;
        // The side of the upper one
        eConnectDirection m_upperSide = eConnectionDirection_Bottom;
        QList<int> m_Tracks; // Between each layer
    };
    typedef QList<int> Layer;

    // Returns the size of the content, whose top left corner is at (0, 0)
    QSize arrangeContent(DiagramModel& p_rContent, const QUuid& p_Container);
    Node createNode(DiagramModel::Item p_Item);
    void readContainers(const DiagramModel& p_Model, const QUuid& p_Container);
    // The item which has p_ID, or contains it, among the ones of p_Container. Null if there is none.
    QUuid getAncestorIn(const QUuid& p_ID, const QUuid& p_Container) const;

    // Works on the items which are connected together. Returns the area they take.
    QRect arrangeConnected(QList<int> p_Nodes, QList<int> p_Edges);
    void computeLayers(const QList<int>& p_Nodes, const QList<int>& p_Edges);
    void cutLongEdges(QList<int>& p_rNodes, const QList<int>& p_Edges);
    void sortLayers();
    int countCrossings() const;
    void alignLayers();
    void connectSides(const QList<int>& p_Nodes, const QList<int>& p_Edges);
    void spreadOnSide(int p_node, const QList<int>& p_Edges, bool p_isTop);
    void placeLayers(const QList<int>& p_Edges);
    void writePaths(const QList<int>& p_Edges);
    void connectToItself(int p_node);
    void connectOthers();
    void connectOther(ConnectorModel& p_rConnector, PathFinder& p_rFinder);

    // Once everything is placed
    QRect getArea(const QUuid& p_ID) const;
    bool isBox(const QUuid& p_ID) const;
    QPoint getEndPoint(const ConnectorModel::End& p_End) const;
    QList<PathFinder::End> getPossibleEnds(const QUuid& p_ID) const;

    void moveContent(DiagramModel& p_rContent, const QUuid& p_Container, const QPoint& p_Offset);
    // The number of the handle which is at this distance of the beginning of the side
    static unsigned short getHandle(int p_distance);
    static int getLabelWidth(const ConnectorModel& p_Connector);

    QList<ConnectorModel*> m_Connectors;
    // Null for the items of the diagram itself
    QMap<QUuid, QUuid> m_Containers;
    QMap<QUuid, ItemModel*> m_Items;
    QMap<QUuid, QSize> m_Sizes;
    // The connectors whose path is written with the content of a container
    QMap<QUuid, QList<ConnectorModel*>> m_Written;

    // Data of the content being arranged
    QList<Node> m_Nodes;
    QList<Edge> m_Edges;
    QMap<int, QList<ConnectorModel*>> m_ToItself;
    QList<Layer> m_Layers;
    // Of each node, on the previous and next layers
    QMap<int, QList<int>> m_Uppers;
    QMap<int, QList<int>> m_Lowers;
};

#endif // DIAGRAMLAYOUT_H
