#include <QJsonArray>

#include "OwnershipModel.h"

QJsonObject OwnershipModel::toJson() const
{
    QJsonObject l_Ret = ConnectorModel::toJson();

    l_Ret.insert("AttributesNames", QJsonArray::fromStringList(m_AttributeNames));

    return l_Ret;
}
void OwnershipModel::fromJson(const QJsonObject& p_Json)
{
    ConnectorModel::fromJson(p_Json);

    m_AttributeNames.clear();
    for( const QJsonValue& i_attribute: p_Json["AttributesNames"].toArray() )
    {
        m_AttributeNames.append(i_attribute.toString());
    }
}
