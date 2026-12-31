#include "RelationConfiguration.h"

RelationConfiguration::RelationConfiguration(bool p_hasText, bool p_isBottomFilled):
    RouteConfiguration(p_isBottomFilled)
  , m_TextEdit(nullptr)
{
    if( p_hasText )
    {
        m_TextEdit = new ConfigLineEdit(this);
        this->addUnderRoute(new QLabel("Text:"), m_TextEdit);
    }

    m_FromCardinalityEdit = new ConfigLineEdit(this);
    m_ToCardinalityEdit = new ConfigLineEdit(this);
    this->addUnderRoute(new QLabel("Origin cardinality:"), m_FromCardinalityEdit);
    this->addUnderRoute(new QLabel("Destination cardinality:"), m_ToCardinalityEdit);
}

QString RelationConfiguration::getText() const
{
    return (nullptr != m_TextEdit) ? m_TextEdit->text() : "";
}
void RelationConfiguration::setText(const QString& p_Text)
{
    if( nullptr != m_TextEdit )
    {
        m_TextEdit->setText(p_Text);
    }
}
QString RelationConfiguration::getFromCardinality() const
{
    return m_FromCardinalityEdit->text();
}
QString RelationConfiguration::getToCardinality() const
{
    return m_ToCardinalityEdit->text();
}
void RelationConfiguration::setCardinalities(const QString& p_From, const QString& p_To)
{
    m_FromCardinalityEdit->setText(p_From);
    m_ToCardinalityEdit->setText(p_To);
}

// I_ConfigLineEditListener
void RelationConfiguration::enterPressed()
{
    this->OKPressed();
}
void RelationConfiguration::escapePressed()
{
    this->CancelPressed();
}
