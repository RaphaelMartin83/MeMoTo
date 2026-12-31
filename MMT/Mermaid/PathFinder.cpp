#include <algorithm>
#include <functional>
#include <limits>
#include <queue>
#include <vector>

#include "PathFinder.h"

// Compared to each other: a path is as long as needed to avoid something which costs more
static const int STEP_COST = 2;
static const int NEAR_ITEM_COST = 2;
static const int CORNER_COST = 12;
static const int CROSSING_COST = 10;
static const int BUSY_COST = 12;
static const int TOO_CLOSE_END_COST = 30;
static const int ALONG_CONTAINER_COST = 60;
static const int OVERLAP_COST = 60;

// Going to the right, down, to the left and up: the opposite one is two further
static const QPoint DIRECTIONS[] = {QPoint(1, 0), QPoint(0, 1), QPoint(-1, 0), QPoint(0, -1)};
static const int DIRECTIONS_COUNT = 4;

static bool isHorizontal(int p_direction)
{
    return 0 == (p_direction % 2);
}
// The way out of the item
static int getWayOut(eConnectDirection p_Side)
{
    switch( p_Side )
    {
    case eConnectionDirection_Right:
        return 0;
    case eConnectionDirection_Bottom:
        return 1;
    case eConnectionDirection_Left:
        return 2;
    default:
        return 3;
    }
}

PathFinder::PathFinder(const QRect& p_Area, int p_grid):
    m_grid(p_grid)
  , m_Origin(p_Area.topLeft())
  , m_Size(p_Area.width() / p_grid + 1, p_Area.height() / p_grid + 1)
  , m_Cells(static_cast<qsizetype>(m_Size.width()) * m_Size.height())
{
}

bool PathFinder::contains(const QPoint& p_Cell) const
{
    return QRect(QPoint(0, 0), m_Size).contains(p_Cell);
}
int PathFinder::getIndex(const QPoint& p_Cell) const
{
    return p_Cell.y() * m_Size.width() + p_Cell.x();
}
QPoint PathFinder::getCell(const QPoint& p_Point) const
{
    return QPoint((p_Point.x() - m_Origin.x()) / m_grid, (p_Point.y() - m_Origin.y()) / m_grid);
}
QPoint PathFinder::getPoint(const QPoint& p_Cell) const
{
    return m_Origin + p_Cell * m_grid;
}
QRect PathFinder::getCells(const QRect& p_Area) const
{
    return QRect(this->getCell(p_Area.topLeft()), this->getCell(p_Area.topLeft() + QPoint(p_Area.width(), p_Area.height())))
        .intersected(QRect(QPoint(0, 0), m_Size));
}
QRect PathFinder::getLabelCells(const End& p_From, int p_width) const
{
    // Above the beginning of the paths which go up, otherwise under it
    const int l_y = p_From.m_Point.y() + ((eConnectionDirection_Top == p_From.m_Direction) ? -m_grid : m_grid);
    const int l_x = (eConnectionDirection_Left == p_From.m_Direction) ? (p_From.m_Point.x() - p_width) : (p_From.m_Point.x() + m_grid);
    return (p_width > 0) ? this->getCells(QRect(l_x, l_y, qMax(0, p_width - m_grid), 0)) : QRect();
}

int PathFinder::getLineCost(const QPoint& p_Cell, bool p_isHorizontal) const
{
    const Cell& l_Cell = m_Cells[this->getIndex(p_Cell)];
    int l_Ret = l_Cell.m_isBusy ? BUSY_COST : 0;
    if( p_isHorizontal ? l_Cell.m_isHorizontal : l_Cell.m_isVertical )
    {
        l_Ret += OVERLAP_COST;
    }
    else if( l_Cell.m_isHorizontal || l_Cell.m_isVertical )
    {
        l_Ret += CROSSING_COST;
    }
    return l_Ret;
}
int PathFinder::getEndCost(const End& p_End) const
{
    const QPoint l_Cell = this->getCell(p_End.m_Point);
    const bool l_isHorizontal = isHorizontal(getWayOut(p_End.m_Direction));

    int l_Ret = p_End.m_cost + this->getLineCost(l_Cell, l_isHorizontal);
    // Arrows are larger than lines
    const QPoint l_Along = l_isHorizontal ? QPoint(0, 1) : QPoint(1, 0);
    for( const QPoint& i_next: {l_Cell - l_Along, l_Cell + l_Along} )
    {
        if( this->contains(i_next) )
        {
            const Cell& l_Next = m_Cells[this->getIndex(i_next)];
            l_Ret += (l_isHorizontal ? l_Next.m_isHorizontal : l_Next.m_isVertical) ? TOO_CLOSE_END_COST : 0;
        }
    }
    return l_Ret;
}

PathFinder::Path PathFinder::find(const QList<End>& p_From, const QList<End>& p_To, int p_labelWidth,
                                  const QList<QRect>& p_Obstacles, const QList<QRect>& p_Containers) const
{
    std::vector<bool> l_Blocked(m_Cells.count(), false);
    std::vector<int> l_HorizontalCosts(m_Cells.count(), STEP_COST);
    std::vector<int> l_VerticalCosts(m_Cells.count(), STEP_COST);
    const auto forEach = [this](const QRect& p_Cells, const std::function<void(const QPoint&, int)>& p_Do)
    {
        const QRect l_Cells = p_Cells.intersected(QRect(QPoint(0, 0), m_Size));
        for( int i_y = l_Cells.top(); i_y <= l_Cells.bottom(); i_y++ )
        {
            for( int i_x = l_Cells.left(); i_x <= l_Cells.right(); i_x++ )
            {
                p_Do(QPoint(i_x, i_y), this->getIndex(QPoint(i_x, i_y)));
            }
        }
    };
    for( const QRect& i_obstacle: p_Obstacles )
    {
        const QRect l_Cells = this->getCells(i_obstacle);
        forEach(l_Cells.adjusted(-1, -1, 1, 1), [&](const QPoint& p_Cell, int p_index)
        {
            l_Blocked[p_index] = l_Blocked[p_index] || l_Cells.contains(p_Cell);
            l_HorizontalCosts[p_index] += NEAR_ITEM_COST;
            l_VerticalCosts[p_index] += NEAR_ITEM_COST;
        });
    }
    for( const QRect& i_container: p_Containers )
    {
        const QRect l_Cells = this->getCells(i_container);
        // The name is just under the top
        for( const QRect& i_side: {QRect(l_Cells.left(), l_Cells.top(), l_Cells.width(), 2),
                                   QRect(l_Cells.left(), l_Cells.bottom(), l_Cells.width(), 1)} )
        {
            forEach(i_side, [&](const QPoint&, int p_index) { l_HorizontalCosts[p_index] += ALONG_CONTAINER_COST; });
        }
        for( int i_x: {l_Cells.left(), l_Cells.right()} )
        {
            forEach(QRect(i_x, l_Cells.top(), 1, l_Cells.height()),
                    [&](const QPoint&, int p_index) { l_VerticalCosts[p_index] += ALONG_CONTAINER_COST; });
        }
    }

    // A state is a cell and the direction the path has when it comes there
    const int l_statesCount = m_Cells.count() * DIRECTIONS_COUNT;
    const int l_finished = l_statesCount; // One more state, once the end is reached
    std::vector<int> l_Costs(l_statesCount + 1, std::numeric_limits<int>::max());
    std::vector<int> l_Previous(l_statesCount + 1, -1);
    std::vector<int> l_Begins(l_statesCount, -1); // Number of the beginning
    std::vector<int> l_Ends(l_statesCount, -1); // Number of the end

    QRect l_Targets;
    for( int i_end = 0; i_end < p_To.count(); i_end++ )
    {
        const int l_out = getWayOut(p_To[i_end].m_Direction);
        const QPoint l_Cell = this->getCell(p_To[i_end].m_Point) + DIRECTIONS[l_out];
        if( this->contains(l_Cell) && !l_Blocked[this->getIndex(l_Cell)] )
        {
            const int l_in = (l_out + 2) % DIRECTIONS_COUNT;
            l_Ends[this->getIndex(l_Cell) * DIRECTIONS_COUNT + l_in] = i_end;
            l_Targets = l_Targets.united(QRect(l_Cell, QSize(1, 1)));
        }
    }

    // The states which may lead to the shortest paths are visited first
    const auto getRemaining = [&l_Targets](const QPoint& p_Cell)
    {
        const int l_x = qMax(0, qMax(l_Targets.left() - p_Cell.x(), p_Cell.x() - l_Targets.right()));
        const int l_y = qMax(0, qMax(l_Targets.top() - p_Cell.y(), p_Cell.y() - l_Targets.bottom()));
        return (l_x + l_y) * STEP_COST;
    };
    typedef std::pair<int, int> Waiting; // Expected cost and state
    std::priority_queue<Waiting, std::vector<Waiting>, std::greater<Waiting>> l_Waiting;
    const auto reach = [&](int p_state, int p_cost, int p_remaining, int p_previous)
    {
        if( p_cost >= l_Costs[p_state] )
        {
            return false;
        }
        l_Costs[p_state] = p_cost;
        l_Previous[p_state] = p_previous;
        l_Waiting.push(Waiting(p_cost + p_remaining, p_state));
        return true;
    };

    for( int i_begin = 0; i_begin < p_From.count(); i_begin++ )
    {
        const End& l_From = p_From[i_begin];
        const int l_direction = getWayOut(l_From.m_Direction);
        const QPoint l_Cell = this->getCell(l_From.m_Point) + DIRECTIONS[l_direction];
        if( !this->contains(l_Cell) || l_Blocked[this->getIndex(l_Cell)] )
        {
            continue;
        }
        int l_cost = this->getEndCost(l_From) + this->getLineCost(l_Cell, isHorizontal(l_direction));
        forEach(this->getLabelCells(l_From, p_labelWidth), [&](const QPoint&, int p_index)
        {
            const Cell& l_Label = m_Cells[p_index];
            const bool l_isUsed = l_Label.m_isBusy || l_Label.m_isHorizontal || l_Label.m_isVertical || l_Blocked[p_index];
            l_cost += l_isUsed ? BUSY_COST : 0;
        });
        const int l_state = this->getIndex(l_Cell) * DIRECTIONS_COUNT + l_direction;
        if( reach(l_state, l_cost, getRemaining(l_Cell), -1) )
        {
            l_Begins[l_state] = i_begin;
        }
    }

    while( !l_Waiting.empty() )
    {
        const Waiting l_Best = l_Waiting.top();
        l_Waiting.pop();
        const int l_state = l_Best.second;
        if( l_finished == l_state )
        {
            break;
        }
        const int l_direction = l_state % DIRECTIONS_COUNT;
        const int l_index = l_state / DIRECTIONS_COUNT;
        const QPoint l_Cell(l_index % m_Size.width(), l_index / m_Size.width());
        if( l_Best.first > l_Costs[l_state] + getRemaining(l_Cell) )
        {
            // A better way has been found since
            continue;
        }

        if( -1 != l_Ends[l_state] )
        {
            reach(l_finished, l_Costs[l_state] + this->getEndCost(p_To[l_Ends[l_state]]), 0, l_state);
        }
        for( int i_direction = 0; i_direction < DIRECTIONS_COUNT; i_direction++ )
        {
            const QPoint l_Next = l_Cell + DIRECTIONS[i_direction];
            if( ((l_direction + 2) % DIRECTIONS_COUNT == i_direction) ||
                !this->contains(l_Next) || l_Blocked[this->getIndex(l_Next)] )
            {
                continue;
            }
            const int l_next = this->getIndex(l_Next);
            const bool l_isHorizontal = isHorizontal(i_direction);
            const int l_cost = l_Costs[l_state] + this->getLineCost(l_Next, l_isHorizontal) +
                               (l_isHorizontal ? l_HorizontalCosts[l_next] : l_VerticalCosts[l_next]) +
                               ((i_direction != l_direction) ? CORNER_COST : 0);
            reach(l_next * DIRECTIONS_COUNT + i_direction, l_cost, getRemaining(l_Next), l_state);
        }
    }

    Path l_Ret;
    int l_state = l_Previous[l_finished];
    if( -1 == l_state )
    {
        return l_Ret;
    }
    l_Ret.m_To = p_To[l_Ends[l_state]];
    while( -1 != l_Previous[l_state] )
    {
        const int l_previous = l_Previous[l_state];
        if( (l_previous % DIRECTIONS_COUNT) != (l_state % DIRECTIONS_COUNT) )
        {
            const int l_index = l_previous / DIRECTIONS_COUNT;
            l_Ret.m_Corners.prepend(this->getPoint(QPoint(l_index % m_Size.width(), l_index / m_Size.width())));
        }
        l_state = l_previous;
    }
    l_Ret.m_From = p_From[l_Begins[l_state]];

    return l_Ret;
}

void PathFinder::addPath(const QList<QPoint>& p_Points)
{
    for( int i_point = 1; i_point < p_Points.count(); i_point++ )
    {
        const QPoint l_First = p_Points[i_point - 1];
        const QPoint l_Second = p_Points[i_point];
        const QPoint l_TopLeft(qMin(l_First.x(), l_Second.x()), qMin(l_First.y(), l_Second.y()));
        const QRect l_Cells = this->getCells(QRect(l_TopLeft, QSize(qAbs(l_First.x() - l_Second.x()), qAbs(l_First.y() - l_Second.y()))));
        for( int i_y = l_Cells.top(); i_y <= l_Cells.bottom(); i_y++ )
        {
            for( int i_x = l_Cells.left(); i_x <= l_Cells.right(); i_x++ )
            {
                Cell& l_rCell = m_Cells[this->getIndex(QPoint(i_x, i_y))];
                l_rCell.m_isHorizontal = l_rCell.m_isHorizontal || (l_First.y() == l_Second.y());
                l_rCell.m_isVertical = l_rCell.m_isVertical || (l_First.x() == l_Second.x());
            }
        }
    }
}
void PathFinder::addLabel(const End& p_From, int p_width)
{
    const QRect l_Cells = this->getLabelCells(p_From, p_width);
    if( !l_Cells.isEmpty() )
    {
        this->addBusyArea(QRect(this->getPoint(l_Cells.topLeft()), (l_Cells.size() - QSize(1, 1)) * m_grid));
    }
}
void PathFinder::addBusyArea(const QRect& p_Area)
{
    const QRect l_Cells = this->getCells(p_Area);
    for( int i_y = l_Cells.top(); i_y <= l_Cells.bottom(); i_y++ )
    {
        for( int i_x = l_Cells.left(); i_x <= l_Cells.right(); i_x++ )
        {
            m_Cells[this->getIndex(QPoint(i_x, i_y))].m_isBusy = true;
        }
    }
}
