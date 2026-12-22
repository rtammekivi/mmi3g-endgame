/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: memcpy=0x08049910 strlen=0x0804cc08 strncmp=0x0804b0cc _ZN14CISLitLocationC1Ev=0x0822c3c6 _ZN14CISLitLocationC1Eit=0x08c9e3b0 */
#include "CISLitSearch.h"

extern "C" unsigned strlen(const char *text);
extern "C" int strncmp(const char *first, const char *second, unsigned size);

static inline int isSet(const void *data) { return data != 0; }

static inline int isEqual(const CISLitLocation &first, const CISLitLocation &second)
{
    return first.m_block == second.m_block && (unsigned short)first.m_index == (unsigned short)second.m_index;
}

static inline int isUnset(const CISLitLocation &location) { return location.m_block < 0; }

int CISLitSearch::enterValue(int type, int value)
{
    int child = findChild(m_current, type);
    if (child < 0)
        return 0;
    CISLitSearchEntry &entry = m_entries[child];
    if (entry.m_total && entry.m_value == value) {
        setCurrent(child);
        return 1;
    }
    if (!openEntry(child, 0))
        return 0;
    if (!search(value, 1))
        return 0;
    return 1;
}

int CISLitSearch::enterText(int type, const char *text)
{
    if (!text)
        return 0;
    int child = findChild(m_current, type);
    if (child < 0)
        return 0;
    CISLitSearchEntry &entry = m_entries[child];
    if (entry.m_total && !compareLitText(entry.m_text, text) && entry.m_link < 0) {
        setCurrent(child);
        return 1;
    }
    if (!openEntry(child, 0))
        return 0;
    if (!searchText(text, strlen(text), 0, 0))
        return 0;
    if (!search(0, 1))
        return 0;
    return 1;
}

void CISLitSearch::restart(int value)
{
    m_amount = 1;
    m_entries[0].reset();
    m_entries[0].m_location = CISLitLocation(0, 0);
    m_entries[0].m_type = 1;
    openEntry(0, 1);
    search(value, 1);
}

int CISLitSearch::enterStreet()
{
    int index = findParent(m_current, 5);
    if (index < 0) {
        index = findParent(m_current, 4);
        if (index < 0) {
            index = findParent(m_current, 21);
            if (index < 0)
                return 0;
        }
    }
    if (!m_entries[index].m_total) {
        setCurrent(index);
        if (!search(0, 0))
            return 0;
    }
    char street[120];
    char suffix[120];
    char city[120];
    CISLitLocation location = m_entries[index].m_previous;
    CISLitLocation last;
    CISLitLocation first;
    if (!readNames(&location, street, suffix, first, &last, city))
        return 0;
    int parent = findParent(index, 2);
    if (parent < 0 || !m_entries[parent].m_total || !isEqual(m_entries[parent].m_previous, last)) {
        restart(0);
        if (!enterText(2, city))
            return 0;
    } else {
        setCurrent(parent);
    }
    if (!enterText(4, street))
        return 0;
    if (suffix[0] && !enterText(5, suffix))
        return 0;
    return 1;
}

const char *CISLitSearch::getFirstText(int *state, int mode, char *prefix, CISLitLocation *last, CISLitLocation *first, char *suffix)
{
    CISLitSearchEntry &entry = getCurrent();
    if (::isUnset(entry.m_location) || !entry.m_kind)
        return 0;
    m_locationIndex = 0;
    CISLitLocation firstLocation;
    CISLitLocation lastLocation;
    const char *text = readText(0, &firstLocation, &lastLocation, mode, prefix, suffix);
    if (isSet(state) & isSet(text))
        *state = getState(&firstLocation);
    if (last)
        *last = lastLocation;
    if (first)
        *first = firstLocation;
    return text;
}

int CISLitSearch::countTexts(int total, int amount, int &position, int &matches, int &texts)
{
    CISLitSearchEntry &entry = getCurrent();
    if (entry.m_kind != 1) {
        position = m_lastIndex;
        matches = m_firstIndex;
        texts = position;
        return 1;
    }
    int filter = entry.m_filter;
    entry.m_filter = 0;
    position = 0;
    matches = 0;
    texts = 0;
    if (total < 0)
        total = m_lastIndex;
    if (amount < 0)
        amount = m_lastIndex;
    int index = 0;
    const char *text = getFirstText(0, 0, 0, 0, 0, 0);
    while (texts < total && position < amount) {
        entry.m_filter = filter;
        if (!text)
            return 0;
        texts++;
        if (isAccepted(&m_rangeIterator)) {
            if (!strncmp(text, entry.m_text, m_position)) {
                if (!matches)
                    index = 1;
                else
                    index++;
                matches++;
                position = index;
            } else {
                index++;
            }
        }
        entry.m_filter = 0;
        text = getNextText(0, 0, 0, 0, 0, 0);
    }
    entry.m_filter = filter;
    return 1;
}

int CISLitSearch::countNumbers()
{
    CISLitSearchEntry &entry = getCurrent();
    if (isStreetSearch()) {
        int index = m_buffer.findSide(entry.m_text, -1, 1);
        if (index == m_buffer.getAmount())
            index = 0;
        m_lastIndex = m_buffer.getAmount() - index;
        entry.m_state = index == 0;
    } else {
        unsigned sides = getSides();
        m_lastIndex = 0;
        for (int i = 0; i <= 14; i++) {
            if (sides & (1 << i))
                m_lastIndex++;
        }
    }
    return m_firstIndex = m_lastIndex;
}
