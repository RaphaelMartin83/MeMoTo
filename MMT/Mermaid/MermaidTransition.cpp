#include <QRegularExpression>

#include <Model/TransitionModel.h>

#include "MermaidData.h"
#include "MermaidTransition.h"

static QString write(const TransitionModel& p_Transition)
{
    QString l_Ret;
    if( !p_Transition.m_Guard.isEmpty() )
    {
        l_Ret += "[" + p_Transition.m_Guard + "]";
    }
    l_Ret += p_Transition.m_Event;
    if( !p_Transition.m_Action.isEmpty() )
    {
        l_Ret += "/" + p_Transition.m_Action;
    }
    return l_Ret;
}
static void read(const QString& p_Label, TransitionModel& p_rTransition)
{
    QString l_Label = p_Label;
    p_rTransition.m_Guard = "";
    if( l_Label.startsWith('[') )
    {
        int l_depth = 0;
        for( qsizetype i_char = 0; i_char < l_Label.size(); i_char++ )
        {
            l_depth += ('[' == l_Label[i_char]) ? 1 : ((']' == l_Label[i_char]) ? -1 : 0);
            if( 0 == l_depth )
            {
                p_rTransition.m_Guard = l_Label.mid(1, i_char - 1);
                l_Label = l_Label.mid(i_char + 1).trimmed();
                break;
            }
        }
    }

    const qsizetype l_action = l_Label.indexOf('/');
    p_rTransition.m_Event = l_Label.left(l_action).trimmed();
    p_rTransition.m_Action = (-1 != l_action) ? l_Label.mid(l_action + 1).trimmed() : "";

    static const QRegularExpression s_GuardAfter("^(.*?)\\s+\\[(.*)\\]$");
    const QRegularExpressionMatch l_Match = s_GuardAfter.match(p_rTransition.m_Event);
    if( p_rTransition.m_Guard.isEmpty() && l_Match.hasMatch() )
    {
        p_rTransition.m_Event = l_Match.captured(1);
        p_rTransition.m_Guard = l_Match.captured(2);
    }
}

QString MermaidTransition::toMermaid(const TransitionModel& p_Transition)
{
    const QString l_Kept = p_Transition.m_Mermaid[MermaidItemData::LABEL].toString();
    TransitionModel l_Read;
    read(l_Kept, l_Read);

    const bool l_isSame = (l_Read.m_Event == p_Transition.m_Event) && (l_Read.m_Guard == p_Transition.m_Guard) &&
                          (l_Read.m_Action == p_Transition.m_Action);
    return l_isSame ? l_Kept : write(p_Transition);
}
void MermaidTransition::fromMermaid(const QString& p_Label, TransitionModel& p_rTransition)
{
    read(p_Label, p_rTransition);

    if( p_Label != write(p_rTransition) )
    {
        p_rTransition.m_Mermaid.insert(MermaidItemData::LABEL, p_Label);
    }
}
