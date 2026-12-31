#include "I_ClassGraphicsItem.h"
#include <Engine/MeMoToThemeDefinition.h>

static const unsigned short CLASS_TEXT_LABELS_HEIGHT = 15U;

I_ClassGraphicsItem::I_ClassGraphicsItem(const QPoint& p_Pos, const QString& p_Name,
                            unsigned short p_Width,
                            unsigned short p_Height,
                            ClassModel* p_Model):
    I_SquarishGraphicsItem(p_Pos, p_Name, p_Width, p_Height, (nullptr != p_Model) ? p_Model : new ClassModel())
  , m_Model(this->getModelAs<ClassModel>())
{
    m_ClassContentToDisplay = new QGraphicsTextItem();
    this->addToGroup(m_ClassContentToDisplay);

    I_ClassGraphicsItem::refreshDisplay();
}

I_ClassGraphicsItem::I_ClassGraphicsItem(const QJsonObject& p_Json, ClassModel* p_Model):
    I_SquarishGraphicsItem(p_Json, (nullptr != p_Model) ? p_Model : new ClassModel())
  , m_Model(this->getModelAs<ClassModel>())
{
    m_ClassContentToDisplay = new QGraphicsTextItem();
    this->addToGroup(m_ClassContentToDisplay);

    I_ClassGraphicsItem::refreshDisplay();
}

I_ClassGraphicsItem::~I_ClassGraphicsItem()
{

}

void I_ClassGraphicsItem::refreshDisplay()
{
    I_SquarishGraphicsItem::refreshDisplay();

    this->refreshText();
    m_ClassContentToDisplay->setPos(this->getPos().x() - this->getWidth()/2 + 10U,
                                      this->getPos().y() - this->getHeight()/2 + CLASS_TEXT_LABELS_HEIGHT*2);
    m_ClassContentToDisplay->setDefaultTextColor(TEXT_GRAPHICS_COLOR);
    this->setZValue(getDepthFromPlan(this->getPlan()));
}

void I_ClassGraphicsItem::setMethodsList(const QList<QString>& p_Methods)
{
    m_Model->m_Methods = p_Methods;

    this->refreshText();
}
const QList<QString>& I_ClassGraphicsItem::getMethodsList()
{
    return m_Model->m_Methods;
}
void I_ClassGraphicsItem::setAttributesList(const QList<QString>& p_Attributes)
{
    m_Model->m_Attributes = p_Attributes;

    this->refreshText();
}
const QList<QString>& I_ClassGraphicsItem::getAttributesList()
{
    return m_Model->m_Attributes;
}

void I_ClassGraphicsItem::setStereotype(const QString& p_Stereotype)
{
    m_Model->m_Stereotype = p_Stereotype;

    this->refreshText();
}
const QString& I_ClassGraphicsItem::getStereotype() const
{
    return m_Model->m_Stereotype;
}

bool I_ClassGraphicsItem::isContentToHide() const
{
    return m_Model->m_isContentToHide;
}
void I_ClassGraphicsItem::setContentToHide(bool p_isContentToHide)
{
    m_Model->m_isContentToHide = p_isContentToHide;
}

QStringList I_ClassGraphicsItem::getSearchFields() const
{
    QStringList l_Ret;

    l_Ret.append("Name");
    l_Ret.append("Attributes");
    l_Ret.append("Methods");
    l_Ret.append("Stereotype");

    return l_Ret;
}
QString I_ClassGraphicsItem::getDataFromField(const QString& p_FieldName) const
{
    QString l_Ret;

    if ( "Name" == p_FieldName )
    {
        l_Ret = this->getName();
    }
    else if( "Attributes" == p_FieldName )
    {
        for( unsigned short i_attributes = 0U; i_attributes < m_Model->m_Attributes.count(); i_attributes++ )
        {
            l_Ret += m_Model->m_Attributes[i_attributes] + ';';
        }
    }
    else if( "Methods" == p_FieldName )
    {
        for( unsigned short i_methods = 0U; i_methods < m_Model->m_Methods.count(); i_methods++ )
        {
            l_Ret += m_Model->m_Methods[i_methods] + ';';
        }
    }
    else if( "Stereotype" == p_FieldName )
    {
        l_Ret = this->getStereotype();
    }

    return l_Ret;
}

void I_ClassGraphicsItem::fromJson(const QJsonObject& p_Json)
{
    I_SquarishGraphicsItem::fromJson(p_Json);

    this->refreshDisplay();
}

void I_ClassGraphicsItem::refreshText()
{
    // If to hide then nothing else to display
    if( this->isContentToHide() )
    {
        m_ClassContentToDisplay->setPlainText(m_Model->m_Stereotype);
        return;
    }

    QString l_fullText;
    if( !m_Model->m_Stereotype.isEmpty() )
    {
        l_fullText = m_Model->m_Stereotype + "\n";
    }

    if( m_Model->m_Methods.count() > 0U )
    {
        l_fullText = l_fullText + "Methods:\n";
    }

    for(unsigned short i_methods = 0U; i_methods < m_Model->m_Methods.count(); i_methods++ )
    {
        l_fullText = l_fullText + m_Model->m_Methods[i_methods] + "\n";
    }

    if( (m_Model->m_Methods.count() != 0) && (m_Model->m_Attributes.count() != 0) )
    {
        l_fullText = l_fullText + "\n\n";
    }

    if( m_Model->m_Attributes.count() > 0U )
    {
        l_fullText = l_fullText + "Attributes:\n";
    }

    for( unsigned short i_attributes = 0U; i_attributes < m_Model->m_Attributes.count(); i_attributes++ )
    {
        l_fullText = l_fullText + m_Model->m_Attributes[i_attributes] + "\n";
    }

    m_ClassContentToDisplay->setPlainText(l_fullText);
}
