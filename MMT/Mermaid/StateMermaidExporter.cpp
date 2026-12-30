#include <Model/ChoiceModel.h>
#include <Model/EntryStateModel.h>
#include <Model/ItemTypes.h>
#include <Model/StateModel.h>
#include <Model/TransitionModel.h>

#include "StateMermaidExporter.h"

static const char* s_InitialState = "[*]";

QString StateMermaidExporter::getHeader() const
{
    return "stateDiagram-v2";
}

void StateMermaidExporter::write(const DiagramModel& p_Model)
{
    m_Containers.clear();
    m_InitialStates.clear();
    m_Transitions.clear();

    this->readContainers(p_Model, QUuid());
    for( const DiagramModel::Item& i_item: p_Model.getItems(ItemTypes::TRANSITION) )
    {
        const TransitionModel* l_Transition = dynamic_cast<const TransitionModel*>(i_item.get());
        // It can't exist without both of its ends
        if( (nullptr != l_Transition) &&
            m_Containers.contains(l_Transition->m_From.m_ItemID) &&
            m_Containers.contains(l_Transition->m_To.m_ItemID) )
        {
            m_Transitions.append(l_Transition);
        }
    }

    this->writeContent(p_Model, QUuid());
}

void StateMermaidExporter::readContainers(const DiagramModel& p_Model, const QUuid& p_Container)
{
    for( const char* i_type: {ItemTypes::STATE, ItemTypes::CHOICE, ItemTypes::INITIAL_STATE, ItemTypes::ENTRY_STATE} )
    {
        for( const DiagramModel::Item& i_item: p_Model.getItems(i_type) )
        {
            m_Containers.insert(i_item->m_ID, p_Container);

            const ContainerModel* l_Container = dynamic_cast<const ContainerModel*>(i_item.get());
            if( nullptr != l_Container )
            {
                this->readContainers(l_Container->m_Contained, l_Container->m_ID);
            }
        }
    }
}

void StateMermaidExporter::writeContent(const DiagramModel& p_Model, const QUuid& p_Container)
{
    for( const DiagramModel::Item& i_item: p_Model.getItems(ItemTypes::STATE) )
    {
        const StateModel* l_State = dynamic_cast<const StateModel*>(i_item.get());
        if( nullptr != l_State )
        {
            this->writeState(*l_State);
        }
    }
    for( const DiagramModel::Item& i_item: p_Model.getItems(ItemTypes::CHOICE) )
    {
        // Mermaid does not display the name of the choices, it is only in the identifier
        const ChoiceModel* l_Choice = dynamic_cast<const ChoiceModel*>(i_item.get());
        const QString l_Name = (nullptr != l_Choice) ? l_Choice->m_Name : "";
        this->addLine("state " + this->createIdentifier(i_item->m_ID, l_Name, "Choice") + " <<choice>>");
    }
    for( const DiagramModel::Item& i_item: p_Model.getItems(ItemTypes::ENTRY_STATE) )
    {
        const EntryStateModel* l_Entry = dynamic_cast<const EntryStateModel*>(i_item.get());
        const QString l_Name = ((nullptr != l_Entry) && !l_Entry->m_Name.trimmed().isEmpty()) ? l_Entry->m_Name : "Entry";
        const QString l_Identifier = this->createIdentifier(i_item->m_ID, l_Name, "Entry");
        this->addLine("state " + I_MermaidExporter::quote(QStringList(l_Name)) + " as " + l_Identifier);
    }
    for( const DiagramModel::Item& i_item: p_Model.getItems(ItemTypes::INITIAL_STATE) )
    {
        if( this->isInitialStateWritable(i_item->m_ID) )
        {
            m_InitialStates.insert(i_item->m_ID);
        }
        else
        {
            this->addLine("state \"Initial\" as " + this->createIdentifier(i_item->m_ID, "Initial", "Initial"));
        }
    }

    this->writeTransitions(p_Container);
}
void StateMermaidExporter::writeState(const StateModel& p_State)
{
    const QString l_Identifier = this->createIdentifier(p_State.m_ID, p_State.m_Name, "State");

    // Written as MeMoTo displays them
    QStringList l_Lines;
    l_Lines.append(p_State.m_Stereotype);
    l_Lines.append(p_State.m_Name.trimmed().isEmpty() ? l_Identifier : p_State.m_Name);
    if( !p_State.m_EntryAction.isEmpty() )
    {
        l_Lines.append("-> " + p_State.m_EntryAction);
    }
    if( !p_State.m_ExitAction.isEmpty() )
    {
        l_Lines.append("<- " + p_State.m_ExitAction);
    }

    const QString l_Line = "state " + I_MermaidExporter::quote(l_Lines) + " as " + l_Identifier;
    if( p_State.m_Contained.isEmpty() )
    {
        this->addLine(l_Line);
    }
    else
    {
        this->beginBlock(l_Line + " {");
        this->writeContent(p_State.m_Contained, p_State.m_ID);
        this->endBlock();
    }
    this->addStyle(l_Identifier, p_State.m_Color);
}
void StateMermaidExporter::writeTransitions(const QUuid& p_Container)
{
    for( const TransitionModel* i_transition: m_Transitions )
    {
        if( p_Container != this->getContainer(*i_transition) )
        {
            continue;
        }

        const QUuid l_From = i_transition->m_From.m_ItemID;
        QString l_Line = m_InitialStates.contains(l_From) ? s_InitialState : this->getIdentifier(l_From);
        l_Line += " --> " + this->getIdentifier(i_transition->m_To.m_ItemID);
        const QString l_Label = StateMermaidExporter::getLabel(*i_transition);
        if( !l_Label.isEmpty() )
        {
            l_Line += " : " + l_Label;
        }
        this->addLine(l_Line);
    }
}

bool StateMermaidExporter::isInitialStateWritable(const QUuid& p_ID) const
{
    const QUuid l_Container = m_Containers[p_ID];
    bool l_isUsed = false;

    for( const TransitionModel* i_transition: m_Transitions )
    {
        if( p_ID == i_transition->m_To.m_ItemID )
        {
            // It would be a final state
            return false;
        }
        if( p_ID == i_transition->m_From.m_ItemID )
        {
            if( l_Container != this->getContainer(*i_transition) )
            {
                return false;
            }
            l_isUsed = true;
        }
    }

    return l_isUsed;
}
QUuid StateMermaidExporter::getContainer(const TransitionModel& p_Transition) const
{
    const QUuid l_From = m_Containers[p_Transition.m_From.m_ItemID];
    const QUuid l_To = m_Containers[p_Transition.m_To.m_ItemID];

    return (l_From == l_To) ? l_From : QUuid();
}

QString StateMermaidExporter::getLabel(const TransitionModel& p_Transition)
{
    // Written as MeMoTo displays them
    QString l_Label;
    if( !p_Transition.m_Guard.isEmpty() )
    {
        l_Label += "[" + p_Transition.m_Guard + "]";
    }
    l_Label += p_Transition.m_Event;
    if( !p_Transition.m_Action.isEmpty() )
    {
        l_Label += "/" + p_Transition.m_Action;
    }

    // Mermaid only accepts one colon per transition
    return I_MermaidExporter::escape(l_Label).replace(':', "#58;");
}
