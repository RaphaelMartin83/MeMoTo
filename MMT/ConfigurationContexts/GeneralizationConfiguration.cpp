#include "GeneralizationConfiguration.h"

GeneralizationConfiguration::GeneralizationConfiguration()
{
    m_CurvedCheckBox = new QCheckBox();

    this->addUnderRoute(new QLabel("Curved"), m_CurvedCheckBox);
}

void GeneralizationConfiguration::setCurvedInfo(bool p_Curved)
{
    m_CurvedCheckBox->setChecked(p_Curved);
}
bool GeneralizationConfiguration::getCurvedInfo() const
{
    return m_CurvedCheckBox->isChecked();
}
