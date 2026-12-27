/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-exceptions -fno-rtti */
/* asmtree-syms: memset=0x0804b7cc memcpy=0x08049910 __udivsi3_i4=0x0804a33c */
#include "tmcRouteDelay.h"
#include "tmcSourceDriver.h"

struct TmcLock;

struct TmcLinkInfo {
    int m_reserved0[4];
    int m_end[3];
    unsigned m_kind : 3;
    unsigned m_reserved3 : 2;
    unsigned m_class : 3;
    unsigned m_reserved8 : 2;
    unsigned m_way : 3;
    unsigned m_reserved13 : 13;
    unsigned m_hasMessages : 1;
    unsigned m_reserved27 : 5;
    int m_reserved32[6];
    int m_length;
    int m_reserved60[2];
};

extern const char s_noText[] __asm__("s_09427d0c");
extern const char s_delay[] __asm__("s_09427d10");
extern const char s_delaysCleared[] __asm__("s_09427d3c");
extern const char s_delayLimit[] __asm__("s_09427d48");
extern const char s_lockFailed[] __asm__("s_09427e74");
extern char s_isDisabled __asm__("d_09a32bbc");
extern volatile signed char s_isRunning __asm__("d_09a32bbd");
extern CTmcScoutTree *s_tree __asm__("d_09c8c17c");
extern TmcRouteDelays s_routeDelays __asm__("d_09c8c180");
extern int s_version __asm__("d_09c8c1a4");
extern int s_session __asm__("d_09c8c1a8");
extern TmcLock s_lock __asm__("d_09c8c1b0");
extern char s_jobsLost __asm__("d_09c8928c");
extern TmcReceiver *activeReceiver __asm__("d_09874968");

int createLock(TmcLock *lock) __asm__("FUN_08e89238");
int acquireLock(TmcLock *lock, int timeout) __asm__("FUN_08e89284");
int releaseLock(TmcLock *lock, int timeout) __asm__("FUN_08e8940c");
int prepareMutex(TmcMutex *mutex) __asm__("FUN_08e88e3c");
int lockMutex(TmcMutex *mutex) __asm__("FUN_08e88f4c");
int unlockMutex(TmcMutex *mutex) __asm__("FUN_08e88ed8");
int databaseSession() __asm__("FUN_08ea45cc");
int isTrafficActive() __asm__("FUN_0826123c");
int checkRouteCopy(const TmcRoute *route) __asm__("FUN_08ecce40");
int checkRoute(const TmcRoute *route) __asm__("FUN_08ecc628");
void clearJobs() __asm__("FUN_0824b06c");
void createTree(unsigned capacity) __asm__("FUN_0824cb6c");
const TmcTreeNode *findDelay(unsigned key) __asm__("FUN_0824ccb0");

int readLink(unsigned link, unsigned isReverse, TmcLinkInfo *info) __asm__("FUN_082731a4");
int readMessageKeys(unsigned link, unsigned isReverse, int kind, int limit, short *count, unsigned *keys)
    __asm__("FUN_082757ec");
void getDistance(const void *from, const void *to, int *length, short *heading) __asm__("FUN_0827c708");
int linkPace(int way, int kind, int linkClass) __asm__("FUN_0827e458");

static inline int isSet(const int value)
{
    return value != 0;
}

void tmcTraceDelay(const TmcTreeNode *node, const char *text)
{
    if (node) {
        const unsigned key = node->m_key & 0x3ff7ffff;
        int speed;
        int isStopped;
        if (!text)
            text = s_noText;
        speed = node->m_distance;
        isStopped = 0;
        if (speed == 1) {
            speed = 0;
            isStopped = 1;
        }
        tmcTrace(&tmcTraceInfo, s_delay, text, key >> 20 & 15, key >> 24, key >> 16 & 7, key & 0xffff, node->m_order,
                 speed, isStopped, node->m_data, node->m_message);
    } else {
        tmcTrace(&tmcTraceInfo, s_delaysCleared);
    }
}

int tmcAddDelay(CTmcScoutTree *tree, unsigned key, unsigned message, unsigned speed, int delay, int length, int unique)
{
    int result = 0;
    if (delay) {
        unsigned limited;
        int isStopped = 0;
        if (delay > 0) {
            if (length <= 0)
                return result;
            if (speed)
                speed = (0x4fa00 + (speed >> 1)) / speed;
            limited = (unsigned short)delay;
            if (limited != delay) {
                limited = 0xffff;
                tmcTrace(&tmcTraceError, s_delayLimit, delay, limited);
            }
        } else {
            speed = 0;
            limited = 0;
            isStopped = 1;
        }
        result = tree->add(key, message, speed, limited, isStopped, length, unique);
    }
    return result;
}

int tmcRemoveDelay(CTmcScoutTree *tree, unsigned key, unsigned message, unsigned speed, int delay, int length, int exact)
{
    int result = 0;
    if (delay) {
        unsigned limited;
        int isStopped = 0;
        if (delay > 0) {
            if (length <= 0)
                return result;
            if (speed)
                speed = (0x4fa00 + (speed >> 1)) / speed;
            limited = (unsigned short)delay;
            if (limited != delay) {
                limited = 0xffff;
                tmcTrace(&tmcTraceError, s_delayLimit, delay, limited);
            }
        } else {
            speed = 0;
            limited = 0;
            isStopped = 1;
        }
        result = tree->remove(key, message, speed, limited, isStopped, length, exact);
    }
    return result;
}

int tmcLockDelays(int timeout)
{
    int result = 0;
    if (s_isRunning > 0 && acquireLock(&s_lock, timeout) >= 0)
        result = 1;
    return result;
}

int tmcUnlockDelays(int timeout)
{
    int result = 0;
    if (s_isRunning > 0 && releaseLock(&s_lock, timeout) >= 0)
        result = 1;
    return result;
}

int tmcHasDelays()
{
    if (s_isRunning && s_tree)
    {
        if (s_tree->isUsed())
            return 1;
        else
            return 0;
    }
    return 0;
}

int tmcInitialiseDelays(int isStarting, int version)
{
    s_isRunning = 0;
    if (!isStarting && createLock(&s_lock) < 0) {
        tmcTrace(&tmcTraceEvent, s_lockFailed);
        return -1;
    }
    s_isDisabled = 0;
    if (!version)
        s_version = version;
    s_jobsLost = 1;
    if (isStarting) {
        s_session = databaseSession();
        clearJobs();
        if (!s_tree) {
            unsigned services = activeReceiver->m_services;
            if (!services)
                services = 102;
            if (isSet((services >> 6) & 1) && activeReceiver->m_state == 2)
                createTree(0x4000);
            else
                createTree(0x800);
            tmcTraceDelay(0, 0);
        } else {
            s_tree->clear();
        }
        s_isRunning = 1;
    }
    return 1;
}

static inline int scaleDelay(const int factor, const int length)
{
    return ((long long)factor * length + 511) / 1024;
}

int tmcDelayAt(int passed, unsigned key, int *length)
{
    int delay;
    const TmcTreeNode *node;
    if (!s_isRunning) {
        delay = 0;
    } else if ((node = findDelay(key)) == 0) {
        delay = 0;
    } else {
        const int over = node->m_data;
        int speed;
        if (length)
            *length = over;
        speed = node->m_distance;
        if (speed > 0) {
            if (speed == 1) {
                delay = -1;
            } else {
                speed -= passed;
                if (speed <= 0)
                    delay = 0;
                else if (node->m_order > 1023)
                    delay = speed * over;
                else
                    delay = scaleDelay(node->m_order * speed, over);
            }
        } else {
            if (node->m_order)
                delay = scaleDelay(node->m_order * passed, over);
            else
                delay = 0;
        }
    }
    return delay;
}

int tmcDelayOver(int passed, int length, unsigned key)
{
    int delay;
    const TmcTreeNode *node;
    if (!s_isRunning) {
        delay = 0;
    } else if (length <= 0) {
        delay = 0;
    } else if ((node = findDelay(key)) == 0) {
        delay = 0;
    } else {
        int speed = node->m_distance;
        if (speed > 0) {
            if (speed == 1) {
                delay = -1;
            } else {
                speed -= passed;
                if (speed <= 0)
                    delay = 0;
                else if (node->m_order > 1023)
                    delay = speed * length;
                else
                    delay = scaleDelay(node->m_order * speed, length);
            }
        } else {
            if (node->m_order)
                delay = scaleDelay(node->m_order * passed, length);
            else
                delay = 0;
        }
    }
    return delay;
}

void tmcAddLinkDelay(unsigned link, int length, TmcDelayTotals *totals, int isPassed)
{
    TmcLinkInfo info;
    short count;
    unsigned keys[10];
    if (readLink(link & ~0x8001, link & 1, &info) != 0 || !info.m_hasMessages)
        return;
    if (readMessageKeys(link & ~0x8001, link & 1, 1, 10, &count, keys) != 0 || count <= 0)
        return;
    if (length <= 0) {
        if (info.m_length > 0)
            length = info.m_length;
        else
            getDistance(info.m_end, &info, &length, 0);
        if (length <= 0)
            return;
    }
    int pace = linkPace(info.m_way, info.m_kind, info.m_class);
    int delay = 0;
    int unknown = 0;
    for (short i = 0; i < count; i++) {
        const int part = tmcDelayOver(pace, length, *(keys + i));
        if (part < 0)
            unknown = length;
        else
            delay += part;
    }
    if (delay || unknown) {
        if (isPassed) {
            totals->m_delay -= delay;
            totals->m_data[0] -= unknown;
            totals->m_data[1]--;
        } else {
            totals->m_delay += delay;
            totals->m_data[0] += unknown;
            totals->m_data[1]++;
        }
    }
}

int tmcRouteDelay(const TmcRoute *route, TmcRouteDelays *delays, int mode)
{
    TmcDelayTotals totals;
    TmcRoute copy;
    if (!route || !isTrafficActive() || checkRouteCopy(route) < 0)
        return -1;
    memcpy(&copy, route, sizeof(copy));
    if (tmcSumDelays(&copy, delays, &totals, mode) < 0)
        return -1;
    return totals.m_delay;
}

static inline int changeOf(const TmcDelayRequest *const request)
{
    int change = 0;
    if (request) {
        prepareMutex(&s_routeDelays.m_mutex);
        lockMutex(&s_routeDelays.m_mutex);
        if (s_routeDelays.m_isValid) {
            if (s_routeDelays.m_route != request->m_route)
                change = 2;
            else if (s_routeDelays.m_version != s_version)
                change = 3;
        } else {
            change = 1;
        }
        unlockMutex(&s_routeDelays.m_mutex);
    }
    return change;
}

int tmcDelaysChanged(const TmcDelayRequest *request)
{
    if (s_isDisabled)
        return 1;
    if (!tmcHasDelays())
        return 0;
    switch (changeOf(request)) {
    case 1:
    case 2:
        return 1;
    case 3:
        return 2;
    default:
        return 0;
    }
}

int tmcReadDelays(const TmcRoute *route, TmcDelayTotals *totals)
{
    if (!totals)
        return -1;
    memset(totals, 0, sizeof(*totals));
    if (!route || !isTrafficActive() || checkRoute(route) < 0)
        return -1;
    if (tmcSumDelays(route, 0, totals, 0) < 0)
        return -1;
    return 0;
}
