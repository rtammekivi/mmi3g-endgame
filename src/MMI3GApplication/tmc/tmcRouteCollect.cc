/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN17CTmcRouteReadLockC1Ei=0x08262144 _ZN17CTmcRouteReadLockD1Ev=0x08262174 _ZN18CTmcRouteWriteLockC1Ei=0x08262028 _ZN18CTmcRouteWriteLockD1Ev=0x08262058 __ashldi3=0x08048cec */
#pragma interface
#include "tmcRoute.h"

class CTmcMessageStore;

CTmcMessageStore *tmcMessageStore() __asm__("FUN_0824fc64");
int tmcLockMessages(int timeout) __asm__("FUN_0824fb24");
void tmcUnlockMessages() __asm__("FUN_0824fb40");
int tmcCopyMessage(CTmcMessageStore *store, int filter, int message, STmcMessage *target) __asm__("FUN_0825203c");
int tmcRouteCollect(CTmcMessageStore *store, int filter, unsigned flags, STmcMessage *messages, int maximum) __asm__("FUN_08262fa4");
int tmcRouteCountCollected(int filter, unsigned flags) __asm__("FUN_08263124");
int tmcRouteGetMessages(CTmcMessageStore *store, int filter, unsigned flags, STmcMessage *messages, int maximum) __asm__("FUN_082631b0");
void tmcMarkMessage(int message, int isNew) __asm__("FUN_0826219c");
void tmcRouteCountMessages(unsigned long long messages, int *all, int *ahead) __asm__("FUN_08262a98");

static inline int isUnfiltered(unsigned flags)
{
    return ((flags >> 2) ^ 1) & 1;
}

static inline int nextMessage(CTmcRouteList *list, int *message, unsigned long long *mask, int position, unsigned long long wanted)
{
    return list->nextMessage(message, mask, position, wanted);
}

int tmcRouteCollect(CTmcMessageStore *store, int filter, unsigned flags, STmcMessage *messages, int maximum)
{
    STmcMessage scratch;
    if (maximum < 0)
        messages = &scratch;
    int count = 0;
    if (tmcRouteIsActive() && tmcRouteList && tmcRouteList->isUsed()) {
        unsigned long long seen = 0;
        int segment = tmcRouteList->first();
        while (segment >= 0 && (seen & tmcRouteList->used()) != tmcRouteList->used()) {
            unsigned long long wanted = tmcRouteList->messagesAt(seen, segment);
            if (wanted) {
                int message;
                unsigned long long mask;
                int position = nextMessage(tmcRouteList, &message, &mask, -1, wanted);
                while (message > 0) {
                    if ((maximum >= 0) & (count >= maximum)) {
                        segment = -1;
                        break;
                    }
                    if (tmcCopyMessage(store, filter, message, maximum >= 0 ? messages + count : messages) > 0) {
                        seen |= mask;
                        if (isUnfiltered(flags) || tmcRouteList->isDelayed(position))
                            count++;
                    }
                    position = tmcRouteList->nextMessage(&message, &mask, position, wanted);
                }
            }
            segment = tmcRouteList->next(segment);
        }
    }
    return count;
}

int tmcRouteCountCollected(int filter, unsigned flags)
{
    int count = -1;
    CTmcMessageStore *store = tmcMessageStore();
    if (!store)
        return -1;
    if (!tmcLockMessages(10))
        return -2;
    CTmcRouteReadLock lock(10);
    if (lock.isLocked())
        count = tmcRouteCollect(store, filter, flags, 0, -1);
    tmcUnlockMessages();
    return count;
}

int tmcRouteGetMessages(CTmcMessageStore *store, int filter, unsigned flags, STmcMessage *messages, int maximum)
{
    int count = -1;
    CTmcRouteReadLock lock(10);
    if (lock.isLocked()) {
        if (maximum < 0)
            maximum = 0;
        count = tmcRouteCollect(store, filter, flags, messages, maximum);
    }
    return count;
}

void CTmcRouteObserver::changed(unsigned change, int index, int message)
{
    switch (change) {
    case 0:
        tmcMarkMessage(message, 1);
        tmcRouteCountMessages(1ULL << index, &tmcRouteCounters.m_added, &tmcRouteCounters.m_addedAhead);
        break;
    case 1:
        tmcMarkMessage(message, 1);
        break;
    case 2:
        tmcMarkMessage(message, 0);
        tmcRouteCountMessages(1ULL << index, &tmcRouteCounters.m_deleted, &tmcRouteCounters.m_deletedAhead);
        break;
    case 3:
        tmcMarkMessage(message, 0);
        tmcRouteCountMessages(1ULL << index, &tmcRouteCounters.m_changed, &tmcRouteCounters.m_changedAhead);
        break;
    }
}
