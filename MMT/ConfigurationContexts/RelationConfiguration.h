#ifndef RELATIONCONFIGURATION_H
#define RELATIONCONFIGURATION_H

#include <CommonGraphics/ConfigLineEdit.h>

#include <ConfigurationContexts/RouteConfiguration.h>

#include <Engine/I_ConfigLineEditListener.h>

// The form of a relation between classes which only has a text and cardinalities.
// Is also the base of the forms of the other relations.
class RelationConfiguration:
        public RouteConfiguration,
        public I_ConfigLineEditListener
{
    Q_OBJECT

public:
    // p_hasText: false when the text is given by something else in the form
    RelationConfiguration(bool p_hasText = true, bool p_isBottomFilled = true);

    QString getText() const;
    void setText(const QString& p_Text);
    QString getFromCardinality() const;
    QString getToCardinality() const;
    void setCardinalities(const QString& p_From, const QString& p_To);

    // I_ConfigLineEditListener
    void enterPressed();
    void escapePressed();

private:
    ConfigLineEdit* m_TextEdit;
    ConfigLineEdit* m_FromCardinalityEdit;
    ConfigLineEdit* m_ToCardinalityEdit;
};

#endif // RELATIONCONFIGURATION_H
