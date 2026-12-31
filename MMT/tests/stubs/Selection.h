#ifndef STUB_SELECTION_H
#define STUB_SELECTION_H

#include <CommonGraphics/DoubleArrowGraphicsItem.h>
#include <CommonGraphics/HandleGraphicsItem.h>
#include <Engine/I_Connectable.h>

// Visible items among the ones used to resize or to connect p_Item
template <class ITEM> int countVisible(const QGraphicsItem& p_Item)
{
    int l_Ret = 0;
    for( const QGraphicsItem* i_child: p_Item.childItems() )
    {
        l_Ret += ((nullptr != dynamic_cast<const ITEM*>(i_child)) && i_child->isVisible()) ? 1 : 0;
    }
    return l_Ret;
}
static inline int visibleArrows(const QGraphicsItem& p_Item)
{
    return countVisible<DoubleArrowGraphicsItem>(p_Item);
}
static inline int visibleConnections(const QGraphicsItem& p_Item)
{
    return countVisible<HandleGraphicsItem>(p_Item);
}

#endif // STUB_SELECTION_H
