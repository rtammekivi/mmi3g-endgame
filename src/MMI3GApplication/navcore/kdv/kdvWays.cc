/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-builtin-memset -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: memcpy=0x08049910 memset=0x0804b7cc _ZN16CKdvMetaArrayPosC1EP16CKdvSubArrayPoolP19SKdvMetaArrayHeaderP16SKdvMetaArrayPos=0x08ed69a6 _ZN16CKdvMetaArrayPosD1Ev=0x08ed6994 _ZN13CKdvMetaArrayC1EP16CKdvSubArrayPoolP19SKdvMetaArrayHeader=0x08ed7124 _ZN13CKdvMetaArrayC1EP16CKdvSubArrayPoolPK19SKdvMetaArrayHeader=0x08ed713a _ZN13CKdvMetaArrayD1Ev=0x08ed7150 _ZN21CKdvMetaArrayIteratorC1EP16CKdvSubArrayPoolP19SKdvMetaArrayHeaderi=0x08ed743c */
#include "kdvWay.h"
#include "kdvTrace.h"

extern const char s_noWay[] __asm__("s_0989f710");

extern "C" void *memcpy(void *to, const void *from, unsigned size);
extern "C" void *memset(void *to, int value, unsigned size);

static inline int isEither(int first, int second)
{
    return first | second;
}

static inline int areBoth(int first, int second)
{
    return first & second;
}

void setPosition(CKdvMetaArrayPos *position, SKdvWayPos *pos, int index)
{
    if (index < -1)
        index = -1;
    if (index > pos->m_way->m_info.m_count)
        index = pos->m_way->m_info.m_count;
    position->moveTo(index);
    pos->m_error = 0;
    pos->m_unknown20 = 0;
    pos->m_remaining = 0;
    pos->m_remainingCentimeters = 0;
}

void initWay(SKdvWay *way, int state)
{
    if (!way) {
        kdvTrace(&traceKdvWay, s_noWay);
        return;
    }
    lockWays(&wayLock, -1);
    way->m_state = state;
    way->m_id = newWayId();
    way->m_journey = currentJourney();
    CKdvMetaArray twids(subArrayPool(), &way->m_twids);
    twids.clear();
    memset(&way->m_unknown12, 0, sizeof(way->m_unknown12));
    clearWayInfo(&way->m_info);
    unlockWays(&wayLock);
}

int findTwid(const SKdvWay *way, int start, int end, unsigned twid)
{
    if (!way || way->m_state != WAY_VALID)
        return NO_WAY;
    if (start < 0)
        start = 0;
    int count = way->m_info.m_count;
    if (isEither(end > count, end < 0))
        end = count;
    const CKdvMetaArray twids(subArrayPool(), &way->m_twids);
    CKdvMetaArrayIterator it = twids.begin();
    it += start;
    while (it.index() < end) {
        if (*it == twid)
            return it.index();
        ++it;
    }
    return NO_WAY;
}

int findLayer(const SKdvWay *way, int start, int layer)
{
    if (!way || way->m_state != WAY_VALID)
        return NO_WAY;
    if (layer > 1 && !way->m_info.m_oneWayCount)
        return NOT_FOUND;
    if (start < 0)
        start = 0;
    const CKdvMetaArray twids(subArrayPool(), &way->m_twids);
    CKdvMetaArrayIterator it = twids.begin();
    it += start;
    for (unsigned last = 0xffff; it != twids.end(); ++it) {
        unsigned segment = *it >> 16;
        if (segment != last) {
            if (navLinkLayer(segment) >= layer)
                return it.index();
            last = segment;
        }
    }
    return NOT_FOUND;
}

unsigned twidAt(const SKdvWay *way, int index)
{
    if (isEither(!way, index < 0) || way->m_state != WAY_VALID || index >= way->m_info.m_count)
        return 0;
    const CKdvMetaArray twids(subArrayPool(), &way->m_twids);
    if (twids.isEmpty())
        return 0;
    CKdvMetaArrayIterator it = twids.begin();
    it += index;
    return *it;
}

void copyWay(SKdvWay *to, const SKdvWay *from)
{
    if (areBoth(to != 0, from != 0)) {
        lockWays(&wayLock, -1);
        to->m_state = from->m_state;
        to->m_id = from->m_id;
        to->m_journey = from->m_journey;
        to->m_unknown12 = from->m_unknown12;
        to->m_info = from->m_info;
        CKdvMetaArray twids(subArrayPool(), &to->m_twids);
        const CKdvMetaArray other(subArrayPool(), &from->m_twids);
        twids.assign(other);
        unlockWays(&wayLock);
    }
}

int countCommonTail(const SKdvWay *first, const SKdvWay *second)
{
    int count = 0;
    int firstCount = first->m_info.m_count;
    int minimum = second->m_info.m_count;
    if (minimum > firstCount)
        minimum = firstCount;
    const CKdvMetaArray twids(subArrayPool(), &first->m_twids);
    const CKdvMetaArray others(subArrayPool(), &second->m_twids);
    CKdvMetaArrayIterator it = twids.end();
    CKdvMetaArrayIterator other = others.end();
    while (count < minimum && *--it == *--other)
        count++;
    return count;
}
