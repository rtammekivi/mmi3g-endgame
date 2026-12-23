/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: memcpy=0x08049910 _ZN14CISLitLocationC1Ev=0x0822c3c6 _ZGVZN12CISLitSearch15enterLinkedNameEPKcE9locations=0x09d0b084 _ZZN12CISLitSearch15enterLinkedNameEPKcE9locations=0x09d0b08c */
#include "CISLitSearch.h"

static inline int isSame(int first, int second) { return second == first; }

static inline int isEqual(const CISLitLocation &first, const CISLitLocation &second)
{
    return first.m_block == second.m_block && isSame(first.m_index, second.m_index);
}

static inline int isMissing(const CISLitLocation &location) { return location.m_block < 0; }

static inline int openNextText(CISLitDatabaseIterator &iterator)
{
    if (!CISLitSearch::isUnset(iterator.getNextText())) {
        CISLitLocation location = iterator.getNextText();
        if (iterator.position(&location, 0, 0) && iterator.m_recordType == 3 && iterator.m_categoryAmount)
            return 1;
    }
    return 0;
}

int CISLitSearch::enterLinkedName(const char *text)
{
    CISLitSearchEntry &entry = getCurrent();
    if ((unsigned)(entry.m_type - 4) > 1 || isMissing(entry.m_previous))
        return 0;
    int parent = findParent(m_current, 2);
    if (parent < 0) {
        parent = findParent(m_current, 20);
        if (parent < 0)
            return 0;
    }
    if (!m_targetIterator.position(&entry.m_previous, 0, 0) || m_targetIterator.m_recordType != 3)
        return 0;
    static CISLitLocation locations[64];
    locations[0] = entry.m_previous;
    int amount = 1;
    if (!m_targetIterator.m_categoryAmount) {
        if (!openNextText(m_targetIterator))
            return 0;
        amount = 2;
        locations[1] = m_targetIterator.getLocation();
    }
    CISLitLocation first = m_targetIterator.getNextText();
    CISLitLocation next = first;
    while (!isMissing(next) && amount <= 63) {
        locations[amount++] = next;
        if (!m_targetIterator.position(&next, 0, 0) || m_targetIterator.m_recordType != 3 || m_targetIterator.m_categoryAmount)
            break;
        next = m_targetIterator.getHouseNumber();
        if (isMissing(next) || isEqual(next, first))
            break;
    }
    setCurrent(parent);
    if (!enterText(4, text) || compareLitText(getCurrent().m_text, text) || isMissing(getCurrent().m_previous))
        return -1;
    if (containsLitLocation(&getCurrent().m_previous, locations, amount))
        return 1;
    int current = m_current;
    int child = findChild(current, 5);
    if (child < 0 || !openEntry(child, 0))
        return -1;
    CISLitLocation location;
    const char *name = getFirstText(0, 0, 0, 0, &location, 0);
    while (name) {
        if (containsLitLocation(&location, locations, amount)) {
            setCurrent(current);
            if (!enterText(5, name))
                return -1;
            return 1;
        }
        name = getNextText(0, 0, 0, 0, &location, 0);
    }
    return -1;
}
