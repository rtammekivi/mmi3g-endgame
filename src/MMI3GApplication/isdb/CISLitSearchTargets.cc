/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: memcpy=0x08049910 */
#include "CISLitSearch.h"

extern "C" char *strcpy(char *target, const char *source);

static inline int isEqual(const CISLitLocation &first, const CISLitLocation &second)
{
    return first.m_block == second.m_block && first.m_index == second.m_index;
}

static inline int isBefore(const CISLitLocation &first, const CISLitLocation &second)
{
    if (first.m_block == second.m_block)
        return (unsigned short)first.m_index < (unsigned short)second.m_index;
    return first.m_block < second.m_block;
}

int CISLitSearch::addTargets()
{
    CISLitSearchEntry &entry = getCurrent();
    if (m_targetIterator.isCrossing() &&
        m_targetIterator.m_index.m_element < 0) {
        addEntry(m_current, m_targetIterator.getLocation(), 4, 1);
        return 1;
    }
    if (m_targetIterator.m_recordType == 4) {
        if (isUnset(m_targetIterator.getFirstTarget()) != 1)
            addEntry(m_current, m_targetIterator.getFirstTarget(), 4, 1);
        if (isUnset(m_targetIterator.getCategory()) != 1) {
            CISLitSearchEntry *child = addEntry(m_current, m_targetIterator.getCategory(), 7, 1);
            if (child) {
                child->m_first.reset();
                CISLitLocation first = m_targetIterator.getCategory();
                CISLitLocation location = m_targetIterator.getLocation();
                if (isBefore(first, location))
                    child->m_last.reset();
                else
                    child->m_last = m_nextLocation;
            }
        }
        if (isUnset(m_targetIterator.getAddress()) != 1)
            addEntry(m_current, m_targetIterator.getAddress(), 6, 1);
        if (isUnset(m_targetIterator.getState()) != 1)
            addEntry(m_current, m_targetIterator.getState(), 16, 5);
        entry.m_area = *m_targetIterator.getTileArea();
        return 1;
    }
    return 0;
}

int CISLitSearch::addLocations(int isSingle)
{
    CISLitSearchEntry &entry = getCurrent();
    entry.m_area = *m_targetIterator.getTileArea();
    addEntry(m_current, m_targetIterator.getLocation(), CISLitSearchEntry::TypeLocation, 0);
    if (!isSingle) {
        if (isUnset(m_targetIterator.getTileStart()) != 1) {
            CISLitLocation tile = m_targetIterator.getTileStart();
            addEntry(m_current, tile, 14, 4);
            addEntry(m_current, tile, 15, 1);
        }
    }
    return 1;
}

int CISLitSearch::readNumber(int index, int *number, CISLitLocation *location)
{
    CISLitSearchEntry &entry = getCurrent();
    if (entry.m_kind == 5) {
        if (m_iterator.m_index.m_element > index)
            m_iterator.rewind();
        while (m_iterator.m_index.m_element < index) {
            if (!m_iterator.parseNext(getList(), 0))
                return 0;
        }
        *number = m_iterator.getElementIndex();
        *location = m_iterator.getElementStart();
        return 1;
    }
    if (entry.m_kind == 4) {
        int characters[250];
        m_iterator.collectNumbers(getList(), characters, 250);
        for (int i = 0; i < 250; i++) {
            if (characters[i]) {
                if (index == 0) {
                    *number = i;
                    *location = entry.m_location;
                    return 1;
                }
                index--;
            }
        }
        return 0;
    }
    if (entry.m_kind == 6) {
        if (index)
            return 0;
        *number = entry.m_firstValue;
        *location = entry.m_target;
        return 1;
    }
    return 0;
}

int CISLitSearch::readCharacter(const unsigned char **text, int *size) const
{
    if (*size <= 0)
        return 0;
    unsigned character = *(*text)++;
    (*size)--;
    if (character > 127) {
        if (getTreeEncoding()) {
            if (*size > 0) {
                character = (character & 7) << 6;
                character |= *(*text)++ & 63;
                (*size)--;
            }
        }
    }
    return character;
}
