#include <Model/ClassModel.h>
#include <Model/ConnectorModel.h>
#include <Model/ItemTypes.h>
#include <Model/OwnershipModel.h>

#include "ClassMermaidExporter.h"

QString ClassMermaidExporter::getHeader() const
{
    return "classDiagram";
}

void ClassMermaidExporter::write(const DiagramModel& p_Model)
{
    m_Contained.clear();

    this->writeClasses(p_Model, "");
    for( const QString& i_contained: m_Contained )
    {
        this->addLine(i_contained);
    }

    this->writeConnectors(p_Model, ItemTypes::GENERALIZATION, "--|>");
    this->writeConnectors(p_Model, ItemTypes::IMPLEMENTATION, "..|>");
    // The tip is on the side of the first item, as MeMoTo draws it
    this->writeConnectors(p_Model, ItemTypes::AGGREGATION, "o--");
    this->writeConnectors(p_Model, ItemTypes::COMPOSITION, "*--");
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
    const QString l_Identifier = this->createIdentifier(p_Class.m_ID, p_Class.m_Name, "Class");

    QString l_Line = "class " + l_Identifier;
    if( (l_Identifier != p_Class.m_Name) && !p_Class.m_Name.trimmed().isEmpty() )
    {
        l_Line += "[" + I_MermaidExporter::quote(QStringList(p_Class.m_Name)) + "]";
    }

    QStringList l_Members;
    if( !p_Class.m_isContentToHide )
    {
        for( const QString& i_attribute: p_Class.m_Attributes )
        {
            l_Members.append(ClassMermaidExporter::memberToMermaid(i_attribute, false));
        }
        for( const QString& i_method: p_Class.m_Methods )
        {
            l_Members.append(ClassMermaidExporter::memberToMermaid(i_method, true));
        }
        l_Members.removeAll("");
    }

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

    this->addStyle(l_Identifier, p_Class.m_Color);
    if( !p_Container.isEmpty() )
    {
        m_Contained.append(p_Container + " -- " + l_Identifier + " : contains");
    }

    this->writeClasses(p_Class.m_Contained, l_Identifier);
}

void ClassMermaidExporter::writeConnectors(const DiagramModel& p_Model, const QString& p_Type, const QString& p_Arrow)
{
    for( const DiagramModel::Item& i_item: p_Model.getItems(p_Type) )
    {
        const ConnectorModel* l_Connector = dynamic_cast<const ConnectorModel*>(i_item.get());
        if( nullptr == l_Connector )
        {
            continue;
        }

        const QString l_From = this->getIdentifier(l_Connector->m_From.m_ItemID);
        const QString l_To = this->getIdentifier(l_Connector->m_To.m_ItemID);
        if( l_From.isEmpty() || l_To.isEmpty() )
        {
            // It can't exist without both of its ends
            continue;
        }

        QString l_Line = l_From + " " + p_Arrow + " " + l_To;
        const OwnershipModel* l_Ownership = dynamic_cast<const OwnershipModel*>(l_Connector);
        if( nullptr != l_Ownership )
        {
            const QString l_Label = I_MermaidExporter::escape(l_Ownership->m_AttributeNames.join(", "));
            if( !l_Label.isEmpty() )
            {
                l_Line += " : " + l_Label;
            }
        }
        this->addLine(l_Line);
    }
}

QString ClassMermaidExporter::memberToMermaid(const QString& p_Member, bool p_isMethod)
{
    QString l_Member = p_Member.simplified();
    if( l_Member.isEmpty() )
    {
        return "";
    }

    // Mermaid understands the visibilities
    QString l_Visibility;
    if( QString("+-#~").contains(l_Member[0]) )
    {
        l_Visibility = l_Member[0];
        l_Member.remove(0, 1);
    }

    // What has parenthesis is a method for mermaid
    if( !p_isMethod )
    {
        QString l_Attribute = I_MermaidExporter::escape(l_Member);
        return l_Visibility + l_Attribute.replace('(', "#40;").replace(')', "#41;");
    }
    const qsizetype l_end = l_Member.lastIndexOf(')');
    if( (-1 == l_end) || !l_Member.left(l_end).contains('(') )
    {
        return l_Visibility + I_MermaidExporter::escape(l_Member) + "()";
    }

    // Mermaid adds the colon before the returned type by itself
    QString l_Returned = l_Member.mid(l_end + 1).trimmed();
    if( l_Returned.startsWith(':') )
    {
        l_Returned = l_Returned.mid(1).trimmed();
    }
    l_Member.truncate(l_end + 1);

    return (l_Visibility + I_MermaidExporter::escape(l_Member) + " " + I_MermaidExporter::escape(l_Returned)).trimmed();
}
