#ifndef CONFIGWIDGETSTUB_H
#define CONFIGWIDGETSTUB_H

// Replaces CommonGraphics/ConfigWidget.cpp, to be included once, from the test .cpp

#include <CommonGraphics/ConfigWidget.h>

static I_ConfigurationContent* ConfigWidget_lastOpened = nullptr;
static unsigned int ConfigWidget_closeCount = 0U;

void ConfigWidget::open(I_ConfigurationContent* p_Widget)
{
    ConfigWidget_lastOpened = p_Widget;
}
void ConfigWidget::close()
{
    ConfigWidget_closeCount++;
}

#endif // CONFIGWIDGETSTUB_H
