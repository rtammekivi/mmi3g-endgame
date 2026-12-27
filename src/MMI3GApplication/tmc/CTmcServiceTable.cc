/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin-memset */
/* asmtree-syms: memset=0x0804b7cc memcpy=0x08049910 */
#pragma interface
#include "CTmcServiceTable.h"
#include "tmcTrace.h"

extern const char textOpen[] __asm__("s_09431c38");
extern const char textCleared[] __asm__("s_09431c00");
extern const char textVerified[] __asm__("s_09431c20");
extern const char textRevoke[] __asm__("s_09431c44");
extern const char textClearEntry[] __asm__("s_09431c64");
extern const char textRemove[] __asm__("s_09431c80");
extern const char textNoFreeEntry[] __asm__("s_09431c9c");
extern const char textAllocated[] __asm__("s_09431cbc");

extern "C" void *memset(void *destination, int value, unsigned size);

void CTmcServiceTable::clear()
{
    unsigned i;
    m_entries[0].m_next = 17;
    for (i = 17; i <= 63; i++) {
        m_entries[i].m_key = 0;
        m_entries[i].m_next = i + 1;
    }
    m_entries[63].m_next = 0;
    for (i = 1; i <= 16; i++) {
        m_entries[i].m_key = 0;
        m_entries[i].m_next = 0;
    }
}

int CTmcServiceTable::isChain(char *used, int index)
{
    unsigned count = 0;
    while (isBoth(index != 0, count <= 63)) {
        if (index > 63)
            return 0;
        if (used[index])
            return 0;
        used[index] = 1;
        count++;
        index = m_entries[index].m_next;
    }
    return index == 0;
}

int CTmcServiceTable::isConsistent(unsigned index)
{
    if (m_entries[index].m_next && !m_entries[index].m_key)
        return 0;
    if (!m_entries[index].m_key)
        return 1;
    for (unsigned i = index; i; i = m_entries[i].m_next) {
        if (hash(m_entries[i].m_key) != index)
            return 0;
        if (isBoth(i != index, i <= 16))
            return 0;
        for (unsigned j = m_entries[i].m_next; j; j = m_entries[j].m_next) {
            if (m_entries[i].m_key == m_entries[j].m_key)
                return 0;
        }
    }
    return 1;
}

static inline int isAbove(unsigned value, unsigned limit)
{
    return value > limit;
}

int CTmcServiceTable::verify()
{
    char used[64];
    memset(used, 0, sizeof(used));
    used[0] = 1;
    unsigned i;
    int isBad = isChain(used, m_entries[0].m_next) ^ 1;
    for (i = 1; !isBad && !isAbove(i, 16); i++)
        isBad = isChain(used, i) ^ 1;
    for (i = 0; !isBad && !isAbove(i, 63); i++)
        isBad = !used[i];
    for (i = 1; !isBad && !isAbove(i, 16); i++)
        isBad = isConsistent(i) ^ 1;
    int isValid = isBad ^ 1;
    if (isBad) {
        navTrace(&tmcNotice, textCleared);
        clear();
    } else {
        navTrace(&tmcNotice, textVerified);
    }
    return isValid;
}

void CTmcServiceTable::open(STmcServiceEntry *entries, int isNew)
{
    navTrace(&tmcInfo, textOpen);
    m_entries = entries;
    if (entries) {
        if (isNew)
            clear();
        else
            verify();
    }
}

unsigned CTmcServiceTable::find(unsigned key)
{
    if (isEither(m_entries == 0, key == 0))
        return 0;
    for (unsigned i = hash(key); i; i = m_entries[i].m_next) {
        if (m_entries[i].m_key == key)
            return i;
    }
    return 0;
}

int STmcServiceEntry::revoke()
{
    navTrace(&tmcInfo, textRevoke, m_country, m_table, m_service);
    if (isUsed() && m_encryption >= 0) {
        m_encryption = -1;
        m_time = 0;
        return 1;
    }
    return 0;
}

int CTmcServiceTable::clearEntry(unsigned index)
{
    if (isEither(m_entries == 0, index == 0) || index > 63)
        return 0;
    navTrace(&tmcDebug, textClearEntry, m_entries[index].m_country, m_entries[index].m_table,
             m_entries[index].m_service);
    m_entries[index].m_country = 0;
    m_entries[index].m_table = 0;
    m_entries[index].m_service = -1;
    m_entries[index].m_number = -1;
    m_entries[index].m_encryption = -1;
    m_entries[index].m_zone = 0;
    m_entries[index].m_time = 0;
    memset(m_entries[index].m_data, 0, sizeof(m_entries[index].m_data));
    return 1;
}

int CTmcServiceTable::remove(unsigned index)
{
    if (isEither(m_entries == 0, index == 0) || index > 63)
        return 0;
    navTrace(&tmcInfo, textRemove, m_entries[index].m_country, m_entries[index].m_table,
             m_entries[index].m_service);
    unsigned i;
    if (index <= 16) {
        i = m_entries[index].m_next;
        if (i) {
            m_entries[index] = m_entries[i];
            m_entries[i].m_key = 0;
            m_entries[i].m_next = m_entries[0].m_next;
            m_entries[0].m_next = i;
        } else {
            m_entries[index].m_key = 0;
            m_entries[index].m_next = 0;
        }
    } else {
        for (i = hash(m_entries[index].m_key); i;) {
            unsigned next = m_entries[i].m_next;
            if (next == index) {
                m_entries[i].m_next = m_entries[next].m_next;
                m_entries[next].m_key = 0;
                m_entries[next].m_next = m_entries[0].m_next;
                m_entries[0].m_next = next;
                return 1;
            }
            i = next;
        }
    }
    return 0;
}

int CTmcServiceTable::removeOldest(unsigned index)
{
    unsigned oldest = 0;
    for (unsigned i = 1; i <= 63; i++) {
        if (m_entries[i].m_key) {
            if (i <= 16 && isBoth(m_entries[i].m_next == 0, i != index))
                continue;
            if (!oldest || m_entries[i].m_time < m_entries[oldest].m_time)
                oldest = i;
        }
    }
    return remove(oldest);
}

unsigned CTmcServiceTable::allocate(unsigned key)
{
    if (isEither(m_entries == 0, key == 0))
        return 0;
    unsigned first = hash(key);
    unsigned index;
    unsigned count = 0;
    do {
        count++;
        if (count == 2 && !removeOldest(first)) {
            navTrace(&tmcInfo, textNoFreeEntry);
            return 0;
        }
        index = first;
        if (m_entries[first].m_key) {
            index = m_entries[0].m_next;
            if (index) {
                m_entries[0].m_next = m_entries[index].m_next;
                m_entries[index].m_next = 0;
            }
        }
    } while (isBoth(index == 0, count <= 1));
    if (index) {
        m_entries[index].m_key = key;
        m_entries[index].m_next = 0;
        m_entries[index].m_country = 0;
        m_entries[index].m_table = 0;
        m_entries[index].m_service = -1;
        m_entries[index].m_number = -1;
        m_entries[index].m_encryption = -1;
        m_entries[index].m_zone = 0;
        m_entries[index].m_time = 0;
        memset(m_entries[index].m_data, 0, sizeof(m_entries[index].m_data));
        if (index > 16) {
            m_entries[index].m_next = m_entries[first].m_next;
            m_entries[first].m_next = index;
        }
    }
    navTrace(&tmcDebug, textAllocated, index);
    return index;
}
