/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: strcpy=0x08048cd0 atoi=0x0804c9d8 */
#include "CISLitSearchPool.h"

extern "C" char *strcpy(char *target, const char *source);
extern "C" int atoi(const char *text);
extern const char s_noName[] __asm__("s_09827a80");

static inline int isGreater(int first, int second) { return first > second; }
static inline int isTrue(int value)
{
    if (value)
        return 1;
    return 0;
}

static inline int isMissing(const void *data) { return data == 0; }

int CISLitSearchSlot::openNextText(CISLitSearchPool *pool)
{
    if (advance()) {
        const char *text = m_search.readText(m_index, &m_first, &m_last, 0, 0, 0);
        if (text) {
            strcpy(m_text, m_prefix);
            appendLitText(m_text, text);
            m_state = m_search.getState(&m_first);
            m_isDuplicate = 0;
            return 1;
        }
    }
    m_index = -1;
    return 0;
}

int CISLitSearchPool::openTexts(CISLitColumns *columns, int amount)
{
    int i;
    int isSorted = columns->isSorted();
    for (i = 0; i < SlotAmount && m_slots[i]; i++) {
        if (m_slots[i]->m_isUsed && m_slots[i]->m_isActive) {
            m_slots[i]->m_index = 0;
            if (!m_slots[i]->openNextText(isSorted ? this : 0))
                m_slots[i]->m_index = -1;
        } else {
            m_slots[i]->m_index = -1;
        }
    }
    int count = 0;
    CISLitSearchSlot *last = 0;
    for (int n = 0; n < amount; n++) {
        if (last && !last->openNextText(isSorted ? this : 0))
            last->m_index = -1;
        CISLitSearchSlot *best = 0;
        for (i = 0; i < SlotAmount && m_slots[i]; i++) {
            if (m_slots[i]->m_isUsed && m_slots[i]->m_isActive && m_slots[i]->m_index >= 0) {
                int order = 0;
                if (best)
                    order = compareLitText(m_slots[i]->m_text, best->m_text);
                if (isMissing(best) | isGreater(order, 0)) {
                    best = m_slots[i];
                } else if (!isMissing(best) & (order == 0)) {
                    best->m_isDuplicate = 1;
                    m_slots[i]->m_isDuplicate = 1;
                }
            }
        }
        if (!best)
            break;
        if (m_database && m_database->isCancelled())
            break;
        last = best;
        count++;
    }
    if (last && (int)columns->m_type <= 33)
        strcpy(columns->m_columns[columns->m_type].m_text, last->m_text);
    releaseFinished();
    return prepare(columns, 0) ? count : 0;
}

int CISLitSearchPool::searchName(const CISLitColumns *columns, int x, int y, CISLitPoiHandler *handler)
{
    if (!prepare(columns, 0))
        return 0;
    CISLitSearchSlot *active = getActive();
    if (!active)
        return 0;
    const char *text = 0;
    int column = columns->getLastUsed(columns->m_type);
    if (column >= 9 && column <= 17 && atoi(columns->m_columns[column].m_text) == 16)
        text = columns->m_columns[column - 1].m_text;
    return active->m_search.searchName(x, y, text, handler);
}

int CISLitSearchPool::openLocation(const CISLitLocation *location, CISLitColumns *columns)
{
    release();
    CISLitSearchSlot *slot = openSlot(s_noName);
    if (!slot)
        return 0;
    slot->m_isActive = 1;
    slot->m_search.restart(columns->m_number);
    if (!slot->m_search.hasNames(location))
        return 0;
    return fillColumns(slot, columns, 1);
}

int CISLitSearchPool::openStreet(CISLitColumns *columns)
{
    if (!prepare(columns, 1))
        return 0;
    CISLitSearchSlot *active = getActive();
    if (!active)
        return 0;
    if (!active->m_search.enterStreet())
        return 0;
    return fillColumns(active, columns, 1);
}
