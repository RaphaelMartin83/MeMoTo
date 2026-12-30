#ifndef CONFIGLINEEDITSTUB_H
#define CONFIGLINEEDITSTUB_H

// Replaces CommonGraphics/ConfigLineEdit.cpp, to be included once, from the test .cpp

#include <CommonGraphics/ConfigLineEdit.h>

ConfigLineEdit::ConfigLineEdit(I_ConfigLineEditListener* p_Listener):
    m_Listener(p_Listener)
{
}
void ConfigLineEdit::keyPressEvent(QKeyEvent* p_Event)
{
    QLineEdit::keyPressEvent(p_Event);
}

#endif // CONFIGLINEEDITSTUB_H
