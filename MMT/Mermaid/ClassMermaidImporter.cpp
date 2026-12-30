#include <Model/ClassModel.h>
#include <Model/ItemTypes.h>
#include <Model/OwnershipModel.h>

#include "ClassMermaidImporter.h"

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
    m_openedNamespaces = 0U;
}

bool ClassMermaidImporter::readLine(const QString& p_Line)
{
    static const QRegularExpression s_Namespace = expression("namespace\\s+.*\\{");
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
    if( s_Namespace.match(p_Line).hasMatch() )
    {
        // The classes are kept, but there is nothing to put them into
        m_openedNamespaces++;
        this->addRemark("ignored");
        return true;
    }
    if( ("}" == p_Line) && (0U != m_openedNamespaces) )
    {
        m_openedNamespaces--;
        return true;
    }
    if( this->readClass(p_Line) || this->readRelation(p_Line) )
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
        this->addRemark("has a stereotype, which is ignored");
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
        "(<\\||<|\\*|o)?(--|\\.\\.)(\\|>|>|\\*|o(?=[\\s\"]))?" +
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
    const QString l_LeftTip = l_Match.captured(4);
    const QString l_RightTip = l_Match.captured(6);
    const bool l_isDotted = (".." == l_Match.captured(5));
    Relation l_Relation{"", l_Left, l_Right, I_MermaidImporter::unescape(l_Match.captured(10)).simplified()};

    if( ("<|" == l_LeftTip) || ("|>" == l_RightTip) )
    {
        l_Relation.m_Type = l_isDotted ? ItemTypes::IMPLEMENTATION : ItemTypes::GENERALIZATION;
        if( "|>" != l_RightTip )
        {
            qSwap(l_Relation.m_From, l_Relation.m_To);
        }
        if( !l_Relation.m_Label.isEmpty() )
        {
            this->addRemark("has a text, which is ignored");
        }
    }
    else if( ("*" == l_LeftTip) || ("*" == l_RightTip) || ("o" == l_LeftTip) || ("o" == l_RightTip) )
    {
        // MeMoTo draws the tip on the side of the first item
        const bool l_isComposition = ("*" == l_LeftTip) || ("*" == l_RightTip);
        l_Relation.m_Type = l_isComposition ? ItemTypes::COMPOSITION : ItemTypes::AGGREGATION;
        if( (l_isComposition ? "*" : "o") != l_LeftTip )
        {
            qSwap(l_Relation.m_From, l_Relation.m_To);
        }
    }
    else if( l_LeftTip.isEmpty() && l_RightTip.isEmpty() && !l_isDotted && ("contains" == l_Relation.m_Label) &&
             this->putInto(l_Left, l_Right) )
    {
        return true;
    }
    else
    {
        l_Relation.m_Type = ItemTypes::AGGREGATION;
        if( ("<" == l_LeftTip) && l_RightTip.isEmpty() )
        {
            qSwap(l_Relation.m_From, l_Relation.m_To);
        }
        this->addRemark("imported as an aggregation");
    }

    if( !l_Match.captured(3).isEmpty() || !l_Match.captured(7).isEmpty() )
    {
        this->addRemark("has cardinalities, which are ignored");
    }
    m_Relations.append(l_Relation);

    return true;
}

void ClassMermaidImporter::readMember(const QString& p_Class, const QString& p_Member)
{
    static const QRegularExpression s_Method("^([^()]*\\(.*\\))([*$]?)\\s*(.*?)([*$]?)$");
    static const QRegularExpression s_NotReturned("^(const|=|override|final|noexcept|volatile|&|:)");

    QString l_Member = p_Member.trimmed();
    if( l_Member.startsWith("<<") && l_Member.endsWith(">>") )
    {
        this->addRemark("is a stereotype, which is ignored");
        return;
    }

    // It would be taken for a template
    QString l_Visibility;
    if( !l_Member.isEmpty() && QString("+-#~").contains(l_Member[0]) && !l_Member.contains(QRegularExpression("^#\\w+;")) )
    {
        l_Visibility = l_Member[0];
        l_Member = l_Member.mid(1).trimmed();
    }

    QString l_Classifier;
    const QRegularExpressionMatch l_Method = s_Method.match(l_Member);
    if( l_Method.hasMatch() )
    {
        l_Classifier = l_Method.captured(2) + l_Method.captured(4);
        l_Member = l_Method.captured(1);
        const QString l_Returned = l_Method.captured(3);
        if( !l_Returned.isEmpty() )
        {
            l_Member += (s_NotReturned.match(l_Returned).hasMatch() ? " " : " : ") + l_Returned;
        }
    }
    else if( l_Member.endsWith('$') || l_Member.endsWith('*') )
    {
        l_Classifier = l_Member.last(1);
        l_Member.chop(1);
    }

    l_Member = I_MermaidImporter::unescape(ClassMermaidImporter::readTemplate(l_Member)).simplified();
    if( l_Classifier.contains('*') )
    {
        l_Member.prepend("abstract ");
    }
    if( l_Classifier.contains('$') )
    {
        l_Member.prepend("static ");
    }
    l_Member.prepend(l_Visibility);

    ClassModel& l_rClass = *m_Classes[p_Class];
    (l_Method.hasMatch() ? l_rClass.m_Methods : l_rClass.m_Attributes).append(l_Member);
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
        m_Classes[l_Ret]->m_Name = ClassMermaidImporter::readTemplate(l_Name);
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

QString ClassMermaidImporter::readTemplate(const QString& p_Text)
{
    QString l_Ret;
    unsigned int l_depth = 0U;
    for( qsizetype i_char = 0; i_char < p_Text.size(); i_char++ )
    {
        const bool l_isFollowed = (i_char + 1 < p_Text.size()) &&
                                  (p_Text[i_char + 1].isLetterOrNumber() || ('_' == p_Text[i_char + 1]));
        if( '~' != p_Text[i_char] )
        {
            l_Ret += p_Text[i_char];
        }
        else if( l_isFollowed && p_Text.mid(i_char + 1).contains('~') )
        {
            l_Ret += '<';
            l_depth++;
        }
        else if( 0U != l_depth )
        {
            l_Ret += '>';
            l_depth--;
        }
        else
        {
            l_Ret += '~';
        }
    }
    return l_Ret;
}

void ClassMermaidImporter::build(DiagramModel& p_rModel)
{
    for( const QString& i_identifier: m_Identifiers )
    {
        const std::shared_ptr<ClassModel> l_Class = m_Classes[i_identifier];
        l_Class->m_Color = this->getColor(i_identifier);

        const QString l_Container = m_Containers.value(i_identifier);
        DiagramModel& l_rModel = l_Container.isEmpty() ? p_rModel : m_Classes[l_Container]->m_Contained;
        l_rModel.add(ItemTypes::CLASS, l_Class);
    }

    for( const Relation& i_relation: m_Relations )
    {
        const std::shared_ptr<ConnectorModel> l_Connector =
            std::dynamic_pointer_cast<ConnectorModel>(DiagramModel::createItem(i_relation.m_Type));
        l_Connector->m_From.m_ItemType = ConnectableTypes::CLASS;
        l_Connector->m_From.m_ItemID = m_Classes[i_relation.m_From]->m_ID;
        l_Connector->m_To.m_ItemType = ConnectableTypes::CLASS;
        l_Connector->m_To.m_ItemID = m_Classes[i_relation.m_To]->m_ID;

        OwnershipModel* l_Ownership = dynamic_cast<OwnershipModel*>(l_Connector.get());
        if( (nullptr != l_Ownership) && !i_relation.m_Label.isEmpty() )
        {
            l_Ownership->m_AttributeNames = i_relation.m_Label.split(", ");
        }
        p_rModel.add(i_relation.m_Type, l_Connector);
    }
}
