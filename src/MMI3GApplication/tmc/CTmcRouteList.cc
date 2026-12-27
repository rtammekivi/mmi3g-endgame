/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN13CTmcRouteListC1EP14CTmcRouteTableP17CTmcRouteObserver=0x08265834 _ZN13CTmcRouteListC1ERKS_=0x08265868 __ashldi3=0x08048cec __lshrdi3=0x093caae0 memset=0x0804b7cc memcpy=0x08049910 */
#pragma interface
#include "tmcRoute.h"
#include "tmcTrace.h"

extern "C" void *memset(void *target, int value, unsigned size);
extern "C" void *memcpy(void *target, const void *source, unsigned size);

extern const char textEmpty[] __asm__("s_0942fb90");
extern const char textUsedChange[] __asm__("s_0942fb94");
extern const char textAdjust[] __asm__("s_0942fbcc");
extern const char textRenameExists[] __asm__("s_0942fbd4");
extern const char textFreeLatest[] __asm__("s_0942fc04");
extern const char textFreeLatestFailed[] __asm__("s_0942fc10");
extern const char textCopyRemove[] __asm__("s_0942fc5c");
extern const char textCopyConflict[] __asm__("s_0942fc68");
extern const char textCopyNew[] __asm__("s_0942fc98");
extern const char textCopyNotFree[] __asm__("s_0942fca4");
extern const char textRemoveMessage[] __asm__("s_0942fccc");

int CTmcRouteList::nextMessage(int *message, unsigned long long *mask, int position, unsigned long long wanted)
{
    *message = -1;
    *mask = 0;
    wanted &= m_used;
    if (wanted) {
        for (position++; position < 64; position++) {
            unsigned long long bit = 1ULL << position;
            if (bit > wanted)
                break;
            if (wanted & bit) {
                *mask = bit;
                *message = m_messages[position];
                return position;
            }
        }
    }
    return 64;
}

static inline int hasBoth(bool a, bool b)
{
    return a & b;
}

int CTmcRouteList::find(int message, int exact)
{
    unsigned long long left = exact ? m_used : ~0ULL;
    unsigned long long bit = 1;
    for (int i = 0; hasBoth(left != 0, i < 64); i++) {
        if ((left & bit) && (m_known & bit)) {
            if (m_messages[i] == message)
                return i;
            left = left ^ bit;
        }
        bit <<= 1;
    }
    return -1;
}

CTmcRouteList::CTmcRouteList(CTmcRouteTable *table, CTmcRouteObserver *observer)
    : m_table(table), m_isActive(1), m_observer(observer), m_used(0), m_known(0), m_delayed(0)
{
    memset(m_messages, 0, sizeof m_messages);
}

CTmcRouteList::CTmcRouteList(const CTmcRouteList &other)
    : m_table(other.m_table), m_isActive(other.m_isActive), m_observer(other.m_observer), m_used(other.m_used),
      m_known(other.m_known), m_delayed(other.m_delayed)
{
    memcpy(m_messages, other.m_messages, sizeof m_messages);
}

void CTmcRouteList::clear()
{
    memset(m_messages, 0, sizeof m_messages);
    m_used = 0;
    m_known = 0;
    m_delayed = 0;
    m_table->clear();
}

void CTmcRouteList::restart()
{
    m_used = 0;
    m_table->moveDone(-1);
}

int CTmcRouteList::commit()
{
    unsigned long long delayed = m_delayed & m_used;
    int result = m_known != m_used || delayed != m_delayed;
    m_known = m_used;
    m_delayed = delayed;
    return result;
}

int CTmcRouteList::isPending()
{
    int result = 0;
    if (m_used != ~0ULL && m_table->isPending())
        result = 1;
    return result;
}

int CTmcRouteList::isDelayed(int index)
{
    return ((1ULL << index) & m_known & m_delayed) != 0;
}

unsigned long long CTmcRouteList::messagesAt(unsigned long long seen, int segment)
{
    return ~seen & m_used & m_table->m_segments[segment].m_messages;
}

void CTmcRouteList::traceUsed(const char *name, unsigned long long before, unsigned long long after, int message,
                              unsigned routeLocation, unsigned location)
{
    unsigned long long changes = after ^ before;
    if (changes) {
        navTrace(&tmcInfo, textUsedChange, name ? name : textEmpty, before, after, changes, message, routeLocation, location);
    }
}

void CTmcRouteList::add(const char *name, int message, int isDelayed, unsigned routeLocation, unsigned location, int index)
{
    m_messages[index] = message;
    unsigned long long bit = 1ULL << index;
    m_known |= bit;
    if (isDelayed)
        m_delayed |= bit;
    else
        m_delayed &= ~bit;
    notify(0, index, message);
    unsigned long long used = bit | m_used;
    traceUsed(name, m_used, used, message, routeLocation, location);
    m_used = used;
    m_known |= used;
}

int CTmcRouteList::allocate(const char *name, int message, int isDelayed, unsigned routeLocation, unsigned location)
{
    if (m_used != ~0ULL) {
        unsigned long long taken = m_used | m_known;
        for (;;) {
            unsigned long long bit = 1;
            for (int i = 0; i < 64; i++, bit <<= 1) {
                if (!(taken & bit)) {
                    add(name, message, isDelayed, routeLocation, location, i);
                    return i;
                }
            }
            if (taken == m_used)
                break;
            taken = m_used;
        }
    }
    return -1;
}

static inline int routePosition(int position)
{
    return position;
}

int CTmcRouteList::setUsed(unsigned long long used, const char *name, int kind)
{
    traceUsed(name, m_used, used, 0, 0, 0);
    unsigned long long changes = m_used ^ used;
    if (changes) {
        int message;
        unsigned long long mask;
        for (int index = routePosition(nextMessage(&message, &mask, -1, changes)); message > 0;
             index = nextMessage(&message, &mask, index, changes))
            notify(kind, index, message);
    }
    m_used = used;
    m_known |= used;
    return changes != 0;
}

int CTmcRouteList::adjust(int position)
{
    int result = m_table->dropPassed(position);
    if (result)
        setUsed(m_table->messages(), textAdjust, 3);
    return result;
}

int CTmcRouteList::rename(int index, int message)
{
    int found = find(message, 1);
    if (found >= 0) {
        navTrace(&tmcError, textRenameExists, message, found, index);
        return 0;
    }
    m_messages[index] = message;
    return 1;
}

int CTmcRouteList::removeMessages(const char *name, unsigned long long messages)
{
    if (m_table->isEmpty())
        return 0;
    return setUsed(m_table->keep(~messages), name, 2);
}

int CTmcRouteList::freeLatest(int position, unsigned long long seen)
{
    if (seen == ~0ULL)
        return 0;
    while (position != m_table->m_end) {
        int last = position;
        unsigned long long before = seen;
        position = CTmcRouteTable::following(position);
        seen |= m_table->m_segments[position].m_messages;
        if (seen == ~0ULL) {
            int result = removeMessages(textFreeLatest, seen ^ before);
            m_table->moveDone(last);
            return result;
        }
    }
    navTrace(&tmcProblem, textFreeLatestFailed);
    return 0;
}

int CTmcRouteList::copyMessages(CTmcRouteList *other)
{
    int isChanged = 0;
    int i;
    unsigned long long bit;
    if (m_known) {
        unsigned long long lost = 0;
        bit = 1;
        for (i = 0; i < 64 && bit <= m_known; i++, bit <<= 1) {
            if (m_used & m_known & bit) {
                int index = other->find(m_messages[i], 1);
                if (index < 0 || ((int)(other->m_known >> index) & 1) == 0)
                    lost |= bit;
            }
        }
        if (lost && removeMessages(textCopyRemove, lost))
            isChanged = 1;
    }
    if (other->m_known) {
        unsigned long long wanted = other->m_known & other->m_used;
        bit = 1;
        commit();
        for (i = 0; hasBoth(i < 64, bit <= wanted); i++, bit <<= 1) {
            if (bit & wanted) {
                int index = find(other->m_messages[i], 1);
                if (index >= 0) {
                    unsigned long long found = 1ULL << index;
                    if (found != bit)
                        navTrace(&tmcProblem, textCopyConflict, index, i, found, bit);
                } else if (!(m_known & bit)) {
                    add(textCopyNew, other->m_messages[i], (other->m_delayed & bit) != 0, 0, 0, i);
                    isChanged = 1;
                } else {
                    navTrace(&tmcProblem, textCopyNotFree, i, bit);
                }
            }
        }
    }
    return isChanged;
}

int CTmcRouteList::remove(int message)
{
    int index = find(message, 1);
    if (index < 0)
        return 0;
    return removeMessages(textRemoveMessage, 1ULL << index);
}

int CTmcRouteList::update(int message, const STmcMessageData *data)
{
    int first = m_table->m_first;
    int last = m_table->previous(m_table->m_end);
    return evaluate(first, last, -1, 0, message, data);
}
