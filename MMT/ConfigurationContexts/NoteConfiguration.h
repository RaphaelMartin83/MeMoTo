#ifndef NOTECONFIGURATION_H
#define NOTECONFIGURATION_H

#include <QGridLayout>
#include <QLabel>
#include <QPlainTextEdit>
#include <QPushButton>

#include <Engine/I_Configurable.h>
#include <Engine/I_ConfigurationContent.h>

class NoteConfiguration:
        public I_ConfigurationContent
{
    Q_OBJECT

public:
    NoteConfiguration();

    QString getText() const;
    void setText(const QString& p_Text);

    // I_ConfigurationContent
    void setFocusOnFirstZone();

public slots:
    void OKPressed();
    void CancelPressed();

private:
    QPlainTextEdit* m_TextEdit;
};

#endif // NOTECONFIGURATION_H
