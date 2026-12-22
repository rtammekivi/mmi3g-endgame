/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: memset=0x0804b7cc __udivsi3_i4=0x0804a33c __sdivsi3_i4=0x08048e3c */
#include "tmcData.h"
#include "tmcScoutJobs.h"

extern char s_usesRamps __asm__("d_0987498a");

const TmcEventInfo *eventInfo(unsigned code) __asm__("FUN_08255cac");

static __inline__ unsigned quantifierKind(const unsigned code)
{
    const TmcEventInfo *const info = eventInfo(code);
    return info ? info->m_group : 0;
}

void tmcFillScoutJob(int type, int handle, const TmcMessage *message, TmcScoutJob *job)
{
    unsigned i;
    if (!message)
        return;
    memset(job, 0, sizeof(*job));
    job->m_type = type;
    job->m_handle = handle;
    job->m_location = message->m_location;
    job->m_diversion = message->m_diversion;
    job->m_countryCode = message->m_countryCode;
    job->m_tableNumber = message->m_tableNumber;
    job->m_duration = message->m_duration;
    job->m_urgent = message->m_urgent;
    job->m_xUrgent = message->m_xUrgent;
    job->m_spoken = message->m_spoken;
    job->m_lastEvent = message->m_lastEvent;
    for (i = 0; i <= job->m_lastEvent; i++) {
        job->m_events[i].m_kind = quantifierKind(message->m_events[i].m_code);
        job->m_events[i].m_length = message->m_events[i].m_length;
        job->m_events[i].m_code = message->m_events[i].m_code;
        job->m_events[i].m_quantifier = message->m_events[i].m_quantifier;
    }
}

static __inline__ int isSet(const int value)
{
    return value != 0;
}

int tmcScoutChanged(int isSelected, int oldHandle, int handle, const TmcMessage *message, const TmcMessage *changed)
{
    if (changed && message) {
        if (message->m_xUrgent & isSet(isSelected)) {
            if (tmcAddScoutJob(TMC_SCOUT_REMOVE, oldHandle, message, 0) == 0)
                tmcAddScoutJob(TMC_SCOUT_ADD, handle, message, 0);
        }
    }
    return 0;
}

int tmcAddScoutValue(int argument)
{
    int result = 0;
    if (argument)
        result = tmcAddScoutJob(TMC_SCOUT_VALUE, 0, 0, argument);
    return result;
}

static __inline__ int contains(const unsigned mask, const unsigned classes)
{
    return mask & classes;
}

int tmcIsDelayClass(unsigned eventClass)
{
    if (eventClass <= 18) {
        const unsigned mask = 1 << eventClass;
        if (contains(mask, 0x7fefe))
            return 1;
        if (contains(mask, 0x100) && s_usesRamps)
            return 1;
    }
    return 0;
}

unsigned tmcPaceOfSpeed(unsigned speed)
{
    if (!speed)
        return 0;
    speed >>= 7;
    if (!speed)
        speed = 1;
    else if (speed > 100)
        return 0;
    return 102400 / speed;
}

int tmcClassSpeed(int eventClass)
{
    switch (eventClass) {
    case 1:
    case 9:
        return 90;
    case 2:
    case 10:
    case 16:
        return 60;
    case 3:
    case 11:
    case 17:
        return 40;
    case 4:
    case 12:
    case 18:
        return 10;
    case 8:
        if (s_usesRamps)
            return 50;
        return 0;
    default:
        return 0;
    }
}

int tmcClassPace(int eventClass)
{
    const int speed = tmcClassSpeed(eventClass);
    int pace = 0;
    if (speed)
        pace = 102400 / speed;
    return pace;
}

int tmcIsRampClass(int eventClass)
{
    switch (eventClass) {
    case 35:
    case 36:
    case 37:
    case 38:
    case 39:
        return 1;
    default:
        return 0;
    }
}
