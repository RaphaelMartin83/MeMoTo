#ifndef CONFIGLISTSTUB_H
#define CONFIGLISTSTUB_H

// Replaces CommonGraphics/ConfigList.cpp, to be included once, from the test .cpp

#include <CommonGraphics/ConfigList.h>

ConfigList::ConfigList(I_ConfigLineEditListener* p_Listener):
    m_Listener(p_Listener)
{
}
void ConfigList::keyPressEvent(QKeyEvent* p_Event)
{
    QListWidget::keyPressEvent(p_Event);
}

#endif // CONFIGLISTSTUB_H
