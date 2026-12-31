#ifndef PATHFINDER_H
#define PATHFINDER_H

#include <QList>
#include <QPoint>
#include <QRect>

#include <Model/ConnectionDefinitions.h>

// Finds paths made of horizontal and vertical lines, which go round the items.
//
// Among the possible paths, it takes a short one, with few corners, which avoids the paths and labels already there.
// Everything has to be on the grid.
class PathFinder
{
public:
    // Where a path can begin or end: on the side of an item
    struct End
    {
        QPoint m_Point;
        eConnectDirection m_Direction = eConnectionDirection_None;
        int m_cost = 0; // The higher, the less wanted
    };
    struct Path
    {
        // Both are null if there is no path
        End m_From;
        End m_To;
        QList<QPoint> m_Corners;
    };

    // Paths stay in p_Area
    PathFinder(const QRect& p_Area, int p_grid);

    // Paths go neither through obstacles nor along them. They can go through the containers, but not along their sides.
    // The label is written next to the beginning of the path.
    Path find(const QList<End>& p_From, const QList<End>& p_To, int p_labelWidth,
              const QList<QRect>& p_Obstacles, const QList<QRect>& p_Containers) const;

    // For the next paths to avoid them
    void addPath(const QList<QPoint>& p_Points);
    void addLabel(const End& p_From, int p_width);
    void addBusyArea(const QRect& p_Area);

private:
    struct Cell
    {
        bool m_isHorizontal = false; // Whether there is a horizontal line
        bool m_isVertical = false;
        bool m_isBusy = false;
    };

    bool contains(const QPoint& p_Cell) const;
    int getIndex(const QPoint& p_Cell) const;
    QPoint getCell(const QPoint& p_Point) const;
    QPoint getPoint(const QPoint& p_Cell) const;
    // The cells which are in p_Area, sides included
    QRect getCells(const QRect& p_Area) const;
    QRect getLabelCells(const End& p_From, int p_width) const;
    int getEndCost(const End& p_End) const;
    int getLineCost(const QPoint& p_Cell, bool p_isHorizontal) const;

    int m_grid;
    QPoint m_Origin;
    QSize m_Size;
    QList<Cell> m_Cells;
};

#endif // PATHFINDER_H
