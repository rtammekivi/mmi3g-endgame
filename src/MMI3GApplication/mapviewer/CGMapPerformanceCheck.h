#ifndef CGMAPPERFORMANCECHECK_H
#define CGMAPPERFORMANCECHECK_H

#include "CGStoppedTimeInfo.h"

class CGMapPerformanceCheck {
public:
    CGStoppedTimeInfo *start(const char *name, const char *file, const char *test, int line, int isAnyThread)
        __asm__("FUN_0935b62c");
    CGStoppedTimeInfo *find(const char *name) const __asm__("FUN_0935b478");
    void clear() __asm__("FUN_0935b584");

private:
    CGStoppedTimeInfo *find(const CGStoppedTimeInfo &info) const __asm__("FUN_0935b5e8");

    CGStoppedTimeInfo *m_first;
    CGStoppedTimeInfo *m_last;
    int m_8;
};

#endif
