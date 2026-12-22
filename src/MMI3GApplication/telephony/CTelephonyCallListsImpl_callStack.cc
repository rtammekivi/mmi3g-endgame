/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CCallListEntryC1Ev=0x090758f8 _ZN14CCallListEntryC1ERKS_=0x090759b4 _ZN14CCallListEntryD1Ev=0x08985740 _ZN14CCallListQueueC1Ei=0x08988ff8 _ZN14CCallListIndexD2Ev=0x084bea9c _ZN23CTelephonyCallListsImpl15updateCallStackERK9CHBStringiS2_=0x0898a1c0 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo traceUpdateCallStack __asm__("d_09d06ac8");
extern const char unknownListId[] __asm__("s_096fd5d8");
extern const char updateFlags[] __asm__("s_096fd608");
extern const char setTime[] __asm__("s_096fd628");
extern const char noTime[] __asm__("s_096fd658");
extern const char putEntryOnTop[] __asm__("s_096fd674");
extern const char storageEmpty[] __asm__("s_096fd698");
extern const char rememberCallStacks[] __asm__("s_096fd6b4");
extern const char simOnly[] __asm__("s_096fd6d4");

struct SBrokenDownTime {
    int sec;
    int min;
    int hour;
    int mday;
    int mon;
    int year;
};

struct SClockTime {
    int seconds;
    int fraction;
};

int currentTime(int *now) __asm__("FUN_08555bec");
SBrokenDownTime *breakDownTime(const int *now) __asm__("FUN_0804b7b0");

class CCallListEntry {
public:
    CCallListEntry();
    CCallListEntry(const CCallListEntry &entry);
    ~CCallListEntry();

    int m_type;
    CHBString m_number;
    CHBString m_name;
    int m_12;
    short m_year;
    unsigned char m_month;
    unsigned char m_day;
    unsigned char m_hour;
    unsigned char m_minute;
    unsigned char m_second;
};

class CCallListData {
private:
    int m_0[9];
};

class CCallListIndex {
public:
    ~CCallListIndex();
    CCallListIndex &operator=(const CCallListIndex &index) __asm__("FUN_084cd800");
    void append(const int &value) __asm__("FUN_084bf96c");
    int &at(int i) __asm__("FUN_08989198");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[3];
};

class CCallListQueue : public CCallListIndex {
public:
    CCallListQueue(int size);
};

class CPhoneStorages {
public:
    int find(const int &storage) __asm__("FUN_089889e8");
};

class CPhoneStorageOwner {
public:
    CPhoneStorages *storages() __asm__("FUN_089a27ea");
};

class CTelephonyPhone {
public:
    char m_0[0x6f8];
    CPhoneStorageOwner m_storageOwner;
};

class CTelephonyCallListsImpl {
public:
    void updateCallStack(const CHBString &number, int listId, const CHBString &name);
    void notify(unsigned id) __asm__("FUN_091420a4");
    void storageFlags(int *updateMe, int *updateSim, int *dialledSim, int *receivedSim, int *missedSim)
        __asm__("FUN_08988a18");
    void putOnTop(CCallListData *list, CCallListEntry entry) __asm__("FUN_08989f1c");

private:
    int m_0[28];
    CCallListData m_missed;
    CCallListData m_receivedCalls;
    CCallListData m_dialled;
    CCallListData m_combined;
    CCallListData m_emergency;
    CCallListData m_last;
    int m_148[23];
    CTelephonyPhone *m_phone;
    int m_1a8[16];
    CCallListIndex m_index;
    int m_1f8[6];
    int m_count;
};

void CTelephonyCallListsImpl::updateCallStack(const CHBString &number, int listId, const CHBString &name)
{
    CHBTrace trace(&traceUpdateCallStack);
    CCallListEntry entry;
    entry.m_year = 0;
    entry.m_month = 0;
    entry.m_day = 0;
    entry.m_hour = 0;
    entry.m_minute = 0;
    entry.m_second = 0;
    entry.m_type = 0;
    entry.m_number = number;
    entry.m_name = name;
    int updateMe = 0;
    int updateSim = 0;
    int dialledSim = 0;
    int receivedSim = 0;
    int missedSim = 0;
    CCallListQueue lists(2);
    CCallListData *target;
    unsigned id;
    storageFlags(&updateMe, &updateSim, &dialledSim, &receivedSim, &missedSim);
    switch (listId) {
    case 0:
        if (missedSim == 0) {
            target = &m_receivedCalls;
            id = 0xc0000002;
            if (m_phone->m_storageOwner.storages()->find(15) != -1)
                lists.append(15);
            else
                lists.append(2);
        } else {
            lists.append(6);
            target = &m_missed;
            id = 0xc0000001;
            updateMe = 0;
        }
        break;
    case 1:
        if (receivedSim == 0) {
            target = &m_combined;
            id = 0xc0000004;
            lists.append(4);
        } else {
            lists.append(8);
            target = &m_dialled;
            id = 0xc0000003;
            updateMe = 0;
        }
        break;
    case 2:
        if (dialledSim == 0) {
            target = &m_last;
            id = 0xc0000005;
            lists.append(3);
        } else {
            lists.append(7);
            target = &m_emergency;
            id = 0xc0000006;
            updateMe = 0;
        }
        break;
    default:
        trace.error(unknownListId, listId);
        return;
    }
    trace.info(updateFlags, updateSim, updateMe);
    switch (id) {
    case 0xc0000001:
    case 0xc0000003:
    case 0xc0000006: {
        SClockTime now;
        if (currentTime(&now.seconds) != -1) {
            SBrokenDownTime *t = breakDownTime(&now.seconds);
            if (t) {
                entry.m_year = t->year + 1900;
                entry.m_month = t->mon + 1;
                entry.m_day = t->mday;
                entry.m_hour = t->hour;
                entry.m_minute = t->min;
                entry.m_second = t->sec;
            }
        }
        trace.info(setTime, entry.m_year, entry.m_month, entry.m_day, entry.m_hour, entry.m_minute,
                   entry.m_second);
        break;
    }
    default:
        trace.info(noTime);
        break;
    }
    if (updateMe != 0 && lists.count() > 0) {
        if (!entry.m_number.isEmpty()) {
            trace.info(putEntryOnTop, lists.at(0));
            putOnTop(target, entry);
            notify(id);
        } else {
            trace.info(storageEmpty);
        }
        trace.info(rememberCallStacks);
        m_index = lists;
        m_count = 1;
    } else {
        trace.info(simOnly);
    }
}
