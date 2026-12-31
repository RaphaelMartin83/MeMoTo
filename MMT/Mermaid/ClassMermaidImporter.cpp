#include <Model/AssociationModel.h>
#include <Model/ClassModel.h>
#include <Model/ItemTypes.h>
#include <Model/NoteModel.h>

#include "ClassMermaidImporter.h"
#include "MermaidData.h"
#include "MermaidIdentifier.h"
#include "MermaidMember.h"
#include "MermaidRelation.h"

static const char* s_Identifier = "((?:`[^`]+`|\\w+(?:[-.]\\w+)*)(?:~[^\\s~][^~]*~(?:[^\\s~]*~)*)?)";
static const char* s_CssClass = "(?::::([\\w-]+))?";

static QRegularExpression expression(const QString& p_Pattern)
{
    return QRegularExpression("^" + p_Pattern + "$", QRegularExpression::UseUnicodePropertiesOption);
}

QStringList ClassMermaidImporter::getHeaders() const
{
    return QStringList() << "classDiagram" << "classDiagram-v2";
}

void ClassMermaidImporter::clear()
{
    m_Identifiers.clear();
    m_Classes.clear();
    m_Containers.clear();
    m_Relations.clear();
    m_OpenedClass.clear();
    m_Notes.clear();
    m_NamespacePaths.clear();
    m_Namespaces.clear();
    m_ClassNamespaces.clear();
    m_OpenedNamespaces.clear();
}

bool ClassMermaidImporter::readLine(const QString& p_Line)
{
    static const QRegularExpression s_Member = expression(QString(s_Identifier) + "\\s*:(?!::)\\s*(.+)");
    // These ones begin like a member
    static const QRegularExpression s_NotMember = expression("(note|click|link|callback|direction|style|classDef|cssClass|"
                                                             "accTitle|accDescr)\\b.*");

    if( !m_OpenedClass.isEmpty() )
    {
        if( "}" == p_Line )
        {
            m_OpenedClass.clear();
        }
        else
        {
            this->readMember(m_OpenedClass, p_Line);
        }
        return true;
    }
    if( ("}" == p_Line) && !m_OpenedNamespaces.isEmpty() )
    {
        m_OpenedNamespaces.removeLast();
        return true;
    }
    if( this->readNamespace(p_Line) || this->readNote(p_Line) || this->readStereotype(p_Line) ||
        this->readClass(p_Line) || this->readRelation(p_Line) )
    {
        return true;
    }

    const QRegularExpressionMatch l_Member = s_Member.match(p_Line);
    if( l_Member.hasMatch() && !s_NotMember.match(p_Line).hasMatch() )
    {
        this->readMember(this->readIdentifier(l_Member.captured(1)), l_Member.captured(2));
        return true;
    }

    return false;
}

bool ClassMermaidImporter::readNamespace(const QString& p_Line)
{
    static const QRegularExpression s_Namespace = expression("namespace\\s+(?:`([^`]+)`|(\\w[\\w.-]*))\\s*(?:\\[\"([^\"]*)\"\\])?\\s*\\{");

    const QRegularExpressionMatch l_Match = s_Namespace.match(p_Line);
    if( !l_Match.hasMatch() )
    {
        return false;
    }

    QString l_Path = m_OpenedNamespaces.isEmpty() ? "" : m_OpenedNamespaces.last();
    for( const QString& i_name: (l_Match.captured(1) + l_Match.captured(2)).split('.', Qt::SkipEmptyParts) )
    {
        l_Path += (l_Path.isEmpty() ? "" : ".") + i_name;
        if( !m_Namespaces.contains(l_Path) )
        {
            const std::shared_ptr<BoxModel> l_Namespace = std::make_shared<BoxModel>();
            l_Namespace->m_Name = i_name;
            m_Namespaces.insert(l_Path, l_Namespace);
            m_NamespacePaths.append(l_Path);
        }
    }

    BoxModel& l_rNamespace = *m_Namespaces[l_Path];
    const QString l_Label = I_MermaidImporter::unescape(l_Match.captured(3)).simplified();
    if( !l_Label.isEmpty() )
    {
        l_rNamespace.m_Name = l_Label;
    }
    this->takeComments("namespace " + l_Path);
    m_OpenedNamespaces.append(l_Path);

    return true;
}

bool ClassMermaidImporter::readNote(const QString& p_Line)
{
    static const QRegularExpression s_Note = expression("note\\s+(?:for\\s+" + QString(s_Identifier) + "\\s+)?\"([^\"]*)\"");

    const QRegularExpressionMatch l_Match = s_Note.match(p_Line);
    if( !l_Match.hasMatch() )
    {
        return false;
    }

    Note l_Note;
    l_Note.m_Text = l_Match.captured(2);
    l_Note.m_Target = l_Match.captured(1).isEmpty() ? "" : this->readIdentifier(l_Match.captured(1));
    this->takeComments("note " + QString::number(m_Notes.count()));
    m_Notes.append(l_Note);

    return true;
}

bool ClassMermaidImporter::readStereotype(const QString& p_Line)
{
    static const QRegularExpression s_Stereotype = expression("(<<.*>>)\\s*" + QString(s_Identifier));

    const QRegularExpressionMatch l_Match = s_Stereotype.match(p_Line);
    if( l_Match.hasMatch() )
    {
        const QString l_Class = this->readIdentifier(l_Match.captured(2));
        this->takeComments(l_Class);
        this->addStereotype(l_Class, l_Match.captured(1));
    }
    return l_Match.hasMatch();
}
void ClassMermaidImporter::addStereotype(const QString& p_Class, const QString& p_Stereotype)
{
    QString& l_rStereotype = m_Classes[p_Class]->m_Stereotype;
    if( !l_rStereotype.contains(p_Stereotype) )
    {
        l_rStereotype += (l_rStereotype.isEmpty() ? "" : " ") + p_Stereotype;
    }
}

bool ClassMermaidImporter::readClass(const QString& p_Line)
{
    static const QRegularExpression s_Class = expression("class\\s+" + QString(s_Identifier) +
                                                         "\\s*(?:\\[\"([^\"]*)\"\\])?\\s*" + s_CssClass +
                                                         "\\s*(<<.*>>)?\\s*(\\{)?");

    const QRegularExpressionMatch l_Match = s_Class.match(p_Line);
    if( !l_Match.hasMatch() )
    {
        return false;
    }

    const QString l_Identifier = this->readIdentifier(l_Match.captured(1));
    this->takeComments(l_Identifier);
    if( !m_OpenedNamespaces.isEmpty() )
    {
        m_ClassNamespaces.insert(l_Identifier, m_OpenedNamespaces.last());
    }
    const QString l_Label = I_MermaidImporter::unescape(l_Match.captured(2)).simplified();
    if( !l_Label.isEmpty() )
    {
        m_Classes[l_Identifier]->m_Name = l_Label;
    }
    if( l_Match.hasCaptured(3) )
    {
        this->addCssClass(l_Identifier, l_Match.captured(3));
    }
    if( !l_Match.captured(4).isEmpty() )
    {
        this->addStereotype(l_Identifier, l_Match.captured(4));
    }
    if( !l_Match.captured(5).isEmpty() )
    {
        m_OpenedClass = l_Identifier;
    }

    return true;
}

bool ClassMermaidImporter::readRelation(const QString& p_Line)
{
    static const QString s_Cardinality("\\s*(\"[^\"]*\")?\\s*");
    static const QRegularExpression s_Relation = expression(
        QString(s_Identifier) + s_CssClass + s_Cardinality +
        MermaidRelation::getExpression() +
        s_Cardinality + s_Identifier + s_CssClass + "\\s*(?::\\s*(.*))?");

    const QRegularExpressionMatch l_Match = s_Relation.match(p_Line);
    if( !l_Match.hasMatch() )
    {
        return false;
    }

    const QString l_Left = this->readIdentifier(l_Match.captured(1));
    const QString l_Right = this->readIdentifier(l_Match.captured(8));
    for( const QPair<QString, int>& i_css: {qMakePair(l_Left, 2), qMakePair(l_Right, 9)} )
    {
        if( !l_Match.captured(i_css.second).isEmpty() )
        {
            this->addCssClass(i_css.first, l_Match.captured(i_css.second));
        }
    }
    Relation l_Relation;
    l_Relation.m_Type = ItemTypes::ASSOCIATION;
    l_Relation.m_Style = MermaidRelation::fromMermaid(l_Match.captured(4), l_Match.captured(5), l_Match.captured(6));
    l_Relation.m_From = l_Left;
    l_Relation.m_To = l_Right;
    l_Relation.m_FromCardinality = I_MermaidImporter::unescape(l_Match.captured(3).remove('"'));
    l_Relation.m_ToCardinality = I_MermaidImporter::unescape(l_Match.captured(7).remove('"'));
    l_Relation.m_Label = I_MermaidImporter::unescape(l_Match.captured(10)).simplified();

    const RelationStyle l_Line{eRelationTip_None, eRelationTip_None, false};
    if( (l_Line == l_Relation.m_Style) && ("contains" == l_Relation.m_Label) && this->putInto(l_Left, l_Right) )
    {
        return true;
    }

    // MeMoTo has its own types for the most usual ones, whatever the side they are written from
    const RelationStyle l_Reversed{l_Relation.m_Style.m_ToTip, l_Relation.m_Style.m_FromTip, l_Relation.m_Style.m_isDashed};
    for( const char* i_type: {ItemTypes::GENERALIZATION, ItemTypes::IMPLEMENTATION, ItemTypes::AGGREGATION, ItemTypes::COMPOSITION} )
    {
        const RelationStyle l_Style = RelationStyle::ofType(i_type);
        if( l_Style == l_Reversed )
        {
            qSwap(l_Relation.m_From, l_Relation.m_To);
            qSwap(l_Relation.m_FromCardinality, l_Relation.m_ToCardinality);
        }
        if( (l_Style == l_Reversed) || (l_Style == l_Relation.m_Style) )
        {
            l_Relation.m_Type = i_type;
            break;
        }
    }
    this->takeComments("relation " + QString::number(m_Relations.count()));
    m_Relations.append(l_Relation);

    return true;
}

void ClassMermaidImporter::readMember(const QString& p_Class, const QString& p_Member)
{
    this->takeComments(p_Class);

    const QString l_Text = p_Member.trimmed();
    if( l_Text.startsWith("<<") && l_Text.endsWith(">>") )
    {
        this->addStereotype(p_Class, l_Text);
        return;
    }

    bool l_isMethod = false;
    const QString l_Member = MermaidMember::fromMermaid(l_Text, l_isMethod);
    ClassModel& l_rClass = *m_Classes[p_Class];
    (l_isMethod ? l_rClass.m_Methods : l_rClass.m_Attributes).append(l_Member);
}

QString ClassMermaidImporter::readIdentifier(const QString& p_Text)
{
    QString l_Name = p_Text;
    l_Name.remove('`');
    const QString l_Ret = l_Name.section('~', 0, 0);

    if( !m_Classes.contains(l_Ret) )
    {
        std::shared_ptr<ClassModel> l_Class = std::make_shared<ClassModel>();
        l_Class->m_Name = l_Ret;
        m_Classes.insert(l_Ret, l_Class);
        m_Identifiers.append(l_Ret);
    }
    if( (l_Name != l_Ret) && (l_Ret == m_Classes[l_Ret]->m_Name) )
    {
        m_Classes[l_Ret]->m_Name = MermaidMember::templateFromMermaid(l_Name);
    }

    return l_Ret;
}

bool ClassMermaidImporter::putInto(const QString& p_Container, const QString& p_Contained)
{
    if( m_Containers.contains(p_Contained) )
    {
        return false;
    }
    for( QString i_container = p_Container; !i_container.isEmpty(); i_container = m_Containers.value(i_container) )
    {
        if( i_container == p_Contained )
        {
            return false;
        }
    }

    m_Containers.insert(p_Contained, p_Container);
    return true;
}

void ClassMermaidImporter::build(DiagramModel& p_rModel)
{
    for( const QString& i_path: m_NamespacePaths )
    {
        const std::shared_ptr<BoxModel> l_Namespace = m_Namespaces[i_path];
        const qsizetype l_end = i_path.lastIndexOf('.');
        const QString l_Identifier = i_path.mid(l_end + 1);
        if( (l_Identifier != l_Namespace->m_Name) || (l_Identifier != MermaidIdentifier::fromName(l_Identifier, "Namespace")) )
        {
            l_Namespace->m_Mermaid.insert(MermaidItemData::NAMESPACE, l_Identifier);
        }
        this->fillComments("namespace " + i_path, *l_Namespace);
        DiagramModel& l_rModel = (-1 == l_end) ? p_rModel : m_Namespaces[i_path.left(l_end)]->m_Contained;
        l_rModel.add(ItemTypes::NAMESPACE, l_Namespace);
    }

    // What contains a class, and will contain the notes about it
    const auto getContainer = [this, &p_rModel](const QString& p_Class) -> DiagramModel&
    {
        if( m_Containers.contains(p_Class) )
        {
            return m_Classes[m_Containers[p_Class]]->m_Contained;
        }
        return m_ClassNamespaces.contains(p_Class) ? m_Namespaces[m_ClassNamespaces[p_Class]]->m_Contained : p_rModel;
    };
    for( const QString& i_identifier: m_Identifiers )
    {
        const std::shared_ptr<ClassModel> l_Class = m_Classes[i_identifier];
        this->fillItem(i_identifier, MermaidIdentifier::fromName(MermaidMember::withoutTemplate(l_Class->m_Name), "Class"), *l_Class);
        getContainer(i_identifier).add(ItemTypes::CLASS, l_Class);
    }

    for( qsizetype i_note = 0; i_note < m_Notes.count(); i_note++ )
    {
        const QString l_Target = m_Notes[i_note].m_Target;
        ItemModel* l_Note = nullptr;
        I_MermaidImporter::addNote(m_Notes[i_note].m_Text, l_Target.isEmpty() ? nullptr : m_Classes[l_Target].get(),
                                   ConnectableTypes::CLASS, l_Target.isEmpty() ? p_rModel : getContainer(l_Target), p_rModel, l_Note);
        this->fillComments("note " + QString::number(i_note), *l_Note);
    }

    for( qsizetype i_number = 0; i_number < m_Relations.count(); i_number++ )
    {
        const Relation& l_Relation = m_Relations[i_number];
        const std::shared_ptr<RelationModel> l_Connector =
            std::dynamic_pointer_cast<RelationModel>(DiagramModel::createItem(l_Relation.m_Type));
        l_Connector->m_From.m_ItemType = ConnectableTypes::CLASS;
        l_Connector->m_From.m_ItemID = m_Classes[l_Relation.m_From]->m_ID;
        l_Connector->m_To.m_ItemType = ConnectableTypes::CLASS;
        l_Connector->m_To.m_ItemID = m_Classes[l_Relation.m_To]->m_ID;
        l_Connector->m_FromCardinality = l_Relation.m_FromCardinality;
        l_Connector->m_ToCardinality = l_Relation.m_ToCardinality;
        l_Connector->setText(l_Relation.m_Label);
        this->fillComments("relation " + QString::number(i_number), *l_Connector);

        AssociationModel* l_Association = dynamic_cast<AssociationModel*>(l_Connector.get());
        if( nullptr != l_Association )
        {
            l_Association->m_Style = l_Relation.m_Style;
        }
        p_rModel.add(l_Relation.m_Type, l_Connector);
    }
}
