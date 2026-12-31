#ifndef ASSOCIATIONCONFIGURATION_H
#define ASSOCIATIONCONFIGURATION_H

#include <QComboBox>

#include <ConfigurationContexts/RelationConfiguration.h>

#include <Model/RelationStyle.h>

class AssociationConfiguration:
        public RelationConfiguration
{
    Q_OBJECT

public:
    AssociationConfiguration();

    void setStyle(const RelationStyle& p_Style);
    RelationStyle getStyle() const;

private:
    static QComboBox* createTipSelection();

    QComboBox* m_FromTipSelection;
    QComboBox* m_ToTipSelection;
    QCheckBox* m_DashedCheckBox;
};

#endif // ASSOCIATIONCONFIGURATION_H
