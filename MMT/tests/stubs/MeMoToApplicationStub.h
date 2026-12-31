#ifndef MEMOTOAPPLICATIONSTUB_H
#define MEMOTOAPPLICATIONSTUB_H

// Replaces MeMoToApplication.cpp, to be included once, from the test .cpp

#include <MeMoToApplication.h>

QString MeMoToApplication::FileExtension()
{
    return QString(".memoto");
}

#endif // MEMOTOAPPLICATIONSTUB_H
