#include <Model/ChoiceModel.h>
#include <Model/EntryStateModel.h>
#include <Model/ItemTypes.h>
#include <Model/NoteModel.h>
#include <Model/StateModel.h>
#include <Model/TransitionModel.h>

#include "MermaidData.h"
#include "MermaidIdentifier.h"
#include "MermaidTransition.h"
#include "StateMermaidExporter.h"

static const char* s_End = "[*]";

QString StateMermaidExporter::getHeader() const
{
    return "stateDiagram-v2";
}

void StateMermaidExporter::write(const DiagramModel& p_Model)
{
    m_Containers.clear();
    m_Ends.clear();
    m_Transitions.clear();
    m_Notes.clear();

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
    for( const char* i_type: {ItemTypes::STATE, ItemTypes::CHOICE, ItemTypes::INITIAL_STATE, ItemTypes::ENTRY_STATE,
                              ItemTypes::FINAL_STATE, ItemTypes::FORK, ItemTypes::JOIN, ItemTypes::REGION, ItemTypes::NOTE} )
    {
        for( const DiagramModel::Item& i_item: p_Model.getItems(i_type) )
        {
            m_Containers.insert(i_item->m_ID, p_Container);
            const NoteModel* l_Note = dynamic_cast<const NoteModel*>(i_item.get());
            if( nullptr != l_Note )
            {
                m_Notes.append(l_Note);
            }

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
        const QString l_Identifier = this->createIdentifier(i_item->m_ID, l_Name, "Choice");
        this->addComments(*i_item);
        this->addLine("state " + l_Identifier + " <<choice>>");
        this->addStyle(l_Identifier, *i_item);
    }
    for( const char* i_type: {ItemTypes::FORK, ItemTypes::JOIN} )
    {
        const bool l_isFork = (QString(ItemTypes::FORK) == i_type);
        for( const DiagramModel::Item& i_item: p_Model.getItems(i_type) )
        {
            const QString l_Identifier = this->createIdentifier(i_item->m_ID, "", l_isFork ? "Fork" : "Join");
            this->addComments(*i_item);
            this->addLine("state " + l_Identifier + (l_isFork ? " <<fork>>" : " <<join>>"));
            this->addStyle(l_Identifier, *i_item);
        }
    }
    for( const DiagramModel::Item& i_item: p_Model.getItems(ItemTypes::ENTRY_STATE) )
    {
        const EntryStateModel* l_Entry = dynamic_cast<const EntryStateModel*>(i_item.get());
        const QString l_Name = ((nullptr != l_Entry) && !l_Entry->m_Name.trimmed().isEmpty()) ? l_Entry->m_Name : "Entry";
        const QString l_Identifier = this->createIdentifier(i_item->m_ID, l_Name, "Entry");
        this->addLine("state " + I_MermaidExporter::quote(QStringList(l_Name)) + " as " + l_Identifier);
    }
    for( const char* i_type: {ItemTypes::INITIAL_STATE, ItemTypes::FINAL_STATE} )
    {
        const bool l_isInitial = (QString(ItemTypes::INITIAL_STATE) == i_type);
        const QString l_Name = l_isInitial ? "Initial" : "Final";
        for( const DiagramModel::Item& i_item: p_Model.getItems(i_type) )
        {
            if( this->isEndWritable(i_item->m_ID, l_isInitial) )
            {
                m_Ends.insert(i_item->m_ID);
            }
            else
            {
                this->addLine("state \"" + l_Name + "\" as " + this->createIdentifier(i_item->m_ID, l_Name, l_Name));
            }
        }
    }

    this->writeTransitions(p_Container);
    this->writeNotes(p_Container);

    const QStringList l_Types = p_Model.getTypes();
    this->writeRegions(p_Model, !p_Container.isNull() && ((l_Types.count() > 1) || !l_Types.contains(ItemTypes::REGION)));
}
void StateMermaidExporter::writeRegions(const DiagramModel& p_Model, bool p_isAfterContent)
{
    bool l_isSeparated = p_isAfterContent;
    for( const DiagramModel::Item& i_item: p_Model.getItems(ItemTypes::REGION) )
    {
        const ContainerModel* l_Region = dynamic_cast<const ContainerModel*>(i_item.get());
        if( (nullptr == l_Region) || l_Region->m_Contained.isEmpty() )
        {
            continue;
        }
        if( l_isSeparated )
        {
            this->addLine("--");
        }
        this->writeContent(l_Region->m_Contained, l_Region->m_ID);
        // The diagram itself can't have regions
        l_isSeparated = !m_Containers[l_Region->m_ID].isNull();
    }
}
void StateMermaidExporter::writeNotes(const QUuid& p_Container)
{
    for( const NoteModel* i_note: m_Notes )
    {
        // Naming an item into another container would move it, so the note is next to it
        QStringList l_Targets;
        bool l_hasTarget = false;
        for( const QUuid& i_target: this->getNoteTargets(i_note->m_ID) )
        {
            l_hasTarget = l_hasTarget || m_Containers.contains(i_target);
            if( m_Containers.contains(i_target) && (p_Container == m_Containers[i_target]) )
            {
                l_Targets.append(this->getIdentifier(i_target));
            }
        }
        l_Targets.removeAll("");

        const QString l_Side = i_note->m_Mermaid[MermaidItemData::SIDE].toString("right");
        for( const QString& i_target: l_Targets )
        {
            this->addComments(*i_note);
            this->addLine("note " + l_Side + " of " + i_target);
            for( const QString& i_line: i_note->m_Text.split('\n', Qt::SkipEmptyParts) )
            {
                this->addLine("    " + I_MermaidExporter::escape(i_line));
            }
            this->addLine("end note");
        }
        if( !l_hasTarget && (p_Container == m_Containers[i_note->m_ID]) )
        {
            this->addComments(*i_note);
            this->addLine("note " + I_MermaidExporter::quote(i_note->m_Text.split('\n')) + " as " +
                          this->createIdentifier(i_note->m_ID, "", "FreeNote"));
        }
    }
}
void StateMermaidExporter::writeState(const StateModel& p_State)
{
    const QString l_Identifier = this->createIdentifier(p_State.m_ID, p_State.m_Name, "State");

    // Written as MeMoTo displays them
    QStringList l_Lines;
    QString l_Stereotype = p_State.m_Stereotype.simplified();
    if( !l_Stereotype.isEmpty() && !(l_Stereotype.startsWith("<<") && l_Stereotype.endsWith(">>")) &&
        !l_Identifier.contains(MermaidIdentifier::fromName(p_State.m_Name, "State")) )
    {
        // Otherwise it could be taken for the name
        l_Stereotype = "<<" + l_Stereotype + ">>";
    }
    l_Lines.append(l_Stereotype);
    l_Lines.append(p_State.m_Name.trimmed().isEmpty() ? l_Identifier : p_State.m_Name);
    if( !p_State.m_EntryAction.isEmpty() )
    {
        l_Lines.append("-> " + p_State.m_EntryAction);
    }
    if( !p_State.m_ExitAction.isEmpty() )
    {
        l_Lines.append("<- " + p_State.m_ExitAction);
    }

    this->addComments(p_State);
    const QString l_Line = "state " + I_MermaidExporter::quote(l_Lines) + " as " + l_Identifier;
    if( p_State.m_Contained.isEmpty() )
    {
        this->addLine(l_Line);
    }
    else
    {
        this->beginBlock(l_Line + " {");
        this->addDirection(p_State);
        this->writeContent(p_State.m_Contained, p_State.m_ID);
        this->endBlock();
    }
    for( const QString& i_line: p_State.m_Description )
    {
        // Mermaid only accepts one colon per line
        const QString l_Text = I_MermaidExporter::escape(i_line).replace(':', "#58;");
        if( !l_Text.isEmpty() )
        {
            this->addLine(l_Identifier + " : " + l_Text);
        }
    }
    this->addStyle(l_Identifier, p_State, p_State.m_Color);
}
void StateMermaidExporter::writeTransitions(const QUuid& p_Container)
{
    for( const TransitionModel* i_transition: m_Transitions )
    {
        if( p_Container != this->getContainer(*i_transition) )
        {
            continue;
        }

        const auto getEnd = [this](const ConnectorModel::End& p_End)
        {
            return m_Ends.contains(p_End.m_ItemID) ? QString(s_End) : this->getIdentifier(p_End.m_ItemID);
        };
        // Mermaid only accepts one colon per transition
        const QString l_Label = I_MermaidExporter::escape(MermaidTransition::toMermaid(*i_transition)).replace(':', "#58;");
        this->addComments(*i_transition);
        this->addLine(getEnd(i_transition->m_From) + " --> " + getEnd(i_transition->m_To) +
                      (l_Label.isEmpty() ? "" : (" : " + l_Label)));
    }
}

bool StateMermaidExporter::isEndWritable(const QUuid& p_ID, bool p_isInitial) const
{
    const QUuid l_Container = m_Containers[p_ID];
    bool l_isUsed = false;

    for( const TransitionModel* i_transition: m_Transitions )
    {
        const QUuid l_From = i_transition->m_From.m_ItemID;
        const QUuid l_To = i_transition->m_To.m_ItemID;
        if( p_ID == (p_isInitial ? l_To : l_From) )
        {
            // It would be the other one
            return false;
        }
        if( p_ID == (p_isInitial ? l_From : l_To) )
        {
            if( l_Container != this->getContainer(*i_transition) )
            {
                return false;
            }
            l_isUsed = true;
        }
    }

    // A note needs a name
    return l_isUsed && !this->hasNote(p_ID);
}
QUuid StateMermaidExporter::getContainer(const TransitionModel& p_Transition) const
{
    const QUuid l_From = m_Containers[p_Transition.m_From.m_ItemID];
    const QUuid l_To = m_Containers[p_Transition.m_To.m_ItemID];

    return (l_From == l_To) ? l_From : QUuid();
}

QString StateMermaidExporter::getCssClassLine(const QStringList& p_Identifiers, const QString& p_CssClass) const
{
    return "class " + p_Identifiers.join(',') + " " + p_CssClass;
}
