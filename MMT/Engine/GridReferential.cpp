#include "GridReferential.h"

qint64 GridReferential::getGridDistance(const qint64& p_DistToTransform,
                                        GridReferential::roundness p_roundness)
{
    if( 0 == (p_DistToTransform % s_SPAN) )
    {
        // Already on the spot, make computing simpler
        return p_DistToTransform;
    }

    // Point of the grid just under the distance, which can be negative
    qint64 l_Remainder = p_DistToTransform % s_SPAN;
    if( l_Remainder < 0 )
    {
        l_Remainder += s_SPAN;
    }
    const qint64 l_Under = p_DistToTransform - l_Remainder;

    qint64 l_Ret = l_Under;
    switch(p_roundness)
    {
    case GridReferential::eFindClosest:
    {
        if( l_Remainder > (s_SPAN / 2) )
        {
            l_Ret = l_Under + s_SPAN;
        }
        break;
    }
    case GridReferential::eFindDirectDown:
    {
        break;
    }
    case GridReferential::eFindDirectUp:
    {
        l_Ret = l_Under + s_SPAN;
        break;
    }
    }
    return l_Ret;
}
QPoint GridReferential::getPointOnGrid(const QPoint& p_PointToTransform,
                                       GridReferential::roundness p_roundness)
{
    QPoint l_Ret;

    l_Ret.setX(static_cast<int>(getGridDistance(p_PointToTransform.x(), p_roundness)));
    l_Ret.setY(static_cast<int>(getGridDistance(p_PointToTransform.y(), p_roundness)));

    return l_Ret;
}
