/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: strcpy=0x08048cd0 strcmp=0x0804bcd4 memcpy=0x08049910 _ZN14CISLitLocationC1Ev=0x0822c3c6 */
#include "CISLitSearch.h"

extern "C" char *strcpy(char *target, const char *source);
extern "C" int strcmp(const char *first, const char *second);

static inline int isPresent(int value) { return value != 0; }

static inline int isValid(int index) { return index >= 0; }

static inline int isEnd(int type) { return type == CISLitIterator::RecordCrossingEnd; }

static inline int isTextOpen(const CISLitIterator &iterator) { return iterator.hasIndex() && !isEnd(iterator.m_recordType); }

static inline int isSame(const CISLitLocation &first, const CISLitLocation &second)
{
    return first.m_block == second.m_block && (unsigned short)first.m_index == (unsigned short)second.m_index;
}

int CISLitSearch::enterTarget(int isKept)
{
    CISLitSearchEntry &entry = getCurrent();
    int index = m_current;
    int district = findParent(index, 3);
    int city = findParent(index, 2);
    bool hasDistrict = false;
    if (district >= 0 && findParent(district, 7) >= 0)
        hasDistrict = true;
    char name[CISLitSearchEntry::TextSize];
    char crossing[CISLitSearchEntry::TextSize];
    char number[CISLitSearchEntry::TextSize];
    char street[CISLitSearchEntry::TextSize];
    char suffix[CISLitSearchEntry::TextSize];
    char cityName[CISLitSearchEntry::TextSize];
    CISLitLocation location = m_targetIterator.getLocation();
    CISLitLocation previous;
    CISLitLocation first;
    CISLitLocation last;
    CISLitLocation position;
    crossing[0] = 0;
    number[0] = 0;
    street[0] = 0;
    suffix[0] = 0;
    name[0] = 0;
    cityName[0] = 0;
    if (m_targetIterator.isRange()) {
        strcpy(name, entry.m_text);
        if (!positionTarget(&entry.m_location))
            return 0;
        CISLitLocation start = m_targetIterator.getTextStart();
        if (!positionTarget(&start))
            return 0;
        if (m_targetIterator.isCrossing() && m_targetIterator.m_index.m_element >= 0) {
            if (district >= 0) {
                strcpy(number, m_entries[district].m_text);
                if (!m_targetIterator.getElementAmount())
                    return 0;
                start = m_targetIterator.getTextStart();
            }
        }
        if (!readNames(&start, street, suffix, first, &last, city >= 0 ? 0 : cityName))
            return openTarget(location);
    } else if (m_targetIterator.isCrossing() && m_targetIterator.m_index.m_element >= 0) {
        previous = location;
        previous.m_index = m_targetIterator.m_index.m_element + previous.m_index + 1;
        location = m_targetIterator.getElementStart();
        strcpy(name, getRecordText(&m_targetIterator));
        if (!m_targetIterator.getElementAmount())
            return 0;
        CISLitLocation parent = m_targetIterator.getTextStart();
        if (positionTarget(&parent) != 1)
            return 0;
        if (isTextOpen(m_targetIterator) && m_targetIterator.m_index.m_element >= 0) {
            char text[CISLitSearchEntry::TextSize];
            const char *source = getRecordText(&m_targetIterator);
            strcpy(text, source);
            if (!m_targetIterator.getElementAmount())
                return 0;
            CISLitLocation record = m_targetIterator.getLocation();
            CISLitLocation start = m_targetIterator.getTextStart();
            if (positionTarget(&start) != 1)
                return 0;
            if (isSame(record, m_targetIterator.getPostalCode())) {
                strcpy(number, text);
                crossing[0] = 0;
            } else if (isSame(record, m_targetIterator.getCategory())) {
                strcpy(crossing, name);
                strcpy(name, text);
                number[0] = 0;
            } else {
                return openTarget(location);
            }
        } else {
            crossing[0] = 0;
            number[0] = 0;
        }
        position = m_targetIterator.getLocation();
        if (!readNames(&position, street, suffix, first, &last, city >= 0 ? 0 : cityName))
            return openTarget(location);
    } else {
        return openTarget(location);
    }
    if ((isPresent(number[0]) & isValid(district)) && !hasDistrict && findChild(district, 4) >= 0) {
        setCurrent(district);
        if (!enterText(4, street) || strcmp(getCurrent().m_text, street)) {
            setCurrent(city);
            if (!enterText(4, street))
                return openTarget(location);
            if (suffix[0] && !enterText(5, suffix))
                return openTarget(location);
        }
        if (!enterText(7, name))
            return openTarget(location);
        int parent = findParent(index, 9);
        if (parent >= 0 && findChild(m_current, 9) >= 0) {
            if (!enterText(9, m_entries[parent].m_text))
                return 0;
        }
        parent = findParent(index, 10);
        if (parent >= 0 && findChild(m_current, 10) >= 0) {
            if (!enterText(10, m_entries[parent].m_text))
                return 0;
        }
        copyChildren(index);
        if (!isKept)
            setCurrent(index);
        return 1;
    }
    if (city < 0) {
        int parent = findParent(index, 20);
        if (parent < 0 || (parent = m_entries[parent].m_parent) < 0) {
            if (cityName[0] && m_amount > 0 && m_current == 0) {
                setCurrent(0);
                if (!search(0, 1) || !enterText(2, cityName))
                    return openTarget(location);
                city = m_current;
            } else {
                return openTarget(location);
            }
        } else {
            city = parent;
            setCurrent(parent);
            if (!enterText(2, cityName))
                return openTarget(location);
        }
    } else {
        setCurrent(city);
    }
    bool isDistrict = false;
    if (district >= 0 && hasDistrict) {
        if (!enterText(3, m_entries[district].m_text))
            return openTarget(location);
        district = m_current;
        if (street[0] && findChild(district, 4) < 0)
            setCurrent(city);
        else
            isDistrict = true;
    }
    int start = m_current;
    if (!enterText(4, street) || compareLitText(getCurrent().m_text, street)) {
        if (isDistrict && city >= 0) {
            setCurrent(city);
            start = m_current;
            if (!enterText(4, street) || compareLitText(getCurrent().m_text, street))
                return openTarget(location);
            isDistrict = false;
        } else {
            return openTarget(location);
        }
    }
    if (suffix[0] && !isDistrict) {
        if (!enterText(5, suffix))
            return openTarget(location);
    }
    if (entry.m_kind == 7 && entry.m_type == 4 && compareLitText(entry.m_text, street)) {
        if (enterLinkedName(entry.m_text) == -1) {
            setCurrent(start);
            if (!enterText(4, street))
                return openTarget(location);
            if (suffix[0] && !enterText(5, suffix))
                return openTarget(location);
        }
    }
    if (!enterText(7, name))
        return openTarget(location);
    int child = findChild(m_current, 8);
    if (child >= 0 && !crossing[0] && number[0] && !isDistrict && hasDistrict)
        strcpy(crossing, number);
    if (crossing[0]) {
        if (child >= 0) {
            if (!enterText(8, crossing))
                return 0;
        }
    }
    int parent = findParent(index, 9);
    if (parent >= 0 && findChild(m_current, 9) >= 0) {
        strcpy(crossing, m_entries[parent].m_text);
        swapLitTextWords(crossing, m_hasNext);
        if (!enterText(9, crossing))
            return 0;
    }
    parent = findParent(index, 10);
    if (parent >= 0 && findChild(m_current, 10) >= 0) {
        if (!enterText(10, m_entries[parent].m_text))
            return 0;
    }
    if (m_nextIndex && findParent(index, 4) < 0) {
        CISLitSearchEntry *added = addEntry(m_current, first, 4, 7);
        if (added) {
            added->m_amount = 2;
            added->m_previous = previous;
        }
    }
    if (index)
        copyChildren(index);
    if (!isKept)
        setCurrent(index);
    return 1;
}
