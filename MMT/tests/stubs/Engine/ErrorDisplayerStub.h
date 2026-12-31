#ifndef ERRORDISPLAYERSTUB_H
#define ERRORDISPLAYERSTUB_H

// Replaces Engine/ErrorDisplayer.cpp, to be included once, from the test .cpp

#include <Engine/ErrorDisplayer.h>

static unsigned int ErrorDisplayer_count = 0U;
static QString ErrorDisplayer_lastTitle;
static QString ErrorDisplayer_lastText;

void ErrorDisplayer::displayError(const QString& p_ErrorTitle, const QString& p_ErrorText)
{
    ErrorDisplayer_count++;
    ErrorDisplayer_lastTitle = p_ErrorTitle;
    ErrorDisplayer_lastText = p_ErrorText;
}

#endif // ERRORDISPLAYERSTUB_H
