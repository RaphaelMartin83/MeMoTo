#include "AssociationConfiguration.h"

AssociationConfiguration::AssociationConfiguration()
{
    m_FromTipSelection = AssociationConfiguration::createTipSelection();
    m_ToTipSelection = AssociationConfiguration::createTipSelection();
    m_DashedCheckBox = new QCheckBox();

    this->addUnderRoute(new QLabel("Origin tip:"), m_FromTipSelection);
    this->addUnderRoute(new QLabel("Destination tip:"), m_ToTipSelection);
    this->addUnderRoute(new QLabel("Dashed:"), m_DashedCheckBox);
}

QComboBox* AssociationConfiguration::createTipSelection()
{
    QComboBox* l_Ret = new QComboBox();
    l_Ret->addItem("None", eRelationTip_None);
    l_Ret->addItem("Arrow", eRelationTip_Arrow);
    l_Ret->addItem("Triangle", eRelationTip_Triangle);
    l_Ret->addItem("Filled diamond", eRelationTip_FilledDiamond);
    l_Ret->addItem("Empty diamond", eRelationTip_EmptyDiamond);
    l_Ret->addItem("Circle", eRelationTip_Circle);
    return l_Ret;
}

void AssociationConfiguration::setStyle(const RelationStyle& p_Style)
{
    m_FromTipSelection->setCurrentIndex(m_FromTipSelection->findData(p_Style.m_FromTip));
    m_ToTipSelection->setCurrentIndex(m_ToTipSelection->findData(p_Style.m_ToTip));
    m_DashedCheckBox->setChecked(p_Style.m_isDashed);
}
RelationStyle AssociationConfiguration::getStyle() const
{
    RelationStyle l_Ret;
    l_Ret.m_FromTip = static_cast<eRelationTip>(m_FromTipSelection->currentData().toInt());
    l_Ret.m_ToTip = static_cast<eRelationTip>(m_ToTipSelection->currentData().toInt());
    l_Ret.m_isDashed = m_DashedCheckBox->isChecked();
    return l_Ret;
}
