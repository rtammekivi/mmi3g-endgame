/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: memcpy=0x08049910 strlen=0x0804cc08 strstr=0x0804ae2c */
#include "CISLitSearch.h"

extern "C" unsigned strlen(const char *text);
extern "C" const char *strstr(const char *text, const char *part);
extern const char s_separator[] __asm__("s_09827b24");

static inline int isPresent(int value) { return value >= 0; }
static inline int isMissing(int value) { return value == 0; }

static inline int isPositioned(CISLitDatabaseIterator &iterator, const CISLitLocation &location)
{
    if (!iterator.position(&location, 0, 0))
        return 0;
    if (!iterator.getDisplayText())
        return 0;
    return 1;
}

int CISLitSearch::open(int *index, int mode)
{
    int limit = 10000;
    int i;
    int amount;
    for (i = 0; i < m_amount; i++)
        m_entries[i].m_isHidden = 0;
    i = *index;
    while (isPresent(i) & isPresent(limit)) {
        m_entries[i].m_isHidden = 1;
        i = m_entries[i].m_parent;
        limit--;
    }
    i = *index;
    while (isPresent(i) & isPresent(limit)) {
        m_entries[i].m_isHidden = 1;
        i = m_entries[i].m_origin;
        limit--;
    }
    for (i = 0; i < m_amount; i++) {
        if (m_entries[i].m_total && !m_entries[i].m_isHidden) {
            int link = m_entries[i].m_link;
            if (link >= 0 && m_entries[link].m_isHidden && (mode || link != *index)) {
                amount = i;
                while (amount >= 0 && (isMissing(m_entries[amount].m_isHidden) & isPresent(limit))) {
                    m_entries[amount].m_isHidden = 1;
                    amount = m_entries[amount].m_parent;
                    limit--;
                }
            }
        }
    }
    for (i = 0; i < m_amount; i++) {
        if (m_entries[i].m_isHidden == 1) {
            if (!m_entries[i].m_total)
                m_entries[i].m_childAmount = 0;
            for (amount = 0; amount < m_entries[i].m_childAmount; amount++) {
                int child = m_entries[i].m_children[amount];
                if (!m_entries[child].m_isHidden) {
                    m_entries[child].m_isHidden = -1;
                    m_entries[child].m_childAmount = 0;
                    m_entries[child].m_total = 0;
                }
            }
        }
    }
    for (i = 0, amount = 0; i < m_amount; i++) {
        if (m_entries[i].m_isHidden) {
            if (i != amount) {
                m_entries[amount] = m_entries[i];
                if (*index == i)
                    *index = amount;
                for (int j = 0; j < m_amount; j++) {
                    if (m_entries[j].m_isHidden) {
                        if (m_entries[j].m_parent == i)
                            m_entries[j].m_parent = amount;
                        if (m_entries[j].m_origin == i)
                            m_entries[j].m_origin = amount;
                        if (m_entries[j].m_link == i)
                            m_entries[j].m_link = amount;
                        for (int k = 0; k < m_entries[j].m_childAmount; k++) {
                            if (m_entries[j].m_children[k] == i)
                                m_entries[j].m_children[k] = amount;
                        }
                    }
                }
            }
            amount++;
        }
    }
    m_amount = amount;
    return limit > 0;
}

int CISLitSearch::openEntry(int index, int isNew)
{
    if ((unsigned)index >= EntryAmount)
        return 0;
    if (!openLocation(index))
        return 0;
    if (index + 1 != m_amount) {
        if (isNew) {
            if (!open(&index, 0))
                return 0;
        }
    }
    CISLitSearchEntry *entry = &m_entries[index];
    if (!positionCurrent(&entry->m_location))
        return 0;
    entry->m_childAmount = 0;
    entry->m_value = 0;
    entry->m_text[0] = 0;
    entry->m_total = 0;
    entry->m_link = -1;
    entry->m_isRestricted = 0;
    entry->m_state = 1;
    entry->m_isFinished = 0;
    m_position = 0;
    m_number = -1;
    switch (entry->m_filter) {
    case 1: {
        int parent = findParent(entry->m_parent, CISLitSearchEntry::TypeStreet);
        if (parent >= 0)
            setNumber(m_entries[parent].m_text, entry);
        break;
    }
    case 2:
        if (entry->m_parent >= 0 && m_entries[entry->m_parent].m_kind == 4)
            m_number = m_entries[entry->m_parent].m_value;
        break;
    }
    setCurrent(index);
    switch (entry->m_kind) {
    case 0:
        if (entry->m_type == CISLitSearchEntry::TypePoi) {
            m_firstIndex = 0;
            m_lastIndex = m_iterator.m_textAmount ? m_iterator.m_firstElement : 0;
            m_textIndex = -1;
        } else {
            m_firstIndex = 0;
            m_lastIndex = 0;
            m_textIndex = -1;
        }
        break;
    case 2:
        m_firstIndex = m_isStreet ? m_buffer.getAmount() : 0;
        m_lastIndex = m_firstIndex;
        m_textIndex = 0;
        break;
    case 3:
        m_lastIndex = m_firstIndex = m_indexBuffer.getSize();
        m_textIndex = 0;
        break;
    case 6:
    case 7:
        m_firstIndex = 1;
        m_lastIndex = 1;
        m_textIndex = 0;
        break;
    default:
        m_firstIndex = m_iterator.m_recordType == CISLitIterator::RecordCrossingEnd ? m_iterator.m_firstElement : m_iterator.m_index.m_text;
        m_lastIndex = m_firstIndex;
        m_textIndex = 0;
        break;
    }
    if (m_lastIndex > 65535)
        entry->m_resultAmount = 65535;
    else
        entry->m_resultAmount = m_lastIndex;
    switch (entry->m_amount) {
    case 1: {
        int parent = entry->m_parent;
        while (parent >= 0 && m_entries[parent].m_type != 3)
            parent = m_entries[parent].m_parent;
        entry->m_amount = 0;
        if (parent < 0)
            break;
        int size = strlen(m_entries[parent].m_text);
        if (findParent(index, 20) >= 0 && findParent(index, 2) < 0) {
            const char *end = strstr(m_entries[parent].m_text, s_separator);
            if (end)
                size = end - m_entries[parent].m_text;
        }
        if (searchText(m_entries[parent].m_text, size, 0, 0))
            search(0, 1);
        entry->m_location = entry->m_previous;
        return openEntry(index, isNew);
    }
    case 2:
        if (!isPositioned(m_targetIterator, entry->m_location))
            return 0;
        break;
    }
    return 1;
}
