#include <QRegularExpression>

#include <Model/AssociationModel.h>
#include <Model/ClassModel.h>
#include <Model/ItemTypes.h>
#include <Model/NoteModel.h>

#include "ClassMermaidExporter.h"
#include "MermaidData.h"
#include "MermaidIdentifier.h"
#include "MermaidMember.h"
#include "MermaidRelation.h"

QString ClassMermaidExporter::getHeader() const
{
    return "classDiagram";
}

void ClassMermaidExporter::write(const DiagramModel& p_Model)
{
    m_Contained.clear();

    this->writeNamespaces(p_Model);
    this->writeClasses(p_Model, "");
    for( const QString& i_contained: m_Contained )
    {
        this->addLine(i_contained);
    }

    for( const char* i_type: {ItemTypes::GENERALIZATION, ItemTypes::IMPLEMENTATION, ItemTypes::AGGREGATION,
                              ItemTypes::COMPOSITION, ItemTypes::ASSOCIATION} )
    {
        this->writeRelations(p_Model, i_type);
    }
    this->writeNotes(p_Model);
}

void ClassMermaidExporter::writeClasses(const DiagramModel& p_Model, const QString& p_Container)
{
    for( const char* i_type: {ItemTypes::CLASS, ItemTypes::EXTERNAL_CLASS} )
    {
        for( const DiagramModel::Item& i_item: p_Model.getItems(i_type) )
        {
            const ClassModel* l_Class = dynamic_cast<const ClassModel*>(i_item.get());
            if( nullptr != l_Class )
            {
                this->writeClass(*l_Class, p_Container);
            }
        }
    }
}
void ClassMermaidExporter::writeClass(const ClassModel& p_Class, const QString& p_Container)
{
    const QString l_Name = p_Class.m_Name.trimmed();
    const QString l_Identifier = this->createIdentifier(p_Class.m_ID, MermaidMember::withoutTemplate(l_Name), "Class");

    QString l_Line = "class " + l_Identifier;
    if( (l_Identifier != l_Name) && (l_Identifier == MermaidMember::withoutTemplate(l_Name)) )
    {
        l_Line = "class " + MermaidMember::templateToMermaid(l_Name);
    }
    else if( (l_Identifier != l_Name) && !l_Name.isEmpty() )
    {
        l_Line += "[" + I_MermaidExporter::quote(QStringList(l_Name)) + "]";
    }

    QStringList l_Members = ClassMermaidExporter::stereotypeToMermaid(p_Class.m_Stereotype);
    if( !p_Class.m_isContentToHide )
    {
        for( const QString& i_attribute: p_Class.m_Attributes )
        {
            l_Members.append(MermaidMember::toMermaid(i_attribute, false));
        }
        for( const QString& i_method: p_Class.m_Methods )
        {
            l_Members.append(MermaidMember::toMermaid(i_method, true));
        }
        l_Members.removeAll("");
    }

    this->addComments(p_Class);
    if( l_Members.isEmpty() )
    {
        this->addLine(l_Line);
    }
    else
    {
        this->beginBlock(l_Line + " {");
        for( const QString& i_member: l_Members )
        {
            this->addLine(i_member);
        }
        this->endBlock();
    }

    this->addStyle(l_Identifier, p_Class, p_Class.m_Color);
    if( !p_Container.isEmpty() )
    {
        m_Contained.append(p_Container + " -- " + l_Identifier + " : contains");
    }

    this->writeClasses(p_Class.m_Contained, l_Identifier);
}

QList<const BoxModel*> ClassMermaidExporter::getNamespaces(const DiagramModel& p_Model)
{
    QList<const BoxModel*> l_Ret;
    for( const DiagramModel::Item& i_item: p_Model.getItems(ItemTypes::NAMESPACE) )
    {
        const BoxModel* l_Namespace = dynamic_cast<const BoxModel*>(i_item.get());
        if( (nullptr != l_Namespace) && ClassMermaidExporter::hasClasses(l_Namespace->m_Contained) )
        {
            l_Ret.append(l_Namespace);
        }
    }
    return l_Ret;
}
bool ClassMermaidExporter::hasClasses(const DiagramModel& p_Model)
{
    return !p_Model.getItems(ItemTypes::CLASS).isEmpty() || !p_Model.getItems(ItemTypes::EXTERNAL_CLASS).isEmpty() ||
           !ClassMermaidExporter::getNamespaces(p_Model).isEmpty();
}

void ClassMermaidExporter::writeNamespaces(const DiagramModel& p_Model)
{
    for( const BoxModel* i_namespace: ClassMermaidExporter::getNamespaces(p_Model) )
    {
        this->writeNamespace(*i_namespace, "");
    }
    // A class can't contain them in mermaid
    for( const char* i_type: {ItemTypes::CLASS, ItemTypes::EXTERNAL_CLASS} )
    {
        for( const DiagramModel::Item& i_item: p_Model.getItems(i_type) )
        {
            const ClassModel* l_Class = dynamic_cast<const ClassModel*>(i_item.get());
            if( nullptr != l_Class )
            {
                this->writeNamespaces(l_Class->m_Contained);
            }
        }
    }
}
void ClassMermaidExporter::writeNamespace(const BoxModel& p_Namespace, const QString& p_Prefix)
{
    // Two namespaces may have the same name, if they are not in the same one
    const QString l_Kept = p_Namespace.m_Mermaid[MermaidItemData::NAMESPACE].toString();
    const QString l_Name = p_Namespace.m_Name.trimmed();
    const QString l_Identifier = MermaidIdentifier::isValid(l_Kept) ? l_Kept : MermaidIdentifier::fromName(l_Name, "Namespace");
    const bool l_hasLabel = !l_Name.isEmpty() && (l_Name != l_Identifier);

    // Those which only contain another one are written on one line: A.B.C
    const QList<const BoxModel*> l_Namespaces = ClassMermaidExporter::getNamespaces(p_Namespace.m_Contained);
    const bool l_hasOwnClasses = !p_Namespace.m_Contained.getItems(ItemTypes::CLASS).isEmpty() ||
                                 !p_Namespace.m_Contained.getItems(ItemTypes::EXTERNAL_CLASS).isEmpty();
    this->addComments(p_Namespace);
    if( !l_hasLabel && !l_hasOwnClasses && (1 == l_Namespaces.count()) )
    {
        this->writeNamespace(*l_Namespaces.first(), p_Prefix + l_Identifier + ".");
        return;
    }

    this->beginBlock("namespace " + p_Prefix + l_Identifier +
                     (l_hasLabel ? ("[" + I_MermaidExporter::quote(QStringList(l_Name)) + "]") : "") + " {");
    for( const BoxModel* i_namespace: l_Namespaces )
    {
        this->writeNamespace(*i_namespace, "");
    }
    this->writeClasses(p_Namespace.m_Contained, "");
    this->endBlock();
}

void ClassMermaidExporter::writeNotes(const DiagramModel& p_Model)
{
    for( const QString& i_type: p_Model.getTypes() )
    {
        for( const DiagramModel::Item& i_item: p_Model.getItems(i_type) )
        {
            const ContainerModel* l_Container = dynamic_cast<const ContainerModel*>(i_item.get());
            if( nullptr != l_Container )
            {
                this->writeNotes(l_Container->m_Contained);
            }

            const NoteModel* l_Note = dynamic_cast<const NoteModel*>(i_item.get());
            if( nullptr == l_Note )
            {
                continue;
            }
            const QString l_Text = I_MermaidExporter::quote(l_Note->m_Text.split('\n'));
            QStringList l_Targets;
            for( const QUuid& i_target: this->getNoteTargets(l_Note->m_ID) )
            {
                l_Targets.append(this->getIdentifier(i_target));
            }
            l_Targets.removeAll("");

            this->addComments(*l_Note);
            for( const QString& i_target: l_Targets )
            {
                this->addLine("note for " + i_target + " " + l_Text);
            }
            if( l_Targets.isEmpty() )
            {
                this->addLine("note " + l_Text);
            }
        }
    }
}

void ClassMermaidExporter::writeRelations(const DiagramModel& p_Model, const QString& p_Type)
{
    for( const DiagramModel::Item& i_item: p_Model.getItems(p_Type) )
    {
        const RelationModel* l_Relation = dynamic_cast<const RelationModel*>(i_item.get());
        if( nullptr == l_Relation )
        {
            continue;
        }

        const QString l_From = this->getIdentifier(l_Relation->m_From.m_ItemID);
        const QString l_To = this->getIdentifier(l_Relation->m_To.m_ItemID);
        if( l_From.isEmpty() || l_To.isEmpty() )
        {
            // It can't exist without both of its ends
            continue;
        }

        this->addComments(*l_Relation);
        const AssociationModel* l_Association = dynamic_cast<const AssociationModel*>(l_Relation);
        const RelationStyle l_Style = (nullptr != l_Association) ? l_Association->m_Style : RelationStyle::ofType(p_Type);
        QStringList l_Words;
        l_Words << l_From << ClassMermaidExporter::cardinalityToMermaid(l_Relation->m_FromCardinality)
                << MermaidRelation::toMermaid(l_Style)
                << ClassMermaidExporter::cardinalityToMermaid(l_Relation->m_ToCardinality) << l_To;
        l_Words.removeAll("");
        // Mermaid only accepts one colon per relation
        const QString l_Text = I_MermaidExporter::escape(l_Relation->getText()).replace(':', "#58;");
        this->addLine(l_Words.join(' ') + (l_Text.isEmpty() ? "" : (" : " + l_Text)));
    }
}

QString ClassMermaidExporter::cardinalityToMermaid(const QString& p_Cardinality)
{
    // Nothing else has a meaning there, above all the stars
    QString l_Ret = p_Cardinality.simplified();
    l_Ret.replace('#', "#35;").replace('"', "#quot;");
    return l_Ret.isEmpty() ? "" : ('"' + l_Ret + '"');
}

QStringList ClassMermaidExporter::stereotypeToMermaid(const QString& p_Stereotype)
{
    // There may be several ones: <<a>> <<b>>
    static const QRegularExpression s_Stereotype("<<([^<>]+)>>");

    QStringList l_Ret;
    QRegularExpressionMatchIterator l_Matches = s_Stereotype.globalMatch(p_Stereotype);
    while( l_Matches.hasNext() )
    {
        l_Ret.append("<<" + l_Matches.next().captured(1).simplified() + ">>");
    }
    const QString l_Text = QString(p_Stereotype).remove(QRegularExpression("[<>]")).simplified();
    if( l_Ret.isEmpty() && !l_Text.isEmpty() )
    {
        l_Ret.append("<<" + l_Text + ">>");
    }
    return l_Ret;
}
