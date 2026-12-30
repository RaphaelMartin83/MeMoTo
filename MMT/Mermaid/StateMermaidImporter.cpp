#include <QRegularExpression>

#include <Model/ChoiceModel.h>
#include <Model/CircleStateModel.h>
#include <Model/ItemTypes.h>
#include <Model/StateModel.h>
#include <Model/TransitionModel.h>

#include "StateMermaidImporter.h"

static const char* s_Identifier = "(\\w+(?:[-.]\\w+)*)";
static const char* s_CssClass = "(?::::([\\w-]+))?";

static QRegularExpression expression(const QString& p_Pattern)
{
    return QRegularExpression("^" + p_Pattern + "$", QRegularExpression::UseUnicodePropertiesOption);
}

static void readLabel(const QString& p_Label, TransitionModel& p_rTransition)
{
    // Either as MeMoTo displays them, [guard]event/action, or as in UML: event [guard] / action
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
    m_isInNote = false;
}

bool StateMermaidImporter::readLine(const QString& p_Line)
{
    static const QRegularExpression s_Note = expression("note\\s+(?:left|right)\\s+of\\s+[^:]*(:.*)?");
    static const QRegularExpression s_CssClassLine = expression("class\\s+([^:]+?)\\s+([\\w-]+)");
    static const QRegularExpression s_Option = expression("(?:direction|hide|scale|accTitle|accDescr|click|style|classDef)\\b.*");
    static const QRegularExpression s_Description = expression(QString(s_Identifier) + s_CssClass + "\\s*(?::(?!:)\\s*(.*))?");

    if( m_isInNote )
    {
        m_isInNote = ("end note" != p_Line);
        return true;
    }
    const QRegularExpressionMatch l_Note = s_Note.match(p_Line);
    if( l_Note.hasMatch() )
    {
        m_isInNote = l_Note.captured(1).isEmpty();
        return false;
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
        if( !l_Description.captured(2).isEmpty() )
        {
            this->addCssClass(l_Identifier, l_Description.captured(2));
        }
        m_Nodes[l_Identifier].m_Lines += I_MermaidImporter::unescape(l_Description.captured(3)).split('\n', Qt::SkipEmptyParts);
        return true;
    }

    return false;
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
    Node& l_rNode = m_Nodes[l_Identifier];
    l_rNode.m_Lines += I_MermaidImporter::unescape(l_Match.captured(1) + l_Match.captured(3)).split('\n', Qt::SkipEmptyParts);
    if( !l_Match.captured(4).isEmpty() )
    {
        this->addCssClass(l_Identifier, l_Match.captured(4));
    }

    const QString l_Kind = (l_Match.captured(5) + l_Match.captured(6)).toLower();
    if( "choice" == l_Kind )
    {
        l_rNode.m_kind = Kind::CHOICE;
    }
    else if( !l_Kind.isEmpty() )
    {
        // Forks and joins do not exist in MeMoTo
        l_rNode.m_Stereotype = "<<" + l_Kind + ">>";
        this->addRemark("imported as a state");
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
    static const QString s_End = "(?:\\[\\*\\]|" + QString(s_Identifier) + s_CssClass + ")";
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
        this->addRemark("has a final state, which is imported as a state");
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
    m_Transitions.append(l_Transition);

    return true;
}

void StateMermaidImporter::readIdentifier(const QString& p_Identifier)
{
    const QString l_Container = m_OpenedStates.isEmpty() ? "" : m_OpenedStates.last();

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
    const QString l_Ret = (p_isInitial ? "[*] from " : "[*] to ") + (m_OpenedStates.isEmpty() ? "" : m_OpenedStates.last());

    this->readIdentifier(l_Ret);
    if( p_isInitial )
    {
        m_Nodes[l_Ret].m_kind = Kind::INITIAL;
    }
    else
    {
        m_Nodes[l_Ret].m_Lines = QStringList("Final");
    }

    return l_Ret;
}

void StateMermaidImporter::build(DiagramModel& p_rModel)
{
    this->buildContent("", p_rModel);

    for( const Transition& i_transition: m_Transitions )
    {
        std::shared_ptr<TransitionModel> l_Transition = std::make_shared<TransitionModel>();
        l_Transition->m_From.m_ItemType = m_Nodes[i_transition.m_From].m_ItemType;
        l_Transition->m_From.m_ItemID = m_Nodes[i_transition.m_From].m_ID;
        l_Transition->m_To.m_ItemType = m_Nodes[i_transition.m_To].m_ItemType;
        l_Transition->m_To.m_ItemID = m_Nodes[i_transition.m_To].m_ID;
        readLabel(i_transition.m_Label, *l_Transition);
        p_rModel.add(ItemTypes::TRANSITION, l_Transition);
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
            l_State->m_Color = this->getColor(i_identifier);
            this->buildContent(i_identifier, l_State->m_Contained);
            l_rNode.m_ItemType = ConnectableTypes::STATE;
            p_rModel.add(ItemTypes::STATE, l_State);
            l_Item = l_State;
            break;
        }
        case Kind::CHOICE:
        {
            std::shared_ptr<ChoiceModel> l_Choice = std::make_shared<ChoiceModel>();
            l_Choice->m_Name = l_rNode.m_Lines.isEmpty() ? i_identifier : l_rNode.m_Lines.join(' ');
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
        }
        l_rNode.m_ID = l_Item->m_ID;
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
    for( const QString& i_line: p_Node.m_Lines )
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

    // The stereotype is just before the name
    p_rState.m_Stereotype = p_Node.m_Stereotype;
    if( (l_Names.count() > 1) &&
        ((l_Names[0].startsWith("<<") && l_Names[0].endsWith(">>")) || (!isNamed(l_Names[0]) && isNamed(l_Names[1]))) )
    {
        p_rState.m_Stereotype = l_Names.takeFirst();
    }
    p_rState.m_Name = l_Names.isEmpty() ? p_Identifier : l_Names.join(' ');
}
