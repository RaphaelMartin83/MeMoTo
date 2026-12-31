#ifndef INSTANCELAUNCHERSTUB_H
#define INSTANCELAUNCHERSTUB_H

// Replaces Engine/InstanceLauncher.cpp, to be included once, from the test .cpp
// Mandatory as soon as execute may be called: the real one would start the test executable again, endlessly

#include <Engine/InstanceLauncher.h>

static unsigned int InstanceLauncher_count = 0U;
static QStringList InstanceLauncher_lastArguments;

InstanceLauncher::InstanceLauncher()
{
}
InstanceLauncher& InstanceLauncher::getInstance()
{
    static InstanceLauncher ls_Instance;
    return ls_Instance;
}
void InstanceLauncher::execute(QStringList p_Arguments)
{
    InstanceLauncher_count++;
    InstanceLauncher_lastArguments = p_Arguments;
}

#endif // INSTANCELAUNCHERSTUB_H
