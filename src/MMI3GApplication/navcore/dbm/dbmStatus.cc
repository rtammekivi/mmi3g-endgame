/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
#include "dbmData.h"
#include "dbmTrace.h"

extern short s_dbmStatus __asm__("d_09d22c10");
extern const char s_statusChanged[] __asm__("s_09896a84");

void clearDbmStatus(short flags)
{
    enterNav();
    short old = s_dbmStatus;
    s_dbmStatus &= ~flags;
    flags = s_dbmStatus;
    s_dbmData->m_status = flags;
    leaveNav();
    if (old != flags)
        dbmTrace(&traceDbm, s_statusChanged, old, flags);
}

void setDbmStatus(short flags)
{
    enterNav();
    short old = s_dbmStatus;
    s_dbmStatus |= flags;
    flags = s_dbmStatus;
    s_dbmData->m_status = flags;
    leaveNav();
    if (old != flags)
        dbmTrace(&traceDbm, s_statusChanged, old, flags);
}
