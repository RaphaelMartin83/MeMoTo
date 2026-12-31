#ifndef NAMESPACECONFIGURATION_H
#define NAMESPACECONFIGURATION_H

#include <QComboBox>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>

#include <CommonGraphics/ConfigLineEdit.h>

#include <Engine/I_ConfigLineEditListener.h>
#include <Engine/I_Configurable.h>
#include <Engine/I_ConfigurationContent.h>

class NamespaceConfiguration:
        public I_ConfigurationContent,
        public I_ConfigLineEditListener
{
    Q_OBJECT

public:
    NamespaceConfiguration();

    QString getName() const;
    void setName(const QString& p_Name);
    QColor getColor() const;
    void setColor(const QString& p_Color);

    // I_ConfigurationContent
    void setFocusOnFirstZone();

    // I_ConfigLineEditListener
    void enterPressed();
    void escapePressed();

public slots:
    void OKPressed();
    void CancelPressed();

private:
    ConfigLineEdit* m_NameEdit;
    QComboBox* m_ColorSelection;
};

#endif // NAMESPACECONFIGURATION_H
