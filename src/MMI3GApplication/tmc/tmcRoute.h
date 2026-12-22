#ifndef TMCROUTE_H
#define TMCROUTE_H

#pragma interface

class CTmcRouteWriteLock {
public:
    CTmcRouteWriteLock(int timeout) __asm__("FUN_08262028");
    ~CTmcRouteWriteLock() __asm__("FUN_08262058");

    int unlock() __asm__("FUN_08262080");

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

struct STmcRoadKey {
    unsigned location() const { return m_location; }
    unsigned char direction() const { return m_direction; }
    unsigned country() const { return m_country; }
    unsigned table() const { return m_table; }

    unsigned m_location : 16;
    unsigned m_direction : 3;
    unsigned m_19 : 1;
    unsigned m_country : 4;
    unsigned m_table : 6;
};

class CTmcSegment {
public:
    CTmcSegment();
    ~CTmcSegment();

    int m_start;
    int m_end;
    int m_startTime;
    int m_endTime;
    int m_speed;
    unsigned long long m_messages __attribute__((packed));
    STmcRoadKey m_road;
    int m_32;
};

struct STmcTableKey {
    unsigned char m_country;
    unsigned char m_table;
};

class CTmcRouteTable {
public:
    CTmcRouteTable();
    ~CTmcRouteTable();

    void clear() __asm__("FUN_0826684c");
    int hasRoom(int count) __asm__("FUN_082668b0");
    int isPending() __asm__("FUN_08266920");
    int previous(int index) __asm__("FUN_082667b8");
    int firstPending() __asm__("FUN_082668e0");
    int pendingCount() __asm__("FUN_08266890");
    void setDone(int index) __asm__("FUN_08266948");
    void moveDone(int index) __asm__("FUN_08266958");
    unsigned long long messages(int first, int last) __asm__("FUN_082669a6");
    unsigned long long messages() __asm__("FUN_08266a08");
    unsigned long long keep(unsigned long long messages) __asm__("FUN_08266a50");
    void mark(int first, int last, int value) __asm__("FUN_08266abe");
    int dropPassed(int position) __asm__("FUN_08266afa");
    int hasTable(unsigned country, unsigned table) __asm__("FUN_08266b54");
    int addTable(const CTmcSegment *segment) __asm__("FUN_08266ba4");
    int add(const CTmcSegment *segment) __asm__("FUN_08266c24");

    static unsigned following(unsigned index)
    {
        index++;
        if (index > 1023)
            index = 0;
        return index;
    }

    int isEmpty() const { return m_first == m_end; }
    const STmcTableKey *tables() const { return m_tables; }
    unsigned tableCount() const { return m_tableCount; }

    int m_end;
    int m_first;
    int m_done;
    int m_dropped;
    CTmcSegment m_segments[1024];
    unsigned m_tableCount;
    STmcTableKey m_tables[32];
};

struct STmcMessage {
    int m_0[4];
};

struct STmcMessageData;

class CTmcRouteObserver {
public:
    CTmcRouteObserver();
    virtual void changed(unsigned kind, int index, int message) __asm__("FUN_08263cbc");
};

class CTmcRouteList {
public:
    CTmcRouteList(CTmcRouteTable *table, CTmcRouteObserver *observer);
    CTmcRouteList(const CTmcRouteList &other);
    ~CTmcRouteList();

    int find(int message, int exact) __asm__("FUN_08265790");
    int rename(int index, int message) __asm__("FUN_08265cf4");
    int update(int message, const STmcMessageData *data) __asm__("FUN_082662ac");
    int remove(int message) __asm__("FUN_082666d4");
    int first() __asm__("FUN_08266724");
    int previous(int segment) __asm__("FUN_08266744");
    int next(int segment) __asm__("FUN_08266768");
    unsigned long long messagesAt(unsigned long long seen, int segment) __asm__("FUN_082659c4");
    int nextMessage(int *message, unsigned long long *mask, int position, unsigned long long wanted) __asm__("FUN_082656e4");
    int isDelayed(int index) __asm__("FUN_08265988");
    void clear() __asm__("FUN_082658a8");
    void restart() __asm__("FUN_082658e4");
    int commit() __asm__("FUN_08265904");
    int isPending() __asm__("FUN_0826594c");
    void deactivate() __asm__("FUN_082667a6");
    int adjust(int position) __asm__("FUN_08265ca4");
    int updateAll(int count) __asm__("FUN_08266300");
    int copyMessages(CTmcRouteList *other) __asm__("FUN_082664bc");

    CTmcRouteTable *table() const { return m_table; }
    int isUsed() const { return m_used != 0; }
    unsigned long long used() const { return m_used; }
    void forgetUsed() { m_used = 0; }
    int isEmpty() const { return m_table->isEmpty(); }
    int hasDelays() const { return (m_used & m_delayed) != 0; }

private:
    void traceUsed(const char *name, unsigned long long before, unsigned long long after, int message, unsigned routeLocation,
                   unsigned location) __asm__("FUN_082659f4");
    void notify(int kind, int index, int message) __asm__("FUN_08265a54");
    void add(const char *name, int message, int isDelayed, unsigned routeLocation, unsigned location,
             int index) __asm__("FUN_08265a74");
    int allocate(const char *name, int message, int isDelayed, unsigned routeLocation, unsigned location) __asm__("FUN_08265b38");
    int setUsed(unsigned long long used, const char *name, int kind) __asm__("FUN_08265bd4");
    int removeMessages(const char *name, unsigned long long messages) __asm__("FUN_08265d4c");
    int freeLatest(int position, unsigned long long seen) __asm__("FUN_08265d9c");
    int evaluate(int first, int last, int before, unsigned long long seen, int message,
                 const STmcMessageData *data) __asm__("FUN_08265e64");

    CTmcRouteTable *m_table;
    int m_isActive;
    CTmcRouteObserver *m_observer;
    unsigned long long m_used __attribute__((packed));
    unsigned long long m_known __attribute__((packed));
    unsigned long long m_delayed __attribute__((packed));
    int m_messages[64];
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
extern volatile bool tmcRoutePaused __asm__("d_09c90f48");

int tmcRouteHasWaiters() __asm__("FUN_082620b8");
int tmcRouteWarningLevel(unsigned state) __asm__("FUN_08262c60");
int tmcRouteIsActive() __asm__("FUN_08262ca0");
void tmcRouteSetState(unsigned state) __asm__("FUN_08263228");
const char *tmcRouteStateName(unsigned state) __asm__("FUN_08261f98");
void tmcRouteResetCounters() __asm__("FUN_082621b0");
int tmcRouteStateStep() __asm__("FUN_08262994");

#endif
