/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CTmcPositionC1Ev=0x080d4288 */
#include "CGTmcFilters.h"
#include "CHBTrace.h"
#include "CTmcSharedMemory.h"

class CTmcIdList {
public:
    int count() const { return m_count; }
    int &operator[](int index) __asm__("FUN_0806baf8");

private:
    int m_count;
    int m_data[3];
};

extern const CHBTraceInfo g_insertTrace __asm__("d_09a6cb54");
extern const CHBTraceInfo g_eraseTrace __asm__("d_09a6cb60");
extern const char s_true[] __asm__("s_093e78cc");
extern const char s_false[] __asm__("s_093e78d4");
extern const char s_routeFilter[] __asm__("s_093e78dc");
extern const char s_coordFilter[] __asm__("s_093e7968");
extern const char s_noMatch[] __asm__("s_093e7a10");
extern const char s_searching[] __asm__("s_093e7a30");
extern const char s_found[] __asm__("s_093e7a54");
extern const char s_notFound[] __asm__("s_093e7a7c");

CHBString CGTmcRouteFilter::describe(const int &storageId)
{
    CHBString text;
    if (m_memory) {
        int onRoute = 0;
        m_memory->readOnRoute(storageId, onRoute);
        text.format(s_routeFilter, onRoute ? s_true : s_false);
    }
    return text;
}

int CGTmcHasCoordFilter::matches(const int &storageId)
{
    if (!m_memory)
        return 0;
    CTmcPosition position;
    m_memory->readPosition(storageId, 0, position);
    if (position.m_x || position.m_y)
        return 1;
    m_memory->readPosition(storageId, 1, position);
    if (position.m_x || position.m_y)
        return 1;
    return 0;
}

CHBString CGTmcHasCoordFilter::describe(const int &storageId)
{
    CHBString text;
    if (m_memory) {
        CTmcPosition begin;
        CTmcPosition end;
        m_memory->readPosition(storageId, 0, begin);
        m_memory->readPosition(storageId, 1, end);
        text.format(s_coordFilter, begin.m_x, begin.m_y, end.m_x, end.m_y);
    }
    return text;
}

int CGTmcFilter::insert(const int &storageId, int context)
{
    CHBTrace trace(&g_insertTrace);
    int inserted = 0;
    if (matches(storageId)) {
        if (m_accepted && m_accepted->insert(storageId, context))
            inserted = 1;
    } else {
        if (trace.isEnabled(8))
            trace.info(s_noMatch, position(), describe(storageId).c_str());
        if (m_refused && m_refused->insert(storageId, context))
            inserted = 1;
    }
    return inserted;
}

int CGTmcFilter::update(int context)
{
    int updated = 0;
    if (m_accepted)
        updated = m_accepted->update(context);
    if (m_refused)
        updated = (updated | m_refused->update(context)) != 0;
    return updated;
}

void CGTmcFilter::items(int first, int count, CTmcEntryList &result, int context)
{
    int found = 0;
    if (m_accepted && first < m_accepted->count()) {
        int before = result.count();
        m_accepted->items(first, count, result, context);
        found = result.count() - before;
    }
    if (found < count && m_refused && m_accepted)
        m_refused->items(found > 0 ? 0 : first - m_accepted->count(), count - found, result, context);
}

int CGTmcFilter::eraseId(const int &storageId)
{
    CHBTrace trace(&g_eraseTrace);
    trace.info(s_searching, storageId, position());
    int found = find(storageId);
    if (found >= 0) {
        trace.info(s_found, storageId, position(), found);
        return erase(found);
    }
    trace.info(s_notFound, storageId, position());
    return 0;
}

int CGTmcFilter::storageIdAt(int position)
{
    int accepted = m_accepted ? m_accepted->count() : 0;
    int refused = m_refused ? m_refused->count() : 0;
    if (position < accepted)
        return m_accepted ? m_accepted->storageIdAt(position) : 0;
    if (position < accepted + refused)
        return m_refused ? m_refused->storageIdAt(position - accepted) : 0;
    return 0;
}

int CGTmcFilter::stateAt(int position)
{
    unsigned accepted = m_accepted ? m_accepted->count() : 0;
    unsigned refused = m_refused ? m_refused->count() : 0;
    if ((unsigned)position < accepted)
        return m_accepted ? m_accepted->stateAt(position) : 0;
    if ((unsigned)position < accepted + refused)
        return m_refused ? m_refused->stateAt(position - accepted) : 0;
    return 0;
}

bool CGTmcFilter::erase(int position)
{
    int accepted = m_accepted ? m_accepted->count() : 0;
    int refused = m_refused ? m_refused->count() : 0;
    if (position < accepted) {
        if (m_accepted)
            return m_accepted->erase(position);
    } else if (position < accepted + refused) {
        if (m_refused)
            return m_refused->erase(position - accepted);
    }
    return false;
}

int CGTmcFilter::retainAll(CTmcIdList &storageIds)
{
    int erased = 0;
    for (int i = 0; i < count(); i++) {
        int keep = 0;
        for (int j = 0; j < storageIds.count(); j++) {
            if (storageIdAt(i) == storageIds[j]) {
                keep = 1;
                break;
            }
        }
        if (!keep && erase(i)) {
            i--;
            erased = 1;
        }
    }
    return erased;
}
