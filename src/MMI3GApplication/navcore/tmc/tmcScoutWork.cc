/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-exceptions -fno-rtti -Iout/t */
#include "tmcRouteDelay.h"
#include "tmcScoutJobs.h"

enum { SCOUT_IMMEDIATE = 0x2aaaa };

extern const char s_lockFailed[] __asm__("s_09427d9c");
extern const char s_lockAcquired[] __asm__("s_09427dcc");
extern const char s_tableChanged[] __asm__("s_09427de4");
extern const char s_recalculateAll[] __asm__("s_09427e08");
extern const char s_recalculated[] __asm__("s_09427e20");
extern const char s_done[] __asm__("s_09427e34");
extern const char s_noSourceList[] __asm__("s_09427e3c");
extern const char s_illegalJob[] __asm__("s_09427e58");
extern char s_isLockLost __asm__("d_09a32bbe");
extern char s_jobsLost __asm__("d_09c8928c");
extern CTmcScoutTree *s_tree __asm__("d_09c8c17c");
extern int s_version __asm__("d_09c8c1a4");
extern int s_session __asm__("d_09c8c1a8");

int navTime() __asm__("FUN_08e882c4");
int databaseSession() __asm__("FUN_08ea45cc");
int tmcScoutJobCount() __asm__("FUN_0824b0d8");
const TmcScoutJob *tmcNextScoutJob() __asm__("FUN_0824b2fc");
int tmcIsScoutInterrupted() __asm__("FUN_0824b04c");
void tmcClearScoutJobs() __asm__("FUN_0824b06c");
void tmcReleaseScout() __asm__("FUN_0824b030");
int tmcLockMessages(int timeout) __asm__("FUN_0824fb24");
void tmcUnlockMessages() __asm__("FUN_0824fb40");
int tmcSourceListValid() __asm__("FUN_08256d2c");
int tmcFirstSource() __asm__("FUN_08250710");
int tmcNextSource(int source) __asm__("FUN_0825075c");
int tmcSourceIndex(int source) __asm__("FUN_082506cc");
unsigned tmcSourceChanges(int source) __asm__("FUN_08250a80");
unsigned tmcSourceUpdates(int source) __asm__("FUN_08250ab0");
void tmcClearSourceChanges(int source, unsigned mask) __asm__("FUN_08250ae0");
void tmcClearSourceUpdates(int source, unsigned mask) __asm__("FUN_08250b2c");
void tmcClearAllChanges(unsigned mask) __asm__("FUN_08250b58");
int tmcFirstSourceMessage(int source, TmcMessage *message) __asm__("FUN_082545d8");
int tmcNextSourceMessage(int source, int messageId, TmcMessage *message) __asm__("FUN_082545b8");
int tmcFirstActiveMessage(int source, TmcMessage *message) __asm__("FUN_0825454c");
int tmcNextActiveMessage(int source, int messageId, TmcMessage *message) __asm__("FUN_08254488");
int tmcIsValidMessage(const TmcMessage *message) __asm__("FUN_0824f11c");
void addJobDelays(const TmcScoutJob *job) __asm__("FUN_0824c498");
void removeJobDelays(const TmcScoutJob *job) __asm__("FUN_0824c45c");
void addUniqueJobDelays(const TmcScoutJob *job) __asm__("FUN_0824c4d4");
void removeExactJobDelays(const TmcScoutJob *job) __asm__("FUN_0824c510");

unsigned tmcScoutWork(unsigned flags) __asm__("FUN_0824c54c");

unsigned tmcScoutWork(unsigned flags)
{
    navTime();
    unsigned pending = flags & 3;
    flags &= ~3;
    if (!s_jobsLost && !tmcScoutJobCount()) {
        const int session = databaseSession();
        if (session < 0 || session == s_session)
            return pending;
    }
    if (!tmcUnlockDelays(flags & SCOUT_IMMEDIATE ? 0 : 5)) {
        if (!s_isLockLost) {
            tmcTrace(&tmcTraceInfo, s_lockFailed, s_jobsLost, tmcScoutJobCount());
            s_isLockLost = 1;
        }
        return pending;
    }
    if (s_isLockLost) {
        tmcTrace(&tmcTraceInfo, s_lockAcquired);
        s_isLockLost = 0;
    }
    pending = 0;
    if (!s_jobsLost) {
        const int session = databaseSession();
        if (session >= 0 && session != s_session) {
            tmcTrace(&tmcTraceInfo, s_tableChanged);
            s_jobsLost = 1;
        }
    }
    if (s_jobsLost) {
        const TmcScoutJob *job;
        while ((job = tmcNextScoutJob())) {
            if (job->m_type == TMC_SCOUT_VALUE)
                tmcClearAllChanges(job->m_argument);
        }
        tmcClearScoutJobs();
        if (tmcSourceListValid() > 0 && tmcLockMessages(10)) {
            tmcTrace(&tmcTraceInfo, s_recalculateAll);
            if (!tmcHasDelays())
                s_version++;
            s_tree->clear();
            tmcTraceDelay(0, 0);
            for (int source = tmcFirstSource(); source > 0; source = tmcNextSource(source)) {
                if (tmcSourceIndex(source) >= 0) {
                    TmcMessage message;
                    for (int id = tmcFirstSourceMessage(source, &message); id > 0;
                         id = tmcNextSourceMessage(source, id, &message)) {
                        if (message.m_xUrgent) {
                            TmcScoutJob add;
                            tmcFillScoutJob(0, id, &message, &add);
                            addJobDelays(&add);
                        }
                    }
                }
            }
            tmcUnlockMessages();
            tmcTrace(&tmcTraceInfo, s_recalculated, s_done);
            s_session = databaseSession();
            s_jobsLost = 0;
        }
    } else {
        const TmcScoutJob *job;
        while ((job = tmcNextScoutJob())) {
            const unsigned type = (unsigned char)job->m_type;
            __asm__ ("" : "=m" (*(char *)&job->m_type));
            switch (type) {
            case TMC_SCOUT_ADD:
                addJobDelays(job);
                break;
            case TMC_SCOUT_REMOVE:
                removeJobDelays(job);
                break;
            case TMC_SCOUT_CHANGE:
                removeJobDelays(job);
                addJobDelays(job);
                break;
            case TMC_SCOUT_VALUE:
                if (!tmcSourceListValid()) {
                    tmcTrace(&tmcTraceInfo, s_noSourceList);
                    s_jobsLost = 1;
                } else {
                    int source;
                    int id;
                    const unsigned mask = job->m_argument;
                    TmcScoutJob change;
                    TmcMessage message;
                    for (source = tmcFirstSource(); source > 0; source = tmcNextSource(source)) {
                        if (tmcSourceIndex(source) <= 0) {
                            const unsigned changes = tmcSourceChanges(source) & mask;
                            if (changes) {
                                for (id = tmcFirstSourceMessage(source, &message); id > 0;
                                     id = tmcNextSourceMessage(source, id, &message)) {
                                    if (message.m_xUrgent) {
                                        tmcFillScoutJob(0, id, &message, &change);
                                        removeExactJobDelays(&change);
                                    }
                                }
                            }
                            tmcClearSourceChanges(source, changes);
                        }
                    }
                    for (source = tmcFirstSource(); source > 0; source = tmcNextSource(source)) {
                        if (tmcSourceIndex(source) > 0) {
                            const unsigned changes = tmcSourceChanges(source) & mask;
                            if (changes) {
                                for (id = tmcFirstSourceMessage(source, &message); id > 0;
                                     id = tmcNextSourceMessage(source, id, &message)) {
                                    if (message.m_xUrgent) {
                                        tmcFillScoutJob(0, id, &message, &change);
                                        addUniqueJobDelays(&change);
                                    }
                                }
                            }
                            tmcClearSourceChanges(source, changes);
                        }
                    }
                    for (source = tmcFirstSource(); source > 0; source = tmcNextSource(source)) {
                        if (tmcSourceIndex(source) > 0) {
                            const unsigned updates = tmcSourceUpdates(source) & mask;
                            if (updates) {
                                for (id = tmcFirstActiveMessage(source, &message); id > 0;
                                     id = tmcNextActiveMessage(source, id, &message)) {
                                    if (message.m_xUrgent) {
                                        tmcFillScoutJob(0, id, &message, &change);
                                        if (tmcIsValidMessage(&message))
                                            addUniqueJobDelays(&change);
                                        else
                                            removeExactJobDelays(&change);
                                    }
                                }
                            }
                            tmcClearSourceUpdates(source, updates);
                        }
                    }
                    tmcClearAllChanges(job->m_argument);
                }
                break;
            default:
                tmcTrace(&tmcTraceEvent, s_illegalJob, (unsigned char)job->m_type);
            }
            if (tmcIsScoutInterrupted())
                break;
        }
    }
    if (!(flags & SCOUT_IMMEDIATE))
        navTime();
    tmcReleaseScout();
    return pending;
}
