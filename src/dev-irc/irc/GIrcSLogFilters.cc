/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-builtin -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-irc/hb */
/* asmtree-syms: _ZN15CGIrcRingBufferI9E0804801cE3addEPKS0_=0x08047b44 _ZN8CGIrcLogI9E0804801cE3addERKS0_=0x08047bec _ZN9E0804801caSERKS_=0x08062ec8 _ZN15CGIrcRingBufferI9E08046e1cE3addEPKS0_=0x08047364 _ZN8CGIrcLogI9E08046e1cE3addERKS0_=0x08047410 _ZN9E08046e1caSERKS_=0x08062d30 _ZN15CGIrcRingBufferI9E08046eb0E3addEPKS0_=0x0804782c _ZN8CGIrcLogI9E08046eb0E3addERKS0_=0x080478d4 _ZN9E08046eb0aSERKS_=0x08062640 _ZN15CGIrcRingBufferI9E08046e78E3addEPKS0_=0x0804744c _ZN8CGIrcLogI9E08046e78E3addERKS0_=0x080474f8 _ZN9E08046e78aSERKS_=0x08063cc0 _ZN23CGIrcSLogWatchDogFilterC1EP12CGIrcLogBaseiiii=0x08046fc8 _ZN24CGIrcSLogExceptionFilterC1EP12CGIrcLogBaseiiii=0x08047004 _ZN22CGIrcSLogGenericFilterC1EP12CGIrcLogBaseiiii=0x08047040 _ZN23CGIrcSLogWatchDogFilter6handleEPKii=0x08047534 _ZN24CGIrcSLogExceptionFilter6handleEPKii=0x08047910 _ZN22CGIrcSLogGenericFilter6handleEPKii=0x08047c28 _ZN9CHBStringC1EPKc=0x08068150 _ZN9CHBStringD1Ev=0x08067e04 _ZN17CGIrcFileIOStreamC1Ev=0x080466b0 _ZN17CGIrcFileIOStreamD1Ev=0x080466d8 _Znwj=0x0806a470 _Znaj=0x0806a498 _ZN15E08046e1cFieldsC1Ev=0x08046e1c _ZN15E08046e1cFieldsD1Ev=0x08046e3c _ZN15E08046e78FieldsC1Ev=0x08046e78 _ZN15E08046e78FieldsD1Ev=0x08046e90 _ZN15E08046eb0FieldsC1Ev=0x08046eb0 _ZN15E08046eb0FieldsD1Ev=0x08046ed0 _ZN15E08046f00FieldsC1Ev=0x08046f00 _ZN15E08046f00FieldsD1Ev=0x08046f20 */
#include <stdio.h>
#include <string.h>

extern const char ircSourceFile[] __asm__("s_0806fa0c");

#include "GIrcLogEntries.h"
#include "GIrcLogEntryFields.h"
#include "GIrcSLogFilters.h"
#include "GIrcTypes.h"
#include "irc.h"

extern CGIrcSLogFilterBase **slogFilters __asm__("d_08074c04");
extern CHBMutex triggerMutex __asm__("d_080761ec");
extern unsigned char highestTrigger __asm__("d_08074d2a");
extern int backupDisabled __asm__("d_08074d40");
extern struct {
    char m_0[56];
    int backupOnException;
    int backupOnWatchDog;
} ircSettings __asm__("d_08074ce0");
int ircCopyLogFiles(int type, int from, int to) __asm__("FUN_08048c70");
extern int slogFilterCount __asm__("d_08074c08");

CGIrcSLogFilterBase *ircFindSlogFilter(int major, int minor, int severity)
{
    if (slogFilters) {
        for (int i = 0; i < slogFilterCount; i++) {
            if (slogFilters[i] && slogFilters[i]->accepts(major, minor, severity))
                return slogFilters[i];
        }
    }
    return 0;
}

CGIrcSLogFilterBase *createFilter(const CHBString &line) __asm__("FUN_0804707c");
CGIrcSLogFilterBase *createFilter(const CHBString &line)
{
    CGIrcLogBase *log = 0;
    char fileName[100];
    int minor;
    int minSeverity;
    int maxSeverity;
    int major;
    CGIrcSLogFilterBase *filter = 0;
    minor = major = maxSeverity = minSeverity = 0;
    fileName[0] = 0;
    sscanf(line.c_str(), "%s %d %d %d - %d\n", fileName, &major, &minor, &minSeverity, &maxSeverity);
    if (ircTraceLevel > 3)
        ircTrace("Create slog filter for %s, %d, %d, %d - %d\n", fileName, major, minor, minSeverity, maxSeverity);
    log = ircLogByFileName(CHBString(fileName));
    if (log) {
        switch (log->id()) {
        case 1027:
            filter = new CGIrcSLogWatchDogFilter(log, major, minor, minSeverity, maxSeverity);
            break;
        case 1026:
            filter = new CGIrcSLogExceptionFilter(log, major, minor, minSeverity, maxSeverity);
            break;
        case -3:
            filter = new CGIrcSLogGenericFilter(log, major, minor, minSeverity, maxSeverity);
            break;
        default:
            if (ircTraceLevel > 0)
                ircError("No slog filter for log type %d available. Please check config.\n", log->id());
        }
    } else if (ircTraceLevel > 0)
        ircError("No log '%s' found. Please check config.\n", fileName);
    return filter;
}

int ircSetupSlogFilters(CGIrcConfig *config)
{
    if (config) {
        slogFilterCount = config->value("FilterCount", 0);
        if (slogFilterCount > 0) {
            CHBString name;
            CHBString line;
            CGIrcFileIOStream file;
            slogFilters = new CGIrcSLogFilterBase *[slogFilterCount];
            for (int i = 0; i < slogFilterCount; i++) {
                slogFilters[i] = 0;
                name.format("Filter%d", i);
                line = config->value(name, CHBString(""));
                if (line.length() != 0)
                    slogFilters[i] = createFilter(line);
                else
                    config->missing(name.c_str());
            }
            return 1;
        }
    }
    return 0;
}

template int CGIrcRingBuffer<E08046e1c>::add(const E08046e1c *e);
template int CGIrcLog<E08046e1c>::add(const E08046e1c &e);
template int CGIrcRingBuffer<E08046e78>::add(const E08046e78 *e);
template int CGIrcLog<E08046e78>::add(const E08046e78 &e);

int CGIrcSLogWatchDogFilter::handle(const int *event, int)
{
    int result = 0;
    E08046e1cFields e;
    char text[300];
    int pid;
    int tid;
    int watcherPid;
    int watcherTid;
    e.m_time = ircSlogTime();
    e.m_source = ircSource;
    if (ircTraceLevel > 8)
        ircTrace((const char *)event);
    text[0] = 0;
    if (ircTraceLevel > 7)
        ircTrace("SGIrcSLogWatchDogFilter Highest_Trigger: %d\n");
    int count = sscanf((const char *)event, "pid %d: thread %d (%s) exceeded watchdog time", &pid, &tid, text);
    if (count == 3) {
        int length = strlen(text);
        if (length > 0)
            text[length - 1] = 0;
        e.m_16 = text;
        e.m_12.format("error tid %d", tid);
    } else {
        count = sscanf((const char *)event, "pid %d: watchdog warning timeout of thread %d [pid %d tid %d - %s expired", &pid,
                       &tid, &watcherPid, &watcherTid, text);
        if (count == 5) {
            int length = strlen(text);
            if (length > 0)
                text[length - 1] = 0;
            e.m_16 = text;
            e.m_12.format("warning tid %d", tid);
        }
    }
    if ((count == 3 || count == 5) != 0) {
        if (!m_log)
            hbAssertFailed(79, "GIrcSLogFilters.cpp");
        else
            result = m_log->add((const E08046e1c &)e);
        if (count == 3) {
            if (ircTraceLevel > 8)
                ircTrace("SGIrcSLogWatchDogFilter Highest_Trigger: %d\n", highestTrigger);
            triggerMutex.lock();
            if (highestTrigger < 3 && ircSettings.backupOnWatchDog) {
                highestTrigger = 3;
                triggerMutex.unlock();
                if (ircTraceLevel > 8)
                    ircTrace("SGIrcSLogWatchDogFilter causing backup\n");
                E08046e78Fields trigger;
                *(CGIrcLogEntryHeader *)&trigger.m_time = *(CGIrcLogEntryHeader *)&e.m_time;
                trigger.m_10 = 62;
                CGIrcLog<E08046e78> *log = (CGIrcLog<E08046e78> *)ircLogByType(1057);
                if (log)
                    log->add((const E08046e78 &)trigger);
                else if (ircTraceLevel > 8)
                    ircTrace("SGIrcSLogWatchDogFilter: no log file for trigger\n");
                if (!backupDisabled && !ircWriteLogs(4095))
                    ircCopyLogFiles(4095, 0, 1);
            } else {
                ircWriteLogs(4095);
                triggerMutex.unlock();
            }
        }
    }
    if (ircTraceLevel > 8)
        ircTrace("WatchDog task %s, thread %s\n", e.m_12.c_str(), e.m_16.c_str());
    return result;
}

template int CGIrcRingBuffer<E08046eb0>::add(const E08046eb0 *e);
template int CGIrcLog<E08046eb0>::add(const E08046eb0 &e);

int CGIrcSLogExceptionFilter::handle(const int *event, int)
{
    int result = 0;
    E08046eb0Fields e;
    char text[132];
    int signal;
    int code;
    e.m_time = ircSlogTime();
    e.m_source = ircSource;
    if (ircTraceLevel > 8)
        ircTrace((const char *)event);
    text[0] = 0;
    sscanf((const char *)event, "run fault pid %d tid %d signal %i code %d ip %i %128s", &e.m_16, &e.m_20, &signal,
           &code, &e.m_28, text);
    e.m_12 = text;
    e.m_24 = signal;
    if (!m_log)
        hbAssertFailed(153, "GIrcSLogFilters.cpp");
    else
        result = m_log->add((const E08046eb0 &)e);
    if (ircTraceLevel > 8)
        ircTrace("SGIrcSLogExceptionFilter Highest_Trigger: %d\n", highestTrigger);
    triggerMutex.lock();
    if (highestTrigger < 3 && ircSettings.backupOnException) {
        highestTrigger = 3;
        triggerMutex.unlock();
        if (ircTraceLevel > 8)
            ircTrace("SGIrcSLogExceptionFilter causing backup\n");
        E08046e78Fields trigger;
        *(CGIrcLogEntryHeader *)&trigger.m_time = *(CGIrcLogEntryHeader *)&e.m_time;
        trigger.m_10 = 61;
        CGIrcLog<E08046e78> *log = (CGIrcLog<E08046e78> *)ircLogByType(1057);
        if (log)
            log->add((const E08046e78 &)trigger);
        else if (ircTraceLevel > 8)
            ircTrace("SGIrcSLogExceptionFilter: no log file for trigger\n");
        if (!backupDisabled && !ircWriteLogs(4095))
            ircCopyLogFiles(4095, 0, 1);
    } else {
        ircWriteLogs(4095);
        triggerMutex.unlock();
    }
    if (ircTraceLevel > 8)
        ircTrace("Exception: Process %d, thread %d, signal %d, ip %#x, taskname %s\n", e.m_16, e.m_20, e.m_24, e.m_28,
                 e.m_12.c_str());
    return result;
}

template int CGIrcRingBuffer<E0804801c>::add(const E0804801c *e);
template int CGIrcLog<E0804801c>::add(const E0804801c &e);

int CGIrcSLogGenericFilter::handle(const int *event, int)
{
    int result = 0;
    E08046f00Fields e;
    readHeader(event, e.header());
    e.m_12 = (const char *)event;
    if (!m_log)
        hbAssertFailed(219, "GIrcSLogFilters.cpp");
    else
        result = m_log->add((const E0804801c &)e);
    if (ircTraceLevel > 8)
        ircTrace("Generic: %s.\n", (const char *)event);
    return result;
}
