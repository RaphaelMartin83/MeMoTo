#include <QJsonArray>

#include "ClassModel.h"

QJsonObject ClassModel::toJson() const
{
    QJsonObject l_Ret = BoxModel::toJson();

    l_Ret.insert("Methods", QJsonArray::fromStringList(m_Methods));
    l_Ret.insert("Attributes", QJsonArray::fromStringList(m_Attributes));
    l_Ret.insert("HideContent", m_isContentToHide?"true":"false");
    if( !m_Stereotype.isEmpty() )
    {
        l_Ret.insert("Stereotype", m_Stereotype);
    }

    return l_Ret;
}
void ClassModel::fromJson(const QJsonObject& p_Json)
{
    BoxModel::fromJson(p_Json);

    m_Methods.clear();
    for( const QJsonValue& i_method: p_Json["Methods"].toArray() )
    {
        m_Methods.append(i_method.toString());
    }

    m_Attributes.clear();
    for( const QJsonValue& i_attribute: p_Json["Attributes"].toArray() )
    {
        m_Attributes.append(i_attribute.toString());
    }

    m_isContentToHide = ("true" == p_Json["HideContent"].toString().toLower());
    m_Stereotype = p_Json["Stereotype"].toString();
}
