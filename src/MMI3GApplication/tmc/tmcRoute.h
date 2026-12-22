#ifndef TMCROUTE_H
#define TMCROUTE_H

class CTmcRouteWriteLock {
public:
    CTmcRouteWriteLock(int timeout) __asm__("FUN_08262028");
    ~CTmcRouteWriteLock() __asm__("FUN_08262058");

    int isLocked() const { return m_locked != 0; }

private:
    int m_locked;
};

class CTmcRouteReadLock {
public:
    CTmcRouteReadLock(int timeout) __asm__("FUN_08262144");
    ~CTmcRouteReadLock() __asm__("FUN_08262174");

    int isLocked() const { return m_locked != 0; }

private:
    int m_locked;
};

struct STmcRouteTable {
    int m_count;
    int m_capacity;
};

struct STmcMessage {
    int m_0[4];
};

class CTmcRouteList {
public:
    int find(int message, int exact) __asm__("FUN_08265790");
    int rename(int index, int message) __asm__("FUN_08265cf4");
    int update(int message, int change) __asm__("FUN_082662ac");
    int remove(int message) __asm__("FUN_082666d4");
    int first() __asm__("FUN_08266724");
    int next(int segment) __asm__("FUN_08266768");
    unsigned long long messagesAt(unsigned long long seen, int segment) __asm__("FUN_082659c4");
    int nextMessage(int *message, unsigned long long *mask, int position, unsigned long long wanted) __asm__("FUN_082656e4");
    int isAhead(int index) __asm__("FUN_08265988");
    void clear() __asm__("FUN_082658a8");

    int isUsed() const { return m_used != 0; }
    unsigned long long used() const { return m_used; }
    int isFull() const { return m_table->m_capacity == m_table->m_count; }
    int hasChanges() const { return (m_used & m_changed) != 0; }

private:
    STmcRouteTable *m_table;
    int m_4[2];
    unsigned long long m_used __attribute__((packed));
    int m_20[2];
    unsigned long long m_changed __attribute__((packed));
};

struct STmcRouteCounters {
    int m_deleted;
    int m_changed;
    int m_added;
    int m_addedBefore;
    int m_deletedAhead;
    int m_changedAhead;
    int m_addedAhead;
    int m_addedAheadBefore;
};

extern CTmcRouteList *tmcRouteList __asm__("d_09a32bf8");
extern STmcRouteCounters tmcRouteCounters __asm__("d_09c90f6c");
extern volatile bool tmcRouteRecalculate __asm__("d_09c90bc4");
extern unsigned tmcRouteState __asm__("d_09a32c04");
extern bool tmcRoutePaused __asm__("d_09c90f48");

int tmcRouteHasWaiters() __asm__("FUN_082620b8");
int tmcRouteWarningLevel(unsigned state) __asm__("FUN_08262c60");
int tmcRouteIsActive() __asm__("FUN_08262ca0");
void tmcRouteSetState(unsigned state) __asm__("FUN_08263228");
const char *tmcRouteStateName(unsigned state) __asm__("FUN_08261f98");
void tmcRouteResetCounters() __asm__("FUN_082621b0");
int tmcRouteStateStep() __asm__("FUN_08262994");

#endif
