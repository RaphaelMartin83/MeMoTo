#ifndef I_CONFIGURATIONCONTENTSTUB_H
#define I_CONFIGURATIONCONTENTSTUB_H

// Replaces Engine/I_ConfigurationContent.cpp, to be included once, from the test .cpp

#include <Engine/I_Configurable.h>
#include <Engine/I_ConfigurationContent.h>

#include <tests/stubs/CommonGraphics/ConfigWidgetStub.h>

// The object being configured, counts what the configuration asks for
class ConfigurableSpy: public I_Configurable
{
public:
    virtual void openConfiguration() {}
    virtual void applyConfiguration() { m_applyCount++; }
    virtual void closeConfiguration() { m_closeCount++; }

    unsigned int m_applyCount = 0U;
    unsigned int m_closeCount = 0U;
};

static I_Configurable* I_ConfigurationContent_listener = nullptr;

I_Configurable* I_ConfigurationContent::getListener() const
{
    return I_ConfigurationContent_listener;
}

#endif // I_CONFIGURATIONCONTENTSTUB_H
