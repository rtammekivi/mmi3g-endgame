#ifndef CHBMEDIADRIVESLOGINFO_H
#define CHBMEDIADRIVESLOGINFO_H

#include <stdarg.h>

class CHBMediaDriveSLogInfo
{
public:
    enum EXMinorNumbers {
        eMinorDefault = 0
    };
    enum EXServerities {
        eShutdown = 0,
        eCritical = 1,
        eError = 2,
        eWarning = 3,
        eNotice = 4,
        eInfo = 5,
        eDebug1 = 6,
        eDebug2 = 7
    };

    static int printFWithoutPrefix(EXServerities severity, const char *format, ...);
    static int printF(EXMinorNumbers minor, EXServerities severity, const char *format, va_list args);
    static int printF(EXServerities severity, const char *format, ...);
    static int printFInfo(const char *format, ...);
    static int printFWarning(const char *format, ...);
    static int printFError(const char *format, ...);

    static EXMinorNumbers msMinorNumber;
};

#endif
