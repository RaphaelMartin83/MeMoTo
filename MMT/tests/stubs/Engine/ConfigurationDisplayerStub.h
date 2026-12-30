#ifndef CONFIGURATIONDISPLAYERSTUB_H
#define CONFIGURATIONDISPLAYERSTUB_H

// Registers itself as the displayer of the configurations, remembers what is asked

#include <Engine/I_ConfigurationDisplayer.h>

class ConfigurationDisplayerStub: public I_ConfigurationDisplayer
{
public:
    ConfigurationDisplayerStub() { I_ConfigurationDisplayer::registerDisplayer(this); }
    ~ConfigurationDisplayerStub() { I_ConfigurationDisplayer::registerDisplayer(nullptr); }

    virtual void openContent(I_ConfigurationContent* p_Content) { m_LastOpened = p_Content; }
    virtual void closeContent() { m_closeCount++; }

    I_ConfigurationContent* m_LastOpened = nullptr;
    unsigned int m_closeCount = 0U;
};

#endif // CONFIGURATIONDISPLAYERSTUB_H
