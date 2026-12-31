#include <QSet>

#include <algorithm>
#include <cmath>
#include <functional>

#include <Model/AssociationModel.h>
#include <Model/ChoiceModel.h>
#include <Model/CircleStateModel.h>
#include <Model/ClassModel.h>
#include <Model/ItemTypes.h>
#include <Model/NoteModel.h>
#include <Model/OwnershipModel.h>
#include <Model/RelationStyle.h>
#include <Model/StateModel.h>
#include <Model/TransitionModel.h>

#include "DiagramLayout.h"

// Everything has to be on the grid. Sizes are multiples of twice its span, as positions are in the middle.
static const int GRID = 20;
// Distance between two handles of a box
static const int HANDLES_DISTANCE = 5;

// Room for the paths which go round the whole diagram
static const int AROUND_DISTANCE = 100;

static const int SMALL_ITEM_SIZE = 80; // Choices and circles
static const QSize MIN_BOX_SIZE(200, 120);
static const QSize BAR_SIZE(160, 40);
static const QSize MIN_NOTE_SIZE(160, 80);
// Longer lines are cut
static const int MAX_NOTE_LINE = 40;
// Boxes grow to keep this distance around their content
static const int CONTAINER_MARGIN = 100;

static const int NODES_DISTANCE = 100;
static const int LANES_DISTANCE = 40;
static const int LAYERS_DISTANCE = 120;
static const int TRACKS_DISTANCE = 20;
// Labels are next to the items, there shall be no line there
static const int LABELS_HEIGHT = 40;
static const int SELF_CONNECTOR_WIDTH = 160;
static const int SELF_CONNECTOR_HEIGHT = 60;

// There is no font without graphics: these are large enough for the usual ones
static const int CHARACTER_WIDTH = 8;
static const int LINE_HEIGHT = 18;
static const int BOX_TITLE_HEIGHT = 30;

static const int SORTING_PASSES = 12;
static const int ALIGNMENT_PASSES = 12;

static int roundUp(int p_value, int p_multiple)
{
    return ((p_value + p_multiple - 1) / p_multiple) * p_multiple;
}
static int roundToGrid(double p_value)
{
    return static_cast<int>(std::floor(p_value / GRID + 0.5)) * GRID;
}
static int getWidth(const QString& p_Text)
{
    return p_Text.size() * CHARACTER_WIDTH;
}

// Room to add between two connectors for the cardinality of the second one. Nothing for the usual ones: 1, 0..*
static int getRoomBefore(int p_cardinality)
{
    return roundUp(qMax(0, p_cardinality + GRID - LANES_DISTANCE), GRID);
}

static QSize getNoteSize(const NoteModel& p_Note)
{
    int l_length = 0;
    int l_lines = 0;
    for( const QString& i_line: p_Note.m_Text.split('\n') )
    {
        l_length = qMax<int>(l_length, qMin<int>(i_line.size(), MAX_NOTE_LINE));
        l_lines += 1 + i_line.size() / MAX_NOTE_LINE;
    }
    return QSize(l_length * CHARACTER_WIDTH + 2 * GRID, l_lines * LINE_HEIGHT + GRID).expandedTo(MIN_NOTE_SIZE);
}

// Room taken by the texts of a box
static QSize getTextSize(const BoxModel& p_Box)
{
    int l_width = getWidth(p_Box.m_Name);
    int l_height = BOX_TITLE_HEIGHT;

    const StateModel* l_State = dynamic_cast<const StateModel*>(&p_Box);
    if( nullptr != l_State )
    {
        l_width = qMax(l_width, getWidth("-> " + l_State->m_EntryAction));
        l_width = qMax(l_width, getWidth("-> " + l_State->m_ExitAction));
        l_width = qMax(l_width, getWidth(l_State->m_Stereotype));
        if( !(l_State->m_EntryAction + l_State->m_ExitAction + l_State->m_Stereotype).isEmpty() )
        {
            l_height += 3 * LINE_HEIGHT;
        }
        if( !l_State->m_Description.isEmpty() )
        {
            // It is always at the same place, under the other ones
            l_height = BOX_TITLE_HEIGHT + (3 + l_State->m_Description.count()) * LINE_HEIGHT;
        }
        for( const QString& i_line: l_State->m_Description )
        {
            l_width = qMax(l_width, getWidth(i_line));
        }
    }

    const ClassModel* l_Class = dynamic_cast<const ClassModel*>(&p_Box);
    if( (nullptr != l_Class) && !l_Class->m_Stereotype.isEmpty() )
    {
        l_width = qMax(l_width, getWidth(l_Class->m_Stereotype));
        l_height += LINE_HEIGHT;
    }
    if( (nullptr != l_Class) && !l_Class->m_isContentToHide )
    {
        for( const QString& i_member: l_Class->m_Methods + l_Class->m_Attributes )
        {
            l_width = qMax(l_width, getWidth(i_member));
        }
        // With the titles, and the lines between both lists
        l_height += LINE_HEIGHT * (l_Class->m_Methods.isEmpty() ? 0 : (l_Class->m_Methods.count() + 2));
        l_height += LINE_HEIGHT * (l_Class->m_Attributes.isEmpty() ? 0 : (l_Class->m_Attributes.count() + 3));
    }

    return QSize(l_width + 2 * GRID, l_height);
}

void DiagramLayout::arrange(DiagramModel& p_rModel)
{
    m_Connectors.clear();
    m_Containers.clear();
    m_Items.clear();
    m_Sizes.clear();
    m_Written.clear();

    this->readContainers(p_rModel, QUuid());
    for( const QString& i_type: p_rModel.getTypes() )
    {
        for( const DiagramModel::Item& i_item: p_rModel.getItems(i_type) )
        {
            ConnectorModel* l_Connector = dynamic_cast<ConnectorModel*>(i_item.get());
            if( (nullptr != l_Connector) &&
                m_Containers.contains(l_Connector->m_From.m_ItemID) && m_Containers.contains(l_Connector->m_To.m_ItemID) )
            {
                m_Connectors.append(l_Connector);
            }
        }
    }

    this->arrangeContent(p_rModel, QUuid());
    this->connectOthers();
}

void DiagramLayout::readContainers(const DiagramModel& p_Model, const QUuid& p_Container)
{
    for( const QString& i_type: p_Model.getTypes() )
    {
        for( const DiagramModel::Item& i_item: p_Model.getItems(i_type) )
        {
            if( nullptr != dynamic_cast<const ConnectorModel*>(i_item.get()) )
            {
                continue;
            }
            m_Containers.insert(i_item->m_ID, p_Container);
            m_Items.insert(i_item->m_ID, i_item.get());

            const ContainerModel* l_Container = dynamic_cast<const ContainerModel*>(i_item.get());
            if( nullptr != l_Container )
            {
                this->readContainers(l_Container->m_Contained, l_Container->m_ID);
            }
        }
    }
}
QUuid DiagramLayout::getAncestorIn(const QUuid& p_ID, const QUuid& p_Container) const
{
    QUuid l_Ret = p_ID;
    while( !l_Ret.isNull() && (p_Container != m_Containers[l_Ret]) )
    {
        l_Ret = m_Containers[l_Ret];
    }
    return l_Ret;
}

DiagramLayout::Node DiagramLayout::createNode(DiagramModel::Item p_Item)
{
    Node l_Ret;
    l_Ret.m_Item = p_Item.get();
    l_Ret.m_Size = QSize(SMALL_ITEM_SIZE, SMALL_ITEM_SIZE);

    BoxModel* l_Box = dynamic_cast<BoxModel*>(p_Item.get());
    if( nullptr != l_Box )
    {
        const QSize l_Text = getTextSize(*l_Box);
        l_Ret.m_isBox = true;
        l_Ret.m_Size = MIN_BOX_SIZE.expandedTo(l_Text);

        if( !l_Box->m_Contained.isEmpty() )
        {
            const QSize l_Content = this->arrangeContent(l_Box->m_Contained, l_Box->m_ID);
            l_Ret.m_Content = l_Content;
            l_Ret.m_Size = l_Ret.m_Size.expandedTo(QSize(l_Content.width() + 2 * CONTAINER_MARGIN,
                                                         l_Content.height() + CONTAINER_MARGIN +
                                                             roundUp(l_Text.height() + CONTAINER_MARGIN, GRID)));
        }
    }
    if( nullptr != dynamic_cast<RectangleModel*>(p_Item.get()) )
    {
        // Can be connected as the boxes are
        const NoteModel* l_Note = dynamic_cast<const NoteModel*>(p_Item.get());
        l_Ret.m_isBox = true;
        l_Ret.m_Size = (nullptr != l_Note) ? getNoteSize(*l_Note) : BAR_SIZE;
    }
    l_Ret.m_isChoice = (nullptr != dynamic_cast<ChoiceModel*>(p_Item.get()));

    return l_Ret;
}

QSize DiagramLayout::arrangeContent(DiagramModel& p_rContent, const QUuid& p_Container)
{
    // The content of the containers first, as it uses the same members
    QList<Node> l_Nodes;
    QMap<QUuid, int> l_Numbers;
    for( const char* i_type: {ItemTypes::INITIAL_STATE, ItemTypes::ENTRY_STATE, ItemTypes::STATE, ItemTypes::CHOICE,
                              ItemTypes::FORK, ItemTypes::JOIN, ItemTypes::FINAL_STATE, ItemTypes::REGION,
                              ItemTypes::NAMESPACE, ItemTypes::CLASS, ItemTypes::EXTERNAL_CLASS, ItemTypes::NOTE} )
    {
        for( const DiagramModel::Item& i_item: p_rContent.getItems(i_type) )
        {
            l_Numbers.insert(i_item->m_ID, l_Nodes.count());
            l_Nodes.append(this->createNode(i_item));
        }
    }

    m_Nodes = l_Nodes;
    m_Edges.clear();
    m_ToItself.clear();
    for( ConnectorModel* i_connector: m_Connectors )
    {
        const QUuid l_From = i_connector->m_From.m_ItemID;
        const QUuid l_To = i_connector->m_To.m_ItemID;
        const QUuid l_FromHere = this->getAncestorIn(l_From, p_Container);
        const QUuid l_ToHere = this->getAncestorIn(l_To, p_Container);
        if( l_FromHere.isNull() || l_ToHere.isNull() )
        {
            continue;
        }
        const bool l_isDirect = (l_From == l_FromHere) && (l_To == l_ToHere);
        if( l_FromHere == l_ToHere )
        {
            if( l_isDirect )
            {
                m_ToItself[l_Numbers[l_From]].append(i_connector);
            }
            continue;
        }

        Edge l_Edge;
        l_Edge.m_Connector = i_connector;
        l_Edge.m_isFromHere = (l_From == l_FromHere);
        l_Edge.m_isToHere = (l_To == l_ToHere);
        l_Edge.m_label = l_Edge.m_isFromHere ? DiagramLayout::getLabelWidth(*i_connector) : 0;
        l_Edge.m_Nodes << l_Numbers[l_FromHere] << l_Numbers[l_ToHere];
        // What the arrow goes to is under, but base classes are above
        const RelationModel* l_Relation = dynamic_cast<const RelationModel*>(i_connector);
        const AssociationModel* l_Association = dynamic_cast<const AssociationModel*>(i_connector);
        bool l_isUpward = (nullptr != l_Relation) && (nullptr == dynamic_cast<const OwnershipModel*>(i_connector));
        if( nullptr != l_Relation )
        {
            l_Edge.m_fromCardinality = l_Edge.m_isFromHere ? getWidth(l_Relation->m_FromCardinality) : 0;
            l_Edge.m_toCardinality = l_Edge.m_isToHere ? getWidth(l_Relation->m_ToCardinality) : 0;
        }
        if( nullptr != l_Association )
        {
            const RelationStyle& l_Style = l_Association->m_Style;
            l_isUpward = (eRelationTip_Triangle == l_Style.m_ToTip) ||
                         ((eRelationTip_Arrow == l_Style.m_FromTip) && (eRelationTip_None == l_Style.m_ToTip));
        }
        if( l_isUpward )
        {
            l_Edge.m_isFromUpper = false;
            std::reverse(l_Edge.m_Nodes.begin(), l_Edge.m_Nodes.end());
        }
        m_Edges.append(l_Edge);
    }

    // Boxes have to be large enough for the labels, whatever the side
    for( int i_node = 0; i_node < m_Nodes.count(); i_node++ )
    {
        Node& l_rNode = m_Nodes[i_node];
        int l_labels = 0;
        int l_edges = 0;
        for( const Edge& i_edge: m_Edges )
        {
            const bool l_isFrom = (i_node == (i_edge.m_isFromUpper ? i_edge.m_Nodes.first() : i_edge.m_Nodes.last()));
            l_edges += i_edge.m_Nodes.contains(i_node) ? 1 : 0;
            l_labels += l_isFrom ? i_edge.m_label : 0;
            l_labels += i_edge.m_Nodes.contains(i_node) ? getRoomBefore(l_isFrom ? i_edge.m_fromCardinality : i_edge.m_toCardinality) : 0;
        }
        for( const ConnectorModel* i_connector: m_ToItself[i_node] )
        {
            l_rNode.m_right = qMax(l_rNode.m_right, SELF_CONNECTOR_WIDTH);
            l_rNode.m_right = qMax(l_rNode.m_right, roundUp(DiagramLayout::getLabelWidth(*i_connector), GRID));
        }
        if( l_rNode.m_isBox )
        {
            const int l_toItself = m_ToItself[i_node].count();
            l_rNode.m_Size = l_rNode.m_Size.expandedTo(QSize((l_edges + 1) * LANES_DISTANCE + l_labels,
                                                             (0 == l_toItself) ? 0 : ((l_toItself + 1) * SELF_CONNECTOR_HEIGHT)));
        }
        l_rNode.m_Size = QSize(roundUp(l_rNode.m_Size.width(), 2 * GRID), roundUp(l_rNode.m_Size.height(), 2 * GRID));
    }

    // Each group of connected items is placed on its own
    QList<int> l_Groups;
    for( int i_node = 0; i_node < m_Nodes.count(); i_node++ )
    {
        l_Groups.append(i_node);
    }
    for( const Edge& i_edge: m_Edges )
    {
        const int l_kept = l_Groups[i_edge.m_Nodes.first()];
        const int l_replaced = l_Groups[i_edge.m_Nodes.last()];
        std::replace(l_Groups.begin(), l_Groups.end(), l_replaced, l_kept);
    }
    const int l_nodesCount = m_Nodes.count();
    const int l_edgesCount = m_Edges.count();
    struct Group
    {
        QList<int> m_Nodes;
        QList<int> m_Edges;
        QRect m_Area;
    };
    QList<Group> l_Arranged;
    qint64 l_totalArea = 0;
    int l_width = 0;
    for( int i_group = 0; i_group < l_nodesCount; i_group++ )
    {
        Group l_Group;
        for( int i_node = 0; i_node < l_nodesCount; i_node++ )
        {
            if( i_group == l_Groups[i_node] )
            {
                l_Group.m_Nodes.append(i_node);
            }
        }
        if( l_Group.m_Nodes.isEmpty() )
        {
            continue;
        }
        for( int i_edge = 0; i_edge < l_edgesCount; i_edge++ )
        {
            if( i_group == l_Groups[m_Edges[i_edge].m_Nodes.first()] )
            {
                l_Group.m_Edges.append(i_edge);
            }
        }
        l_Group.m_Area = this->arrangeConnected(l_Group.m_Nodes, l_Group.m_Edges);
        l_totalArea += static_cast<qint64>(l_Group.m_Area.width() + NODES_DISTANCE) * (l_Group.m_Area.height() + NODES_DISTANCE);
        l_width = qMax(l_width, l_Group.m_Area.width());
        l_Arranged.append(l_Group);
    }

    // Then they are placed side by side, on several rows. The biggest ones first.
    std::stable_sort(l_Arranged.begin(), l_Arranged.end(), [](const Group& p_First, const Group& p_Second)
    {
        return p_First.m_Area.height() > p_Second.m_Area.height();
    });
    l_width = qMax(l_width, static_cast<int>(1.5 * std::sqrt(static_cast<double>(l_totalArea))));
    QPoint l_Position(0, 0);
    int l_rowHeight = 0;
    QSize l_Ret(0, 0);
    for( const Group& i_group: l_Arranged )
    {
        if( (0 != l_Position.x()) && (l_Position.x() + i_group.m_Area.width() > l_width) )
        {
            l_Position = QPoint(0, l_Position.y() + l_rowHeight + NODES_DISTANCE);
            l_rowHeight = 0;
        }
        const QPoint l_Offset = l_Position - i_group.m_Area.topLeft();
        for( int i_node: i_group.m_Nodes )
        {
            m_Nodes[i_node].m_x += l_Offset.x();
            m_Nodes[i_node].m_y += l_Offset.y();
        }
        for( int i_edge: i_group.m_Edges )
        {
            for( QPoint& i_point: m_Edges[i_edge].m_Connector->m_ForcedPath )
            {
                i_point += l_Offset;
            }
            m_Written[p_Container].append(m_Edges[i_edge].m_Connector);
        }
        l_rowHeight = qMax(l_rowHeight, i_group.m_Area.height());
        l_Ret = l_Ret.expandedTo(QSize(l_Position.x() + i_group.m_Area.width(), l_Position.y() + i_group.m_Area.height()));
        l_Position.rx() += i_group.m_Area.width() + NODES_DISTANCE;
    }

    for( int i_node = 0; i_node < l_nodesCount; i_node++ )
    {
        const Node& l_Node = m_Nodes[i_node];
        l_Node.m_Item->m_Position = QPoint(l_Node.m_x, l_Node.m_y);
        m_Sizes.insert(l_Node.m_Item->m_ID, l_Node.m_Size);
        this->connectToItself(i_node);

        BoxModel* l_Box = dynamic_cast<BoxModel*>(l_Node.m_Item);
        ChoiceModel* l_Choice = dynamic_cast<ChoiceModel*>(l_Node.m_Item);
        CircleStateModel* l_Circle = dynamic_cast<CircleStateModel*>(l_Node.m_Item);
        RectangleModel* l_Rectangle = dynamic_cast<RectangleModel*>(l_Node.m_Item);
        if( nullptr != l_Box )
        {
            const int l_margin = (l_Node.m_Size.width() - l_Node.m_Content.width()) / 2;
            l_Box->m_Width = l_Node.m_Size.width();
            l_Box->m_Height = l_Node.m_Size.height();
            this->moveContent(l_Box->m_Contained, l_Box->m_ID,
                              QPoint(roundToGrid(l_Node.left() + l_margin),
                                     l_Node.top() + roundUp(getTextSize(*l_Box).height() + CONTAINER_MARGIN, GRID)));
        }
        else if( nullptr != l_Choice )
        {
            l_Choice->m_Width = l_Node.m_Size.width();
            l_Choice->m_Height = l_Node.m_Size.height();
        }
        else if( nullptr != l_Circle )
        {
            l_Circle->m_Diameter = l_Node.m_Size.width();
        }
        else if( nullptr != l_Rectangle )
        {
            l_Rectangle->m_Width = l_Node.m_Size.width();
            l_Rectangle->m_Height = l_Node.m_Size.height();
        }
    }

    return l_Ret;
}

void DiagramLayout::moveContent(DiagramModel& p_rContent, const QUuid& p_Container, const QPoint& p_Offset)
{
    if( p_rContent.isEmpty() )
    {
        return;
    }

    p_rContent.translate(p_Offset);

    // Connectors belong to the diagram, whatever contains their ends
    QList<QUuid> l_Containers(1, p_Container);
    while( !l_Containers.isEmpty() )
    {
        const QUuid l_Container = l_Containers.takeFirst();
        for( ConnectorModel* i_connector: m_Written.value(l_Container) )
        {
            for( QPoint& i_point: i_connector->m_ForcedPath )
            {
                i_point += p_Offset;
            }
        }
        l_Containers += m_Containers.keys(l_Container);
    }
}

QRect DiagramLayout::arrangeConnected(QList<int> p_Nodes, QList<int> p_Edges)
{
    this->computeLayers(p_Nodes, p_Edges);
    this->cutLongEdges(p_Nodes, p_Edges);
    this->sortLayers();
    this->alignLayers();
    this->connectSides(p_Nodes, p_Edges);
    this->placeLayers(p_Edges);
    this->writePaths(p_Edges);

    QRect l_Ret;
    for( int i_node: p_Nodes )
    {
        const Node& l_Node = m_Nodes[i_node];
        // At least one pixel, otherwise it is ignored
        l_Ret = l_Ret.united(QRect(l_Node.left(), l_Node.top(), qMax(1, l_Node.m_Size.width() + l_Node.m_right),
                                   qMax(1, l_Node.m_Size.height())));
    }
    // The next ones have to be on the grid too
    return QRect(l_Ret.topLeft(), QSize(roundUp(l_Ret.width(), GRID), roundUp(l_Ret.height(), GRID)));
}

void DiagramLayout::computeLayers(const QList<int>& p_Nodes, const QList<int>& p_Edges)
{
    QMap<int, QList<int>> l_Leaving;
    QSet<int> l_Reached;
    for( int i_edge: p_Edges )
    {
        l_Leaving[m_Edges[i_edge].m_Nodes.first()].append(i_edge);
        l_Reached.insert(m_Edges[i_edge].m_Nodes.last());
    }

    // Begin with the ones nothing goes to
    QList<int> l_Beginnings = p_Nodes;
    std::stable_partition(l_Beginnings.begin(), l_Beginnings.end(), [&l_Reached](int p_node)
    {
        return !l_Reached.contains(p_node);
    });

    // Goes through the connectors, and turns round the ones which come back to an item being visited.
    // Without recursion: there may be a lot of items.
    QMap<int, int> l_Next; // The next edge to follow for the nodes which have been visited
    QList<int> l_Finished;
    for( int i_beginning: l_Beginnings )
    {
        if( l_Next.contains(i_beginning) )
        {
            continue;
        }
        QList<int> l_Path(1, i_beginning);
        QSet<int> l_OnPath{i_beginning};
        l_Next.insert(i_beginning, 0);
        while( !l_Path.isEmpty() )
        {
            const int l_node = l_Path.last();
            const QList<int>& l_Edges = l_Leaving[l_node];
            if( l_Next[l_node] >= l_Edges.count() )
            {
                l_Path.removeLast();
                l_OnPath.remove(l_node);
                l_Finished.prepend(l_node);
                continue;
            }

            Edge& l_rEdge = m_Edges[l_Edges[l_Next[l_node]++]];
            const int l_lower = l_rEdge.m_Nodes.last();
            if( l_OnPath.contains(l_lower) )
            {
                std::reverse(l_rEdge.m_Nodes.begin(), l_rEdge.m_Nodes.end());
                l_rEdge.m_isFromUpper = !l_rEdge.m_isFromUpper;
            }
            else if( !l_Next.contains(l_lower) )
            {
                l_Path.append(l_lower);
                l_OnPath.insert(l_lower);
                l_Next.insert(l_lower, 0);
            }
        }
    }

    // Now each item comes before the ones it goes to
    l_Leaving.clear();
    l_Reached.clear();
    for( int i_edge: p_Edges )
    {
        l_Leaving[m_Edges[i_edge].m_Nodes.first()].append(i_edge);
        l_Reached.insert(m_Edges[i_edge].m_Nodes.last());
    }
    for( int i_node: l_Finished )
    {
        for( int i_edge: l_Leaving[i_node] )
        {
            Node& l_rLower = m_Nodes[m_Edges[i_edge].m_Nodes.last()];
            l_rLower.m_layer = qMax(l_rLower.m_layer, m_Nodes[i_node].m_layer + 1);
        }
    }
    // The first ones do not need to be far from what they go to
    for( int i_node: l_Finished )
    {
        if( !l_Reached.contains(i_node) && !l_Leaving[i_node].isEmpty() )
        {
            int l_layer = m_Nodes.count();
            for( int i_edge: l_Leaving[i_node] )
            {
                l_layer = qMin(l_layer, m_Nodes[m_Edges[i_edge].m_Nodes.last()].m_layer - 1);
            }
            m_Nodes[i_node].m_layer = l_layer;
        }
    }

    // In the order of the visit, what is connected begins close
    m_Layers.clear();
    for( int i_node: l_Finished )
    {
        while( m_Layers.count() <= m_Nodes[i_node].m_layer )
        {
            m_Layers.append(Layer());
        }
        m_Layers[m_Nodes[i_node].m_layer].append(i_node);
    }
}

void DiagramLayout::cutLongEdges(QList<int>& p_rNodes, const QList<int>& p_Edges)
{
    m_Uppers.clear();
    m_Lowers.clear();

    for( int i_edge: p_Edges )
    {
        QList<int>& l_rNodes = m_Edges[i_edge].m_Nodes;
        const int l_lower = l_rNodes.takeLast();
        for( int i_layer = m_Nodes[l_rNodes.first()].m_layer + 1; i_layer < m_Nodes[l_lower].m_layer; i_layer++ )
        {
            Node l_Lane;
            l_Lane.m_Size = QSize(0, 0);
            l_Lane.m_layer = i_layer;
            l_rNodes.append(m_Nodes.count());
            p_rNodes.append(m_Nodes.count());
            m_Layers[i_layer].append(m_Nodes.count());
            m_Nodes.append(l_Lane);
        }
        l_rNodes.append(l_lower);

        for( int i_node = 1; i_node < l_rNodes.count(); i_node++ )
        {
            m_Lowers[l_rNodes[i_node - 1]].append(l_rNodes[i_node]);
            m_Uppers[l_rNodes[i_node]].append(l_rNodes[i_node - 1]);
        }
    }
}

int DiagramLayout::countCrossings() const
{
    int l_Ret = 0;
    for( int i_layer = 1; i_layer < m_Layers.count(); i_layer++ )
    {
        // Sorted by upper then lower: two of them cross when the lower ones are in the other order
        QList<int> l_Lowers;
        for( int i_upper: m_Layers[i_layer - 1] )
        {
            QList<int> l_Positions;
            for( int i_lower: m_Lowers.value(i_upper) )
            {
                l_Positions.append(m_Layers[i_layer].indexOf(i_lower));
            }
            std::sort(l_Positions.begin(), l_Positions.end());
            l_Lowers += l_Positions;
        }
        for( int i_first = 0; i_first < l_Lowers.count(); i_first++ )
        {
            for( int i_second = i_first + 1; i_second < l_Lowers.count(); i_second++ )
            {
                l_Ret += (l_Lowers[i_first] > l_Lowers[i_second]) ? 1 : 0;
            }
        }
    }
    return l_Ret;
}

void DiagramLayout::sortLayers()
{
    QList<Layer> l_Best = m_Layers;
    int l_bestCrossings = this->countCrossings();

    for( int i_pass = 0; (i_pass < SORTING_PASSES) && (0 != l_bestCrossings); i_pass++ )
    {
        // Each item goes to the average position of the ones it is connected to, on the previous layer
        // then on the next one
        const bool l_isDown = (0 == (i_pass % 2));
        for( int i_step = 1; i_step < m_Layers.count(); i_step++ )
        {
            Layer& l_rLayer = m_Layers[l_isDown ? i_step : (m_Layers.count() - 1 - i_step)];
            const Layer& l_Fixed = m_Layers[l_isDown ? (i_step - 1) : (m_Layers.count() - i_step)];
            const QMap<int, QList<int>>& l_Connected = l_isDown ? m_Uppers : m_Lowers;

            QMap<int, double> l_Positions;
            for( int i_position = 0; i_position < l_rLayer.count(); i_position++ )
            {
                const QList<int> l_Others = l_Connected.value(l_rLayer[i_position]);
                double l_sum = 0.0;
                for( int i_other: l_Others )
                {
                    l_sum += l_Fixed.indexOf(i_other);
                }
                l_Positions.insert(l_rLayer[i_position], l_Others.isEmpty() ? i_position : (l_sum / l_Others.count()));
            }
            std::stable_sort(l_rLayer.begin(), l_rLayer.end(), [&l_Positions](int p_first, int p_second)
            {
                return l_Positions[p_first] < l_Positions[p_second];
            });
        }

        const int l_crossings = this->countCrossings();
        if( l_crossings < l_bestCrossings )
        {
            l_bestCrossings = l_crossings;
            l_Best = m_Layers;
        }
    }

    m_Layers = l_Best;
}

void DiagramLayout::alignLayers()
{
    // Smallest distances between the middles of an item and the previous one
    const auto getDistance = [this](int p_left, int p_right)
    {
        const Node& l_Left = m_Nodes[p_left];
        const Node& l_Right = m_Nodes[p_right];
        const bool l_isLane = (nullptr == l_Left.m_Item) && (nullptr == l_Right.m_Item);
        return l_Left.m_Size.width() / 2 + l_Left.m_right + (l_isLane ? LANES_DISTANCE : NODES_DISTANCE) +
               l_Right.m_Size.width() / 2;
    };

    for( const Layer& i_layer: m_Layers )
    {
        for( int i_position = 1; i_position < i_layer.count(); i_position++ )
        {
            m_Nodes[i_layer[i_position]].m_x = m_Nodes[i_layer[i_position - 1]].m_x +
                                               getDistance(i_layer[i_position - 1], i_layer[i_position]);
        }
    }

    for( int i_pass = 0; i_pass < ALIGNMENT_PASSES; i_pass++ )
    {
        const bool l_isDown = (0 == (i_pass % 2));
        for( int i_step = 0; i_step < m_Layers.count(); i_step++ )
        {
            const Layer& l_Layer = m_Layers[l_isDown ? i_step : (m_Layers.count() - 1 - i_step)];

            // The items which are too close to go where they should are gathered into blocks, which are moved together
            struct Block
            {
                double m_sum;
                double m_weight;
                int m_count;
                double position() const { return m_sum / m_weight; }
            };
            QList<Block> l_Blocks;
            QList<int> l_Offsets;
            for( int i_position = 0; i_position < l_Layer.count(); i_position++ )
            {
                const int l_node = l_Layer[i_position];
                l_Offsets.append((0 == i_position) ? 0 : (l_Offsets.last() + getDistance(l_Layer[i_position - 1], l_node)));

                QList<int> l_Others = (l_isDown ? m_Uppers : m_Lowers).value(l_node);
                double l_wanted = m_Nodes[l_node].m_x;
                if( !l_Others.isEmpty() )
                {
                    l_wanted = 0.0;
                    for( int i_other: l_Others )
                    {
                        l_wanted += static_cast<double>(m_Nodes[i_other].m_x) / l_Others.count();
                    }
                }
                // Long connectors shall be straight
                const double l_weight = l_Others.isEmpty() ? 0.1 : ((nullptr == m_Nodes[l_node].m_Item) ? 4.0 : 1.0);

                l_Blocks.append({(l_wanted - l_Offsets.last()) * l_weight, l_weight, 1});
                while( (l_Blocks.count() > 1) &&
                       (l_Blocks[l_Blocks.count() - 2].position() > l_Blocks.last().position()) )
                {
                    const Block l_Last = l_Blocks.takeLast();
                    l_Blocks.last().m_sum += l_Last.m_sum;
                    l_Blocks.last().m_weight += l_Last.m_weight;
                    l_Blocks.last().m_count += l_Last.m_count;
                }
            }

            int l_position = 0;
            for( const Block& i_block: l_Blocks )
            {
                for( int i_item = 0; i_item < i_block.m_count; i_item++, l_position++ )
                {
                    m_Nodes[l_Layer[l_position]].m_x = roundToGrid(i_block.position()) + l_Offsets[l_position];
                }
            }
        }
    }
}

void DiagramLayout::connectSides(const QList<int>& p_Nodes, const QList<int>& p_Edges)
{
    QMap<int, QList<int>> l_Bottoms;
    QMap<int, QList<int>> l_Tops;
    for( int i_edge: p_Edges )
    {
        l_Bottoms[m_Edges[i_edge].m_Nodes.first()].append(i_edge);
        l_Tops[m_Edges[i_edge].m_Nodes.last()].append(i_edge);
    }

    for( int i_node: p_Nodes )
    {
        if( nullptr == m_Nodes[i_node].m_Item )
        {
            continue;
        }

        QList<int>& l_rBottom = l_Bottoms[i_node];
        std::stable_sort(l_rBottom.begin(), l_rBottom.end(), [this](int p_first, int p_second)
        {
            return m_Nodes[m_Edges[p_first].m_Nodes[1]].m_x < m_Nodes[m_Edges[p_second].m_Nodes[1]].m_x;
        });
        QList<int>& l_rTop = l_Tops[i_node];
        std::stable_sort(l_rTop.begin(), l_rTop.end(), [this](int p_first, int p_second)
        {
            const QList<int>& l_First = m_Edges[p_first].m_Nodes;
            const QList<int>& l_Second = m_Edges[p_second].m_Nodes;
            return m_Nodes[l_First[l_First.count() - 2]].m_x < m_Nodes[l_Second[l_Second.count() - 2]].m_x;
        });
        this->spreadOnSide(i_node, l_rBottom, false);
        this->spreadOnSide(i_node, l_rTop, true);
    }

    // A side which only has one connector can move it to get a straight line
    const auto isReachable = [this](int p_node, int p_x)
    {
        const Node& l_Node = m_Nodes[p_node];
        return l_Node.m_isBox && (p_x >= l_Node.left() + GRID) && (p_x <= l_Node.right() - GRID);
    };
    for( int i_edge: p_Edges )
    {
        Edge& l_rEdge = m_Edges[i_edge];
        const int l_upper = l_rEdge.m_Nodes.first();
        const int l_lower = l_rEdge.m_Nodes.last();
        const bool l_isLong = (l_rEdge.m_Nodes.count() > 2);
        const int l_afterUpper = l_isLong ? m_Nodes[l_rEdge.m_Nodes[1]].m_x : l_rEdge.m_lowerX;
        if( (1 == l_Bottoms[l_upper].count()) && isReachable(l_upper, l_afterUpper) &&
            (l_isLong || (l_Tops[l_lower].count() > 1) || !m_Nodes[l_lower].m_isBox) )
        {
            l_rEdge.m_upperX = l_afterUpper;
        }
        const int l_beforeLower = l_isLong ? m_Nodes[l_rEdge.m_Nodes[l_rEdge.m_Nodes.count() - 2]].m_x : l_rEdge.m_upperX;
        if( (1 == l_Tops[l_lower].count()) && isReachable(l_lower, l_beforeLower) )
        {
            l_rEdge.m_lowerX = l_beforeLower;
        }
    }

    // The first and last connectors which leave a choice can use its sides, if there is nothing next to it
    for( int i_node: p_Nodes )
    {
        const QList<int>& l_Bottom = l_Bottoms[i_node];
        if( !m_Nodes[i_node].m_isChoice || (l_Bottom.count() < 2) )
        {
            continue;
        }
        for( bool i_isLeft: {true, false} )
        {
            Edge& l_rEdge = m_Edges[i_isLeft ? l_Bottom.first() : l_Bottom.last()];
            const int l_target = (l_rEdge.m_Nodes.count() > 2) ? m_Nodes[l_rEdge.m_Nodes[1]].m_x : l_rEdge.m_lowerX;
            const int l_distance = i_isLeft ? (m_Nodes[i_node].m_x - l_target) : (l_target - m_Nodes[i_node].m_x);
            bool l_isFree = (l_distance > SMALL_ITEM_SIZE + GRID);
            for( int i_other: m_Layers[m_Nodes[i_node].m_layer] )
            {
                const Node& l_Other = m_Nodes[i_other];
                if( (i_other != i_node) &&
                    (l_Other.right() + l_Other.m_right + GRID >= qMin(l_target, m_Nodes[i_node].m_x)) &&
                    (l_Other.left() - GRID <= qMax(l_target, m_Nodes[i_node].m_x)) )
                {
                    l_isFree = false;
                }
            }
            if( l_isFree )
            {
                l_rEdge.m_upperSide = i_isLeft ? eConnectionDirection_Left : eConnectionDirection_Right;
                l_rEdge.m_upperX = l_target;
            }
        }
    }
}

void DiagramLayout::spreadOnSide(int p_node, const QList<int>& p_Edges, bool p_isTop)
{
    const Node& l_Node = m_Nodes[p_node];

    // Labels are written on the right of the beginning of their connector, and cardinalities on the left of both ends
    QList<int> l_Widths;
    QList<int> l_Before;
    int l_total = 0;
    for( int i_edge: p_Edges )
    {
        const bool l_isLabelHere = (p_isTop != m_Edges[i_edge].m_isFromUpper);
        l_Widths.append(LANES_DISTANCE + (l_isLabelHere ? roundUp(m_Edges[i_edge].m_label, GRID) : 0));
        l_Before.append(getRoomBefore(l_isLabelHere ? m_Edges[i_edge].m_fromCardinality : m_Edges[i_edge].m_toCardinality));
        l_total += l_Before.last() + l_Widths.last();
    }

    int l_x = roundToGrid(l_Node.m_x - l_total / 2.0) + LANES_DISTANCE / 2;
    for( int i_edge = 0; i_edge < p_Edges.count(); i_edge++ )
    {
        const bool l_isSpread = l_Node.m_isBox && (p_Edges.count() > 1);
        int& l_rX = p_isTop ? m_Edges[p_Edges[i_edge]].m_lowerX : m_Edges[p_Edges[i_edge]].m_upperX;
        l_x += l_Before[i_edge];
        l_rX = l_isSpread ? l_x : l_Node.m_x;
        l_x += l_Widths[i_edge];
    }
}

void DiagramLayout::placeLayers(const QList<int>& p_Edges)
{
    // Horizontal parts of the connectors which are at the same place need different tracks
    struct Part
    {
        int m_edge;
        int m_upperX;
        int m_lowerX;
        int left() const { return qMin(m_upperX, m_lowerX); }
        int right() const { return qMax(m_upperX, m_lowerX); }
    };
    QMap<int, QList<Part>> l_Parts;
    for( int i_edge: p_Edges )
    {
        Edge& l_rEdge = m_Edges[i_edge];
        for( int i_node = 1; i_node < l_rEdge.m_Nodes.count(); i_node++ )
        {
            const bool l_isFirst = (1 == i_node);
            const bool l_isLast = (l_rEdge.m_Nodes.count() - 1 == i_node);
            const Part l_Part{i_edge, l_isFirst ? l_rEdge.m_upperX : m_Nodes[l_rEdge.m_Nodes[i_node - 1]].m_x,
                              l_isLast ? l_rEdge.m_lowerX : m_Nodes[l_rEdge.m_Nodes[i_node]].m_x};
            l_rEdge.m_Tracks.append(-1);
            if( l_Part.m_upperX != l_Part.m_lowerX )
            {
                l_Parts[m_Nodes[l_rEdge.m_Nodes[i_node - 1]].m_layer].append(l_Part);
            }
        }
    }

    int l_y = 0;
    for( int i_layer = 0; i_layer < m_Layers.count(); i_layer++ )
    {
        int l_height = 0;
        for( int i_node: m_Layers[i_layer] )
        {
            l_height = qMax(l_height, m_Nodes[i_node].m_Size.height());
        }
        for( int i_node: m_Layers[i_layer] )
        {
            m_Nodes[i_node].m_y = l_y + roundToGrid(l_height / 2.0);
        }
        l_y += l_height;

        QList<Part>& l_rParts = l_Parts[i_layer];
        std::stable_sort(l_rParts.begin(), l_rParts.end(), [](const Part& p_First, const Part& p_Second)
        {
            // The ones which begin the closest to their end are above, so that the other ones go round them
            const bool l_isFirstToRight = (p_First.m_upperX < p_First.m_lowerX);
            const bool l_isSecondToRight = (p_Second.m_upperX < p_Second.m_lowerX);
            if( l_isFirstToRight != l_isSecondToRight )
            {
                return l_isFirstToRight;
            }
            return l_isFirstToRight ? (p_First.m_upperX > p_Second.m_upperX) : (p_First.m_upperX < p_Second.m_upperX);
        });
        QList<QList<Part>> l_Tracks;
        QMap<int, int> l_Chosen;
        for( const Part& i_part: l_rParts )
        {
            int l_track = 0;
            const auto isFree = [&i_part](const QList<Part>& p_Track)
            {
                return std::none_of(p_Track.begin(), p_Track.end(), [&i_part](const Part& p_Other)
                {
                    // The ones which begin or end at the same point can share their track
                    const bool l_isShared = (p_Other.m_upperX == i_part.m_upperX) || (p_Other.m_lowerX == i_part.m_lowerX);
                    return !l_isShared && (p_Other.left() <= i_part.right() + GRID) && (i_part.left() <= p_Other.right() + GRID);
                });
            };
            // Under all the ones it can't share a track with
            for( int i_track = 0; i_track < l_Tracks.count(); i_track++ )
            {
                l_track = isFree(l_Tracks[i_track]) ? l_track : (i_track + 1);
            }
            if( l_track == l_Tracks.count() )
            {
                l_Tracks.append(QList<Part>());
            }
            l_Tracks[l_track].append(i_part);
            l_Chosen.insert(i_part.m_edge, l_track);
        }

        const int l_tracksHeight = qMax(0, static_cast<int>(l_Tracks.count()) - 1) * TRACKS_DISTANCE;
        const int l_distance = qMax(LAYERS_DISTANCE, l_tracksHeight + 2 * LABELS_HEIGHT);
        const int l_firstTrack = l_y + roundToGrid((l_distance - l_tracksHeight) / 2.0);
        for( int i_edge: l_Chosen.keys() )
        {
            Edge& l_rEdge = m_Edges[i_edge];
            l_rEdge.m_Tracks[i_layer - m_Nodes[l_rEdge.m_Nodes.first()].m_layer] =
                l_firstTrack + l_Chosen[i_edge] * TRACKS_DISTANCE;
        }
        l_y += l_distance;
    }
}

void DiagramLayout::writePaths(const QList<int>& p_Edges)
{
    for( int i_edge: p_Edges )
    {
        const Edge& l_Edge = m_Edges[i_edge];
        const Node& l_Upper = m_Nodes[l_Edge.m_Nodes.first()];
        const Node& l_Lower = m_Nodes[l_Edge.m_Nodes.last()];

        if( !l_Edge.m_isFromHere || !l_Edge.m_isToHere )
        {
            // The path has to go to another item, which is not here
            continue;
        }

        ConnectorModel::End& l_rUpper = l_Edge.m_isFromUpper ? l_Edge.m_Connector->m_From : l_Edge.m_Connector->m_To;
        ConnectorModel::End& l_rLower = l_Edge.m_isFromUpper ? l_Edge.m_Connector->m_To : l_Edge.m_Connector->m_From;
        l_rUpper.m_Direction = l_Edge.m_upperSide;
        l_rUpper.m_HandleNumber = l_Upper.m_isBox ? DiagramLayout::getHandle(l_Edge.m_upperX - l_Upper.left()) : 0U;
        l_rLower.m_Direction = eConnectionDirection_Top;
        l_rLower.m_HandleNumber = l_Lower.m_isBox ? DiagramLayout::getHandle(l_Edge.m_lowerX - l_Lower.left()) : 0U;

        QList<QPoint> l_Path;
        if( eConnectionDirection_Bottom != l_Edge.m_upperSide )
        {
            l_Path.append(QPoint(l_Edge.m_upperX, l_Upper.m_y));
        }
        int l_x = l_Edge.m_upperX;
        bool l_isAutomatic = (2 == l_Edge.m_Nodes.count());
        for( int i_node = 1; i_node < l_Edge.m_Nodes.count(); i_node++ )
        {
            const int l_nextX = (l_Edge.m_Nodes.count() - 1 == i_node) ? l_Edge.m_lowerX : m_Nodes[l_Edge.m_Nodes[i_node]].m_x;
            if( l_x != l_nextX )
            {
                const int l_track = l_Edge.m_Tracks[i_node - 1];
                l_Path << QPoint(l_x, l_track) << QPoint(l_nextX, l_track);
                // The automatic path has its horizontal part in the middle
                const int l_middle = (l_Upper.bottom() + l_Lower.top()) / 2;
                l_isAutomatic = l_isAutomatic && (qAbs(l_middle - l_track) < TRACKS_DISTANCE / 2);
            }
            l_x = l_nextX;
        }
        if( eConnectionDirection_Bottom != l_Edge.m_upperSide )
        {
            // The automatic path has the same corner, but only in this way
            l_isAutomatic = l_isAutomatic && l_Edge.m_isFromUpper && (1 == l_Path.count());
        }

        if( !l_Path.isEmpty() && !l_isAutomatic )
        {
            if( !l_Edge.m_isFromUpper )
            {
                std::reverse(l_Path.begin(), l_Path.end());
            }
            l_Edge.m_Connector->m_isPathForced = true;
            l_Edge.m_Connector->m_ForcedPath = l_Path;
        }
    }
}

void DiagramLayout::connectToItself(int p_node)
{
    const Node& l_Node = m_Nodes[p_node];
    int l_y = (l_Node.m_Size.height() - m_ToItself[p_node].count() * SELF_CONNECTOR_HEIGHT) / 2 + GRID / 2;

    for( ConnectorModel* i_connector: m_ToItself[p_node] )
    {
        i_connector->m_From.m_Direction = eConnectionDirection_Right;
        if( l_Node.m_isBox )
        {
            i_connector->m_From.m_HandleNumber = DiagramLayout::getHandle(l_y);
            i_connector->m_To.m_Direction = eConnectionDirection_Right;
            i_connector->m_To.m_HandleNumber = DiagramLayout::getHandle(l_y + 2 * GRID);
        }
        else
        {
            // There is only one place on each side
            i_connector->m_To.m_Direction = eConnectionDirection_Bottom;
        }
        l_y += SELF_CONNECTOR_HEIGHT;
    }
}

QRect DiagramLayout::getArea(const QUuid& p_ID) const
{
    const QSize l_Size = m_Sizes[p_ID];
    return QRect(m_Items[p_ID]->m_Position - QPoint(l_Size.width() / 2, l_Size.height() / 2), l_Size);
}
bool DiagramLayout::isBox(const QUuid& p_ID) const
{
    return (nullptr != dynamic_cast<const BoxModel*>(m_Items[p_ID])) || (nullptr != dynamic_cast<const RectangleModel*>(m_Items[p_ID]));
}
QPoint DiagramLayout::getEndPoint(const ConnectorModel::End& p_End) const
{
    const QRect l_Area = this->getArea(p_End.m_ItemID);
    const bool l_isBox = this->isBox(p_End.m_ItemID);
    const int l_distance = (p_End.m_HandleNumber + 1) * HANDLES_DISTANCE;
    const int l_x = l_isBox ? l_distance : (l_Area.width() / 2);
    const int l_y = l_isBox ? l_distance : (l_Area.height() / 2);
    switch( p_End.m_Direction )
    {
    case eConnectionDirection_Bottom:
        return l_Area.topLeft() + QPoint(l_x, l_Area.height());
    case eConnectionDirection_Left:
        return l_Area.topLeft() + QPoint(0, l_y);
    case eConnectionDirection_Right:
        return l_Area.topLeft() + QPoint(l_Area.width(), l_y);
    default:
        return l_Area.topLeft() + QPoint(l_x, 0);
    }
}
QList<PathFinder::End> DiagramLayout::getPossibleEnds(const QUuid& p_ID) const
{
    QList<PathFinder::End> l_Ret;
    const QSize l_Size = m_Sizes[p_ID];
    for( eConnectDirection i_side: {eConnectionDirection_Bottom, eConnectionDirection_Top,
                                    eConnectionDirection_Right, eConnectionDirection_Left} )
    {
        const bool l_isVertical = (eConnectionDirection_Top == i_side) || (eConnectionDirection_Bottom == i_side);
        const int l_middle = (l_isVertical ? l_Size.width() : l_Size.height()) / 2;
        // The other items can only be connected in the middle
        const int l_farthest = this->isBox(p_ID) ? (l_middle - 2 * GRID) : 0;
        for( int i_offset = -l_farthest; i_offset <= l_farthest; i_offset += GRID )
        {
            ConnectorModel::End l_End;
            l_End.m_ItemID = p_ID;
            l_End.m_Direction = i_side;
            l_End.m_HandleNumber = DiagramLayout::getHandle(l_middle + i_offset);
            l_Ret.append({this->getEndPoint(l_End), i_side, qAbs(i_offset) / GRID});
        }
    }
    return l_Ret;
}

void DiagramLayout::connectOthers()
{
    // Between items which are not in the same container: now that everything is placed, finds a way round the others
    QList<ConnectorModel*> l_Others;
    QRect l_Area;
    for( const QUuid& i_item: m_Items.keys() )
    {
        l_Area = l_Area.united(this->getArea(i_item));
    }
    PathFinder l_Finder(l_Area.adjusted(-AROUND_DISTANCE, -AROUND_DISTANCE, AROUND_DISTANCE, AROUND_DISTANCE), GRID);

    for( ConnectorModel* i_connector: m_Connectors )
    {
        const ConnectorModel::End& l_From = i_connector->m_From;
        const ConnectorModel::End& l_To = i_connector->m_To;
        if( m_Containers[l_From.m_ItemID] != m_Containers[l_To.m_ItemID] )
        {
            l_Others.append(i_connector);
            continue;
        }

        const QPoint l_Begin = this->getEndPoint(l_From);
        const QPoint l_End = this->getEndPoint(l_To);
        const int l_label = DiagramLayout::getLabelWidth(*i_connector);
        if( l_From.m_ItemID == l_To.m_ItemID )
        {
            l_Finder.addBusyArea(QRect(l_Begin, QSize(qMax(SELF_CONNECTOR_WIDTH, l_label), SELF_CONNECTOR_HEIGHT)));
            continue;
        }
        QList<QPoint> l_Path = i_connector->m_ForcedPath;
        if( !i_connector->m_isPathForced )
        {
            const bool l_isVertical = (eConnectionDirection_Top == l_From.m_Direction) || (eConnectionDirection_Bottom == l_From.m_Direction);
            const int l_middle = (l_Begin.y() + l_End.y()) / 2;
            l_Path = l_isVertical ? QList<QPoint>{QPoint(l_Begin.x(), l_middle), QPoint(l_End.x(), l_middle)} :
                                    QList<QPoint>{QPoint(l_End.x(), l_Begin.y())};
        }
        l_Finder.addPath(QList<QPoint>() << l_Begin << l_Path << l_End);
        l_Finder.addLabel({l_Begin, l_From.m_Direction}, l_label);
    }

    // The closest ones first, as the other ones can go round them
    std::stable_sort(l_Others.begin(), l_Others.end(), [this](const ConnectorModel* p_First, const ConnectorModel* p_Second)
    {
        const auto getDistance = [this](const ConnectorModel* p_Connector)
        {
            return (m_Items[p_Connector->m_From.m_ItemID]->m_Position - m_Items[p_Connector->m_To.m_ItemID]->m_Position).manhattanLength();
        };
        return getDistance(p_First) < getDistance(p_Second);
    });
    for( ConnectorModel* i_connector: l_Others )
    {
        this->connectOther(*i_connector, l_Finder);
    }
}
void DiagramLayout::connectOther(ConnectorModel& p_rConnector, PathFinder& p_rFinder)
{
    ConnectorModel::End& l_rFrom = p_rConnector.m_From;
    ConnectorModel::End& l_rTo = p_rConnector.m_To;

    // Only the containers of the ends have to be crossed
    QSet<QUuid> l_ToCross;
    for( const ConnectorModel::End* i_end: {&l_rFrom, &l_rTo} )
    {
        for( QUuid i_container = m_Containers[i_end->m_ItemID]; !i_container.isNull(); i_container = m_Containers[i_container] )
        {
            l_ToCross.insert(i_container);
        }
    }
    QList<QRect> l_Obstacles;
    QList<QRect> l_Crossed;
    for( const QUuid& i_item: m_Items.keys() )
    {
        (l_ToCross.contains(i_item) ? l_Crossed : l_Obstacles).append(this->getArea(i_item));
    }

    const int l_label = DiagramLayout::getLabelWidth(p_rConnector);
    const PathFinder::Path l_Path = p_rFinder.find(this->getPossibleEnds(l_rFrom.m_ItemID), this->getPossibleEnds(l_rTo.m_ItemID),
                                                   l_label, l_Obstacles, l_Crossed);
    if( eConnectionDirection_None == l_Path.m_From.m_Direction )
    {
        // Should not happen, as there is room between the items. The automatic path is kept.
        return;
    }

    const auto placeEnd = [this](ConnectorModel::End& p_rEnd, const PathFinder::End& p_Found)
    {
        const bool l_isVertical = (eConnectionDirection_Top == p_Found.m_Direction) || (eConnectionDirection_Bottom == p_Found.m_Direction);
        const QPoint l_Distance = p_Found.m_Point - this->getArea(p_rEnd.m_ItemID).topLeft();
        p_rEnd.m_Direction = p_Found.m_Direction;
        p_rEnd.m_HandleNumber = this->isBox(p_rEnd.m_ItemID) ? DiagramLayout::getHandle(l_isVertical ? l_Distance.x() : l_Distance.y()) : 0U;
    };
    placeEnd(l_rFrom, l_Path.m_From);
    placeEnd(l_rTo, l_Path.m_To);
    // The automatic path is the same when it is straight
    p_rConnector.m_isPathForced = !l_Path.m_Corners.isEmpty();
    p_rConnector.m_ForcedPath = l_Path.m_Corners;

    p_rFinder.addPath(QList<QPoint>() << l_Path.m_From.m_Point << l_Path.m_Corners << l_Path.m_To.m_Point);
    p_rFinder.addLabel(l_Path.m_From, l_label);
}

unsigned short DiagramLayout::getHandle(int p_distance)
{
    // The corners are not part of the side
    return p_distance / HANDLES_DISTANCE - 1;
}

int DiagramLayout::getLabelWidth(const ConnectorModel& p_Connector)
{
    // As they are displayed
    QString l_Label;
    const TransitionModel* l_Transition = dynamic_cast<const TransitionModel*>(&p_Connector);
    const RelationModel* l_Relation = dynamic_cast<const RelationModel*>(&p_Connector);
    if( nullptr != l_Transition )
    {
        l_Label = l_Transition->m_Event;
        l_Label += l_Transition->m_Guard.isEmpty() ? "" : ("[" + l_Transition->m_Guard + "]");
        l_Label += l_Transition->m_Action.isEmpty() ? "" : ("/" + l_Transition->m_Action);
    }
    else if( nullptr != l_Relation )
    {
        l_Label = l_Relation->getDisplayedText();
    }
    return getWidth(l_Label);
}
