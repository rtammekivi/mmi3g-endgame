/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fdefer-pop */
/* asmtree-syms: memcpy=0x08049910 memset=0x0804b7cc _ZN16CKdvMetaArrayPosC1EP16CKdvSubArrayPoolP19SKdvMetaArrayHeaderP16SKdvMetaArrayPos=0x08ed69a6 _ZN16CKdvMetaArrayPosD1Ev=0x08ed6994 _ZN13CKdvMetaArrayC1EP16CKdvSubArrayPoolP19SKdvMetaArrayHeader=0x08ed7124 _ZN13CKdvMetaArrayC1EP16CKdvSubArrayPoolPK19SKdvMetaArrayHeader=0x08ed713a _ZN13CKdvMetaArrayD1Ev=0x08ed7150 _ZN21CKdvMetaArrayIteratorC1EP16CKdvSubArrayPoolP19SKdvMetaArrayHeaderi=0x08ed743c */
#include "kdvWay.h"
#include "kdvTrace.h"

enum { MAXIMUM_LINKS = 12, NO_LAYER = 99 };

struct SKdvTwidTree {
    SKdvTwidInfo m_info;
    short m_count;
    SKdvAttributes m_links[MAXIMUM_LINKS];
};

extern const char s_noAttributes[] __asm__("s_0989f7d0");
extern const char s_addTwid[] __asm__("s_0989f7f8");
extern const char s_wayIsFull[] __asm__("s_0989f814");
extern const char s_noFilter[] __asm__("s_0989f824");
extern const char s_copyFailed[] __asm__("s_0989f848");
extern const char s_append[] __asm__("s_0989f870");
extern const char s_noSource[] __asm__("s_0989f88c");
extern const char s_wrongStart[] __asm__("s_0989f8b0");
extern const char s_appending[] __asm__("s_0989f8dc");
extern const char s_notOpen[] __asm__("s_0989f7a0");
extern const char s_noTree[] __asm__("s_0989f920");
extern const char s_expandFailed[] __asm__("s_0989f944");

extern "C" void *memcpy(void *to, const void *from, unsigned size);

int readTwidTree(unsigned segment, unsigned direction, SKdvTwidTree *tree) __asm__("FUN_08270110");
int readLayerFilter(unsigned char *filter) __asm__("FUN_08272798");
int setLayerFilter(unsigned char filter) __asm__("FUN_0827275c");
int currentPriority() __asm__("FUN_08eac3d8");
void setPriority(int priority) __asm__("FUN_08eac3f8");
void lowerPriority() __asm__("FUN_08eac424");

static inline int isEither(int first, int second)
{
    return first | second;
}

static inline int areBoth(int first, int second)
{
    return first & second;
}

int addWayTwid(SKdvWay *way, unsigned twid, const SKdvAttributes *attributes)
{
    kdvTrace(0, s_addTwid, twid, way->m_twids.m_count);
    SKdvWayInfo info;
    CKdvMetaArray twids(subArrayPool(), &way->m_twids);
    buildWayInfo(&info, attributes);
    if (!twids.add(twid, &info)) {
        kdvTrace(&traceKdvWay, s_wayIsFull);
        return -1;
    }
    mergeWayInfo(0, &way->m_info, &info);
    return 0;
}

int addHandleTwid(SKdvWayHandle *handle, unsigned twid)
{
    SKdvTwidInfo info;
    if (secondAttribute(twid & ~0x8001, twid & 1, &info)) {
        kdvTrace(&traceKdvWay, s_noAttributes, twid);
        return -1;
    }
    return addTwidInfo(handle, twid, &info);
}

int copyPart(SKdvWayHandle *handle, SKdvWay *to, const SKdvWay *from, int start, int end)
{
    unsigned char filter;
    CKdvMetaArray twids(subArrayPool(), &to->m_twids);
    const CKdvMetaArray others(subArrayPool(), &from->m_twids);
    CKdvMetaArrayIterator it = others.begin();
    it += start;
    int error = readLayerFilter(&filter);
    if (error) {
        kdvTrace(&traceKdvWay, s_noFilter, error);
        return -1;
    }
    int priority = currentPriority();
    lowerPriority();
    setLayerFilter(30);
    for (; start <= end; start++) {
        if (addHandleTwid(handle, *it)) {
            setLayerFilter(filter);
            setPriority(priority);
            kdvTrace(&traceKdvWay, s_copyFailed, it.index());
            return -1;
        }
        ++it;
    }
    setLayerFilter(filter);
    setPriority(priority);
    return 0;
}

int appendWay(SKdvWayHandle *handle, const SKdvWay *way, int start)
{
    kdvTrace(0, s_append, handle, way);
    if (!handle || !handle->m_way) {
        kdvTrace(&traceKdvWay, s_notOpen, handle);
        return -1;
    }
    if (!way) {
        kdvTrace(&traceKdvWay, s_noSource);
        return -1;
    }
    int count = way->m_info.m_count;
    if (isEither(start < 0, start >= count)) {
        kdvTrace(&traceKdvWay, s_wrongStart, start, count);
        return -1;
    }
    count--;
    kdvTrace(&traceKdv, s_appending, start, count, handle->m_way->m_info.m_count);
    return copyPart(handle, handle->m_way, way, start, count);
}

void copyWayPart(SKdvWay *to, const SKdvWay *from, int start, int end)
{
    if (areBoth(to != 0, from != 0)) {
        if (start < 0)
            start = 0;
        int count = from->m_info.m_count;
        if (end >= count)
            end = count - 1;
        if (!start && end + 1 == count)
            copyWay(to, from);
        else {
            SKdvWayHandle handle;
            openHandle(&handle, to);
            copyPart(&handle, to, from, start, end);
            closeHandle(&handle);
        }
    }
}

static inline unsigned directedTwid(const SKdvAttributes *link) { return link->m_twid | (link->m_direction == 1); }

int expandWay(SKdvWayHandle *handle, unsigned twid)
{
    if (!handle || !handle->m_way) {
        kdvTrace(&traceKdvWay, s_notOpen, handle);
        return -1;
    }
    SKdvTwidTree tree;
    CKdvMetaArray twids(subArrayPool(), &handle->m_way->m_twids);
    if (twids.isEmpty())
        return addHandleTwid(handle, twid);
    CKdvMetaArrayIterator it = twids.end();
    --it;
    unsigned current = *it;
    unsigned last = current;
    if (current != twid) do {
        if (readTwidTree(current & ~0x8001, current & 1, &tree)) {
            kdvTrace(&traceKdvWay, s_noTree, current);
            return -1;
        }
        int layer = NO_LAYER;
        const SKdvAttributes *best = &tree.m_info.m_attributes;
        const SKdvAttributes *link = tree.m_links;
        short i = 0;
        for (; i < tree.m_count; i++, link++) {
            if (directedTwid(link) == twid) {
                best = link;
                break;
            }
            if (link->m_twid != tree.m_info.m_attributes.m_twid && (int)(link->m_class & 7) < layer) {
                layer = link->m_class & 7;
                best = link;
            }
        }
        current = directedTwid(best);
        int result = addWayTwid(handle->m_way, current, best);
        if (result != 0) {
            kdvTrace(&traceKdvWay, s_expandFailed, last, current, twid);
            return result;
        }
    } while (current != twid);
    return 0;
}
