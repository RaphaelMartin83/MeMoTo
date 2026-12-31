#ifndef GENERALIZATIONCONFIGURATION_H
#define GENERALIZATIONCONFIGURATION_H

#include <ConfigurationContexts/RelationConfiguration.h>

class GeneralizationConfiguration:
        public RelationConfiguration
{
    Q_OBJECT

public:
    GeneralizationConfiguration();

    void setCurvedInfo(bool p_Curved);
    bool getCurvedInfo() const;

private:
    QCheckBox* m_CurvedCheckBox;
};

#endif // GENERALIZATIONCONFIGURATION_H
