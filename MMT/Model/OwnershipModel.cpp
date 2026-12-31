#include <QJsonArray>

#include "OwnershipModel.h"

static const char* s_Separator = ", ";

QJsonObject OwnershipModel::toJson() const
{
    QJsonObject l_Ret = RelationModel::toJson();

    l_Ret.insert("AttributesNames", QJsonArray::fromStringList(m_AttributeNames));

    return l_Ret;
}
void OwnershipModel::fromJson(const QJsonObject& p_Json)
{
    RelationModel::fromJson(p_Json);

    m_AttributeNames.clear();
    for( const QJsonValue& i_attribute: p_Json["AttributesNames"].toArray() )
    {
        m_AttributeNames.append(i_attribute.toString());
    }
}

QString OwnershipModel::getText() const
{
    return m_AttributeNames.join(s_Separator);
}
void OwnershipModel::setText(const QString& p_Text)
{
    m_AttributeNames = p_Text.isEmpty() ? QStringList() : p_Text.split(s_Separator);
}
QString OwnershipModel::getDisplayedText() const
{
    return (m_AttributeNames.count() > 1) ? (m_AttributeNames.first() + s_Separator + "...") : this->getText();
}
