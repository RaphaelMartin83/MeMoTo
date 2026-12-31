#include "ItemModel.h"

ItemModel::ItemModel():
    m_ID(QUuid::createUuid())
  , m_Position()
{
}

ItemModel::~ItemModel()
{
}

QJsonObject ItemModel::toJson() const
{
    QJsonObject l_Ret;

    l_Ret.insert("ID", m_ID.toString());
    l_Ret.insert("PositionX", m_Position.x());
    l_Ret.insert("PositionY", m_Position.y());
    if( !m_Mermaid.isEmpty() )
    {
        l_Ret.insert("Mermaid", m_Mermaid);
    }

    return l_Ret;
}
void ItemModel::fromJson(const QJsonObject& p_Json)
{
    m_ID = QUuid::fromString(p_Json["ID"].toString());
    m_Position = QPoint(p_Json["PositionX"].toInt(), p_Json["PositionY"].toInt());
    m_Mermaid = p_Json["Mermaid"].toObject();
}
