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

int CISLitSearch::readTarget()
{
    CISLitSearchEntry &entry = getCurrent();
    addEntry(m_current, m_targetIterator.getLocation(), CISLitSearchEntry::TypeLocation, 0);
    if (m_targetIterator.m_recordType == CISLitIterator::RecordLastRange) {
        if (m_targetIterator.hasRanges()) {
            CISLitSearchEntry *numbers = addEntry(m_current, m_targetIterator.getLocation(), CISLitSearchEntry::TypeStreet, CISLitSearchEntry::KindRange);
            if (numbers) {
                numbers->m_firstValue = m_targetIterator.getLowestNumber();
                numbers->m_lastValue = m_targetIterator.getHighestNumber();
            }
        }
        if (m_targetIterator.m_index.m_text > 0) {
            CISLitSearchEntry *crossings = addEntry(m_current, m_targetIterator.getLocation(), CISLitSearchEntry::TypeCrossing, 3);
            if (crossings) {
                crossings->m_firstValue = m_targetIterator.m_index.m_text;
                crossings->m_lastValue = m_targetIterator.m_index.m_text;
            }
        }
        entry.m_area = *m_targetIterator.getTileArea();
    } else if (m_targetIterator.m_recordType == CISLitIterator::RecordFirstRange) {
        CISLitSearchEntry *numbers = 0;
        CISLitSearchEntry *crossings = 0;
        int amount = 0;
        entry.m_area.reset();
        for (CISLitDatabaseIterator *iterator = getFirstRange(&m_targetIterator); iterator; iterator = getNextRange(&m_targetIterator)) {
            if (iterator->hasRanges()) {
                if (!numbers) {
                    numbers = addEntry(m_current, m_targetIterator.getLocation(), CISLitSearchEntry::TypeStreet, CISLitSearchEntry::KindRange);
                    if (numbers) {
                        numbers->m_firstValue = iterator->getLowestNumber();
                        numbers->m_lastValue = iterator->getHighestNumber();
                    }
                } else {
                    if (numbers->m_firstValue > iterator->getLowestNumber())
                        numbers->m_firstValue = iterator->getLowestNumber();
                    if (numbers->m_lastValue < iterator->getHighestNumber())
                        numbers->m_lastValue = iterator->getHighestNumber();
                }
            }
            if (iterator->m_index.m_text > 0) {
                if (!crossings)
                    crossings = addEntry(m_current, m_targetIterator.getLocation(), CISLitSearchEntry::TypeCrossing, 3);
                if (crossings) {
                    if (crossings->m_firstValue < iterator->m_index.m_text)
                        crossings->m_firstValue = iterator->m_index.m_text;
                    crossings->m_lastValue += iterator->m_index.m_text;
                }
            }
            const CISLitArea *area = iterator->getTileArea();
            if (!amount || area->m_lower.m_x < entry.m_area.m_lower.m_x)
                entry.m_area.m_lower.m_x = area->m_lower.m_x;
            if (!amount || area->m_lower.m_y < entry.m_area.m_lower.m_y)
                entry.m_area.m_lower.m_y = area->m_lower.m_y;
            if (!amount || area->m_upper.m_x > entry.m_area.m_upper.m_x)
                entry.m_area.m_upper.m_x = area->m_upper.m_x;
            if (!amount || area->m_upper.m_y > entry.m_area.m_upper.m_y)
                entry.m_area.m_upper.m_y = area->m_upper.m_y;
            if (!amount) {
                entry.m_area.m_position.m_x = area->m_position.m_x;
                entry.m_area.m_position.m_y = area->m_position.m_y;
            }
            amount++;
        }
    }
    m_firstIndex = m_lastIndex = entry.m_childAmount - 1;
    return 1;
}

int CISLitSearch::addTargetDetails(int isDetailed)
{
    CISLitSearchEntry &entry = getCurrent();
    int origin = -1;
    if (isDetailed) {
        int parent = entry.m_origin;
        if (parent >= 0) {
            CISLitSearchEntry &target = m_entries[parent];
            if (target.m_type == 3)
                origin = parent;
        }
    }
    entry.m_firstValue = m_targetIterator.m_categoryAmount ? 8 : 9;
    entry.m_area = *m_targetIterator.getTileArea();
    if (origin >= 0 && entry.m_resultAmount == 1) {
        if (m_entries[origin].m_area.isRectangle()) {
            if (m_entries[origin].m_area.contains(entry.m_area.m_position.m_x, entry.m_area.m_position.m_y)) {
                entry.m_area.m_lower.m_x = m_entries[origin].m_area.m_lower.m_x;
                entry.m_area.m_lower.m_y = m_entries[origin].m_area.m_lower.m_y;
                entry.m_area.m_upper.m_x = m_entries[origin].m_area.m_upper.m_x;
                entry.m_area.m_upper.m_y = m_entries[origin].m_area.m_upper.m_y;
            } else {
                entry.m_area = m_entries[origin].m_area;
            }
        }
    }
    if (isUnset(m_targetIterator.getCategory()) != 1) {
        CISLitSearchEntry *category = addEntry(m_current, m_targetIterator.getCategory(), 7, 1);
        if (category) {
            if (isDetailed && isUnset(m_targetIterator.getPostalCode()) != 1) {
                category->m_amount = 1;
                category->m_location = m_targetIterator.getPostalCode();
                category->m_previous = m_targetIterator.getCategory();
            } else {
                category->m_first = m_targetIterator.getBrand();
                category->m_last = m_targetIterator.getPhoneText();
            }
        }
    }
    if (origin >= 0 && entry.m_resultAmount == 1) {
        int child = findChild(origin, 6);
        if (child >= 0)
            addEntry(m_current, m_entries[child].m_location, 6, 1);
    } else if (isUnset(m_targetIterator.getAddress()) != 1) {
        addEntry(m_current, m_targetIterator.getAddress(), 6, 1);
    }
    if (m_targetIterator.m_index.m_text > 0)
        addEntry(m_current, m_targetIterator.getLocation(), 11, 5);
    if (origin >= 0 && entry.m_resultAmount == 1) {
        int child = findChild(origin, CISLitSearchEntry::TypeName);
        if (child >= 0)
            addEntry(m_current, m_entries[child].m_location, CISLitSearchEntry::TypeName, 5);
    } else if (isUnset(m_targetIterator.getState()) != 1) {
        addEntry(m_current, m_targetIterator.getState(), CISLitSearchEntry::TypeName, 5);
    }
    if (entry.m_area.m_position.m_x || entry.m_area.m_position.m_y || !entry.m_childAmount)
        addEntry(m_current, m_targetIterator.getLocation(), CISLitSearchEntry::TypeLocation, 0);
    return 1;
}
