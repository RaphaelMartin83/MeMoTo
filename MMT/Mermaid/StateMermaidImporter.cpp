#include <QRegularExpression>

#include <algorithm>

#include <Model/ChoiceModel.h>
#include <Model/CircleStateModel.h>
#include <Model/ItemTypes.h>
#include <Model/NoteModel.h>
#include <Model/RectangleModel.h>
#include <Model/StateModel.h>
#include <Model/TransitionModel.h>

#include "MermaidData.h"
#include "MermaidIdentifier.h"
#include "MermaidTransition.h"
#include "StateMermaidImporter.h"

static const char* s_Identifier = "(\\w+(?:[-.]\\w+)*)";
static const char* s_CssClass = "(?::::([\\w-]+))?";

static QRegularExpression expression(const QString& p_Pattern)
{
    return QRegularExpression("^" + p_Pattern + "$", QRegularExpression::UseUnicodePropertiesOption);
}

QStringList StateMermaidImporter::getHeaders() const
{
    return QStringList() << "stateDiagram" << "stateDiagram-v2";
}

void StateMermaidImporter::clear()
{
    m_Identifiers.clear();
    m_Nodes.clear();
    m_Transitions.clear();
    m_OpenedStates.clear();
    m_CurrentRegions.clear();
    m_Notes.clear();
    m_isInNote = false;
}

bool StateMermaidImporter::readLine(const QString& p_Line)
{
    static const QRegularExpression s_CssClassLine = expression("class\\s+([^:]+?)\\s+([\\w-]+)");
    static const QRegularExpression s_Option = expression("(?:direction|hide|scale|accTitle|accDescr|click|style|classDef)\\b.*");
    static const QRegularExpression s_Description = expression(QString(s_Identifier) + s_CssClass + "\\s*(?::(?!:)\\s*(.*))?");

    if( m_isInNote )
    {
        m_isInNote = ("end note" != p_Line);
        if( m_isInNote )
        {
            m_Notes.last().m_Text += p_Line + '\n';
        }
        return true;
    }
    if( this->readNote(p_Line) || (("--" == p_Line) && this->readSeparator()) )
    {
        return true;
    }
    if( ("}" == p_Line) && !m_OpenedStates.isEmpty() )
    {
        m_OpenedStates.removeLast();
        return true;
    }
    const QRegularExpressionMatch l_CssClass = s_CssClassLine.match(p_Line);
    if( l_CssClass.hasMatch() )
    {
        this->addCssClass(l_CssClass.captured(1), l_CssClass.captured(2));
        return true;
    }
    if( this->readState(p_Line) || this->readTransition(p_Line) )
    {
        return true;
    }

    const QRegularExpressionMatch l_Description = s_Description.match(p_Line);
    if( l_Description.hasMatch() && !s_Option.match(p_Line).hasMatch() )
    {
        const QString l_Identifier = l_Description.captured(1);
        this->readIdentifier(l_Identifier);
        this->takeComments(l_Identifier);
        if( !l_Description.captured(2).isEmpty() )
        {
            this->addCssClass(l_Identifier, l_Description.captured(2));
        }
        m_Nodes[l_Identifier].m_Lines += I_MermaidImporter::unescape(l_Description.captured(3)).split('\n', Qt::SkipEmptyParts);
        return true;
    }

    return false;
}

bool StateMermaidImporter::readNote(const QString& p_Line)
{
    static const QRegularExpression s_Note = expression("note\\s+(left|right)\\s+of\\s+" + QString(s_Identifier) + "\\s*(?::\\s*(.*))?");
    static const QRegularExpression s_FreeNote = expression("note\\s+\"([^\"]*)\"\\s+as\\s+" + QString(s_Identifier));

    Note l_Note;
    const QRegularExpressionMatch l_Match = s_Note.match(p_Line);
    const QRegularExpressionMatch l_FreeMatch = s_FreeNote.match(p_Line);
    if( l_Match.hasMatch() )
    {
        l_Note.m_Side = l_Match.captured(1);
        l_Note.m_Target = l_Match.captured(2);
        l_Note.m_Text = l_Match.captured(3);
        this->readIdentifier(l_Note.m_Target);
        m_isInNote = !l_Match.hasCaptured(3);
    }
    else if( l_FreeMatch.hasMatch() )
    {
        l_Note.m_Text = l_FreeMatch.captured(1);
        l_Note.m_Identifier = l_FreeMatch.captured(2);
        l_Note.m_Container = this->getCurrentContainer();
    }
    else
    {
        return false;
    }
    this->takeComments("note " + QString::number(m_Notes.count()));
    m_Notes.append(l_Note);

    return true;
}

bool StateMermaidImporter::readSeparator()
{
    if( m_OpenedStates.isEmpty() )
    {
        return false;
    }

    const QString l_State = m_OpenedStates.last();
    if( !m_CurrentRegions.contains(l_State) )
    {
        // What has already been read is the first one
        const QString l_First = this->createRegion(l_State);
        for( auto i_node = m_Nodes.begin(); i_node != m_Nodes.end(); i_node++ )
        {
            if( (l_State == i_node->m_Container) && (l_First != i_node.key()) )
            {
                i_node->m_Container = l_First;
            }
        }
        for( Note& i_note: m_Notes )
        {
            i_note.m_Container = (l_State == i_note.m_Container) ? l_First : i_note.m_Container;
        }
    }
    m_CurrentRegions.insert(l_State, this->createRegion(l_State));

    return true;
}
QString StateMermaidImporter::createRegion(const QString& p_State)
{
    // Can't be the identifier of another one
    const QString l_Ret = "region " + QString::number(m_Identifiers.count()) + " of " + p_State;

    Node l_Region;
    l_Region.m_kind = Kind::REGION;
    l_Region.m_Container = p_State;
    m_Nodes.insert(l_Ret, l_Region);
    m_Identifiers.append(l_Ret);

    return l_Ret;
}
QString StateMermaidImporter::getCurrentContainer() const
{
    const QString l_State = this->getOpenedBlock();
    return m_CurrentRegions.value(l_State, l_State);
}
QString StateMermaidImporter::getOpenedBlock() const
{
    return m_OpenedStates.isEmpty() ? "" : m_OpenedStates.last();
}

bool StateMermaidImporter::readState(const QString& p_Line)
{
    static const QRegularExpression s_State = expression(
        "state\\s+(?:\"([^\"]*)\"\\s+as\\s+)?" + QString(s_Identifier) + "(?:\\s+as\\s+\"([^\"]*)\")?\\s*" + s_CssClass +
        "\\s*(?:<<(\\w+)>>|\\[\\[(\\w+)\\]\\])?\\s*(\\{)?");

    const QRegularExpressionMatch l_Match = s_State.match(p_Line);
    if( !l_Match.hasMatch() )
    {
        return false;
    }

    const QString l_Identifier = l_Match.captured(2);
    this->readIdentifier(l_Identifier);
    this->takeComments(l_Identifier);
    Node& l_rNode = m_Nodes[l_Identifier];
    l_rNode.m_Quoted += I_MermaidImporter::unescape(l_Match.captured(1) + l_Match.captured(3)).split('\n', Qt::SkipEmptyParts);
    if( !l_Match.captured(4).isEmpty() )
    {
        this->addCssClass(l_Identifier, l_Match.captured(4));
    }

    const QString l_Kind = (l_Match.captured(5) + l_Match.captured(6)).toLower();
    if( "choice" == l_Kind )
    {
        l_rNode.m_kind = Kind::CHOICE;
    }
    else if( "fork" == l_Kind )
    {
        l_rNode.m_kind = Kind::FORK;
    }
    else if( "join" == l_Kind )
    {
        l_rNode.m_kind = Kind::JOIN;
    }
    else if( !l_Kind.isEmpty() )
    {
        // Mermaid has no other one
        l_rNode.m_Stereotype = "<<" + l_Kind + ">>";
    }

    if( !l_Match.captured(7).isEmpty() )
    {
        l_rNode.m_kind = Kind::STATE;
        m_OpenedStates.append(l_Identifier);
    }

    return true;
}

bool StateMermaidImporter::readTransition(const QString& p_Line)
{
    // Mermaid does not use the class of [*] either
    static const QString s_End = "(?:\\[\\*\\](?::::[\\w-]+)?|" + QString(s_Identifier) + s_CssClass + ")";
    static const QRegularExpression s_Transition = expression(s_End + "\\s*-->\\s*" + s_End + "\\s*(?::\\s*(.*))?");

    const QRegularExpressionMatch l_Match = s_Transition.match(p_Line);
    if( !l_Match.hasMatch() )
    {
        return false;
    }

    Transition l_Transition;
    l_Transition.m_From = l_Match.captured(1);
    l_Transition.m_To = l_Match.captured(3);
    l_Transition.m_Label = I_MermaidImporter::unescape(l_Match.captured(5)).simplified();
    if( l_Transition.m_From.isEmpty() )
    {
        l_Transition.m_From = this->readEnd(true);
    }
    else
    {
        this->readIdentifier(l_Transition.m_From);
    }
    if( l_Transition.m_To.isEmpty() )
    {
        l_Transition.m_To = this->readEnd(false);
    }
    else
    {
        this->readIdentifier(l_Transition.m_To);
    }
    for( int i_end: {1, 3} )
    {
        if( !l_Match.captured(i_end + 1).isEmpty() )
        {
            this->addCssClass(l_Match.captured(i_end), l_Match.captured(i_end + 1));
        }
    }
    this->takeComments("transition " + QString::number(m_Transitions.count()));
    m_Transitions.append(l_Transition);

    return true;
}

void StateMermaidImporter::readIdentifier(const QString& p_Identifier)
{
    const QString l_Container = this->getCurrentContainer();

    if( !m_Nodes.contains(p_Identifier) )
    {
        Node l_Node;
        l_Node.m_Container = l_Container;
        m_Nodes.insert(p_Identifier, l_Node);
        m_Identifiers.append(p_Identifier);
    }
    else if( m_Nodes[p_Identifier].m_Container.isEmpty() )
    {
        // Naming a state into a block puts it there, unless it is the block itself or contains it
        for( QString i_container = l_Container; !i_container.isEmpty(); i_container = m_Nodes[i_container].m_Container )
        {
            if( i_container == p_Identifier )
            {
                return;
            }
        }
        m_Nodes[p_Identifier].m_Container = l_Container;
    }
}
QString StateMermaidImporter::readEnd(bool p_isInitial)
{
    // Can't be the identifier of another one
    const QString l_Ret = (p_isInitial ? "[*] from " : "[*] to ") + this->getCurrentContainer();

    this->readIdentifier(l_Ret);
    m_Nodes[l_Ret].m_kind = p_isInitial ? Kind::INITIAL : Kind::FINAL;

    return l_Ret;
}

void StateMermaidImporter::removeEmptyRegions()
{
    for( const QString& i_state: m_CurrentRegions.keys() )
    {
        QStringList l_Regions;
        for( const QString& i_region: m_Identifiers )
        {
            if( (Kind::REGION == m_Nodes[i_region].m_kind) && (i_state == m_Nodes[i_region].m_Container) )
            {
                l_Regions.append(i_region);
            }
        }
        QStringList l_Empty;
        for( const QString& i_region: l_Regions )
        {
            const bool l_isUsed = std::any_of(m_Nodes.cbegin(), m_Nodes.cend(), [&i_region](const Node& p_Node)
            {
                return i_region == p_Node.m_Container;
            });
            if( !l_isUsed )
            {
                l_Empty.append(i_region);
            }
        }
        if( l_Regions.count() - l_Empty.count() < 2 )
        {
            // There is only one, which is the whole state
            for( Node& i_node: m_Nodes )
            {
                i_node.m_Container = l_Regions.contains(i_node.m_Container) ? i_state : i_node.m_Container;
            }
            l_Empty = l_Regions;
        }
        for( const QString& i_region: l_Empty )
        {
            m_Nodes.remove(i_region);
            m_Identifiers.removeAll(i_region);
        }
        for( Note& i_note: m_Notes )
        {
            i_note.m_Container = l_Empty.contains(i_note.m_Container) ? i_state : i_note.m_Container;
        }
    }
}

void StateMermaidImporter::build(DiagramModel& p_rModel)
{
    this->removeEmptyRegions();
    this->buildContent("", p_rModel);

    for( qsizetype i_number = 0; i_number < m_Transitions.count(); i_number++ )
    {
        const Transition& l_Read = m_Transitions[i_number];
        const std::shared_ptr<TransitionModel> l_Transition = std::make_shared<TransitionModel>();
        l_Transition->m_From.m_ItemType = m_Nodes[l_Read.m_From].m_ItemType;
        l_Transition->m_From.m_ItemID = m_Nodes[l_Read.m_From].m_Item->m_ID;
        l_Transition->m_To.m_ItemType = m_Nodes[l_Read.m_To].m_ItemType;
        l_Transition->m_To.m_ItemID = m_Nodes[l_Read.m_To].m_Item->m_ID;
        MermaidTransition::fromMermaid(l_Read.m_Label, *l_Transition);
        this->fillComments("transition " + QString::number(i_number), *l_Transition);
        p_rModel.add(ItemTypes::TRANSITION, l_Transition);
    }

    for( qsizetype i_number = 0; i_number < m_Notes.count(); i_number++ )
    {
        const Note& l_Read = m_Notes[i_number];
        const Node l_Target = m_Nodes.value(l_Read.m_Target);
        const QString l_Container = l_Read.m_Target.isEmpty() ? l_Read.m_Container : l_Target.m_Container;
        ContainerModel* l_ContainerModel = dynamic_cast<ContainerModel*>(m_Nodes.value(l_Container).m_Item.get());
        ItemModel* l_Note = nullptr;
        I_MermaidImporter::addNote(l_Read.m_Text, l_Target.m_Item.get(), l_Target.m_ItemType,
                                   (nullptr != l_ContainerModel) ? l_ContainerModel->m_Contained : p_rModel, p_rModel, l_Note);
        this->fillComments("note " + QString::number(i_number), *l_Note);
        if( !l_Read.m_Side.isEmpty() && ("right" != l_Read.m_Side) )
        {
            l_Note->m_Mermaid.insert(MermaidItemData::SIDE, l_Read.m_Side);
        }
        if( !l_Read.m_Identifier.isEmpty() )
        {
            this->fillItem(l_Read.m_Identifier, "FreeNote_1", *l_Note);
        }
    }
}
void StateMermaidImporter::buildContent(const QString& p_Container, DiagramModel& p_rModel)
{
    for( const QString& i_identifier: m_Identifiers )
    {
        Node& l_rNode = m_Nodes[i_identifier];
        if( p_Container != l_rNode.m_Container )
        {
            continue;
        }

        DiagramModel::Item l_Item;
        switch( l_rNode.m_kind )
        {
        case Kind::STATE:
        {
            std::shared_ptr<StateModel> l_State = std::make_shared<StateModel>();
            StateMermaidImporter::readDescription(i_identifier, l_rNode, *l_State);
            this->fillItem(i_identifier, MermaidIdentifier::fromName(l_State->m_Name, "State"), *l_State);
            this->buildContent(i_identifier, l_State->m_Contained);
            l_rNode.m_ItemType = ConnectableTypes::STATE;
            p_rModel.add(ItemTypes::STATE, l_State);
            l_Item = l_State;
            break;
        }
        case Kind::CHOICE:
        {
            std::shared_ptr<ChoiceModel> l_Choice = std::make_shared<ChoiceModel>();
            const QStringList l_Lines = l_rNode.m_Quoted + l_rNode.m_Lines;
            l_Choice->m_Name = l_Lines.isEmpty() ? i_identifier : l_Lines.join(' ');
            this->fillItem(i_identifier, MermaidIdentifier::fromName(l_Choice->m_Name, "Choice"), *l_Choice);
            l_rNode.m_ItemType = ConnectableTypes::CHOICE;
            p_rModel.add(ItemTypes::CHOICE, l_Choice);
            l_Item = l_Choice;
            break;
        }
        case Kind::INITIAL:
        {
            l_Item = std::make_shared<CircleStateModel>();
            l_rNode.m_ItemType = ConnectableTypes::INITIAL_STATE;
            p_rModel.add(ItemTypes::INITIAL_STATE, l_Item);
            break;
        }
        case Kind::FINAL:
        {
            l_Item = std::make_shared<CircleStateModel>();
            l_rNode.m_ItemType = ConnectableTypes::FINAL_STATE;
            p_rModel.add(ItemTypes::FINAL_STATE, l_Item);
            break;
        }
        case Kind::FORK:
        case Kind::JOIN:
        {
            const bool l_isFork = (Kind::FORK == l_rNode.m_kind);
            l_Item = std::make_shared<RectangleModel>();
            this->fillItem(i_identifier, l_isFork ? "Fork_1" : "Join_1", *l_Item);
            l_rNode.m_ItemType = l_isFork ? ConnectableTypes::FORK : ConnectableTypes::JOIN;
            p_rModel.add(l_isFork ? ItemTypes::FORK : ItemTypes::JOIN, l_Item);
            break;
        }
        case Kind::REGION:
        {
            const std::shared_ptr<BoxModel> l_Region = std::make_shared<BoxModel>();
            this->buildContent(i_identifier, l_Region->m_Contained);
            l_rNode.m_ItemType = ConnectableTypes::REGION;
            p_rModel.add(ItemTypes::REGION, l_Region);
            l_Item = l_Region;
            break;
        }
        }
        l_rNode.m_Item = l_Item;
    }
}

void StateMermaidImporter::readDescription(const QString& p_Identifier, const Node& p_Node, StateModel& p_rState)
{
    static const QRegularExpression s_Forbidden("[^A-Za-z0-9_]+");
    // What the exporter makes of a name
    const auto isNamed = [&p_Identifier](QString p_Name)
    {
        return p_Identifier.contains(p_Name.replace(s_Forbidden, "_"));
    };

    QStringList l_Names;
    for( const QString& i_line: p_Node.m_Quoted + p_Node.m_Lines )
    {
        if( i_line.startsWith("->") && !l_Names.isEmpty() )
        {
            p_rState.m_EntryAction = i_line.mid(2).trimmed();
        }
        else if( i_line.startsWith("<-") && !l_Names.isEmpty() )
        {
            p_rState.m_ExitAction = i_line.mid(2).trimmed();
        }
        else
        {
            l_Names.append(i_line.trimmed());
        }
    }

    // The stereotype is just before the name, on the same line of the file
    p_rState.m_Stereotype = p_Node.m_Stereotype;
    if( (l_Names.count() > 1) && (p_Node.m_Quoted.count() > 1) &&
        ((l_Names[0].startsWith("<<") && l_Names[0].endsWith(">>")) || (!isNamed(l_Names[0]) && isNamed(l_Names[1]))) )
    {
        p_rState.m_Stereotype = l_Names.takeFirst();
    }
    p_rState.m_Name = l_Names.isEmpty() ? p_Identifier : l_Names.takeFirst();
    p_rState.m_Description = l_Names;
}
