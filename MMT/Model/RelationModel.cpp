#include "RelationModel.h"

// Only written if there is something, as most of the relations have none of them
static void insertText(const QString& p_Name, const QString& p_Text, QJsonObject& p_rJson)
{
    if( !p_Text.isEmpty() )
    {
        p_rJson.insert(p_Name, p_Text);
    }
}

QJsonObject RelationModel::toJson() const
{
    QJsonObject l_Ret = ConnectorModel::toJson();

    insertText("Text", m_Text, l_Ret);
    insertText("ConnectFromCardinality", m_FromCardinality, l_Ret);
    insertText("ConnectToCardinality", m_ToCardinality, l_Ret);

    return l_Ret;
}
void RelationModel::fromJson(const QJsonObject& p_Json)
{
    ConnectorModel::fromJson(p_Json);

    m_Text = p_Json["Text"].toString();
    m_FromCardinality = p_Json["ConnectFromCardinality"].toString();
    m_ToCardinality = p_Json["ConnectToCardinality"].toString();
}

QString RelationModel::getText() const
{
    return m_Text;
}
void RelationModel::setText(const QString& p_Text)
{
    m_Text = p_Text;
}
QString RelationModel::getDisplayedText() const
{
    return this->getText();
}
