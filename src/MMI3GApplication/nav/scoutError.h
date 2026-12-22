#ifndef SCOUTERROR_H
#define SCOUTERROR_H

#include "CNavTrace.h"

const char *getScoutErrorText(int code) __asm__("FUN_0823908c");

#define SCOUT_ERROR(format, code, line) navTrace(scoutErrorTrace, format, code, line, getScoutErrorText(code))

#endif
