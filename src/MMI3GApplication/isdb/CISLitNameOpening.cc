/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: memcpy=0x08049910 strcpy=0x08048cd0 _ZN14CISLitLocationC1Ev=0x0822c3c6 */
#include "CISLitSearch.h"

extern "C" char *strcpy(char *target, const char *source);

static inline int isSame(int first, int second) { return second == first; }

static inline int isAt(int first, int second) { return first == second; }

static inline int isEqual(const CISLitLocation &first, const CISLitLocation &second)
{
    return first.m_block == second.m_block && (unsigned short)first.m_index == (unsigned short)second.m_index;
}

static inline int isUnset(const CISLitLocation &location) { return location.m_block < 0; }

static inline int isInvalid(int value) { return value < 0; }

static inline int isTextOpen(const CISLitIterator &iterator) { return iterator.hasIndex() && iterator.m_recordType != CISLitIterator::RecordCrossingEnd; }

static inline int isSet(const CISLitLocation &location) { return location.m_block >= 0; }

static inline int restoreTarget(CISLitSearch *search, const CISLitLocation *location)
{
    return search->positionTarget(location) && search->addLocations(0);
}

int CISLitSearch::openName(int isFirst, int mode)
{
    int current = m_current;
    CISLitSearchEntry &entry = getCurrent();
    entry.m_area = *m_targetIterator.getTileArea();
    int numberIndex = -1;
    int index = -1;
    int cityIndex = -1;
    int level = 5;
    if (mode) {
        index = entry.m_parent;
        while (index >= 0 && (unsigned)(m_entries[index].m_type - 16) <= 2)
            index = m_entries[index].m_parent;
        if (index < 0)
            return 0;
        switch (m_entries[index].m_type) {
        case 1:
            level = 0;
            break;
        case 20:
            level = 1;
            break;
        case 2:
            level = 2;
            cityIndex = index;
            break;
        case 4:
        case 5:
            level = 3;
            numberIndex = index;
            cityIndex = findParent(index, 2);
            if (cityIndex < 0) {
                int root = findParent(index, 20);
                level = 1;
                if (root < 0)
                    return 0;
            }
            break;
        case 3:
            level = 4;
            cityIndex = findParent(index, 2);
            if (cityIndex < 0) {
                int root = findParent(index, 20);
                level = 1;
                if (root < 0)
                    return 0;
            }
            break;
        default:
            return 0;
        }
    }
    char city[120];
    char street[120];
    char suffix[120];
    char name[120];
    city[0] = 0;
    street[0] = 0;
    suffix[0] = 0;
    name[0] = 0;
    if (cityIndex >= 0)
        strcpy(city, m_entries[cityIndex].m_text);
    if (numberIndex >= 0)
        strcpy(street, m_entries[numberIndex].m_text);
    strcpy(name, m_targetIterator.getDisplayText());
    CISLitLocation start = m_targetIterator.getLocation();
    int value = m_targetIterator.m_firstTile;
    CISLitLocation text = m_targetIterator.getTextStart();
    if (isInvalid(text.getBlock()))
        return addLocations(0);
    if (!m_targetIterator.position(&text, 0, 0))
        return 0;
    CISLitLocation target;
    if (isSame(m_targetIterator.m_recordType, 3) || isSame(m_targetIterator.m_recordType, 2)) {
        target = text;
        text = start;
    } else {
        if (!isTextOpen(m_targetIterator) || m_targetIterator.m_index.m_element < 0 || !m_targetIterator.getElementAmount())
            return 0;
        target = m_targetIterator.getTextStart();
    }
    CISLitLocation cityLocation;
    CISLitLocation streetLocation;
    if (!readNames(&target, street, suffix, streetLocation, &cityLocation, cityIndex >= 0 ? 0 : city))
        return restoreTarget(this, &start);
    if (cityIndex >= 0) {
        if (!isEqual(m_entries[cityIndex].m_previous, cityLocation)) {
            if (readNames(&target, street, suffix, streetLocation, &cityLocation, city))
                cityIndex = -1;
        }
    }
    if (cityIndex < 0 || findParent(index, 20) >= 0) {
        if (index >= 0) {
            cityIndex = findParent(index, 2);
            if (findParent(index, 20) >= 0) {
                index = findParent(index, 1);
                cityIndex = -1;
            }
        }
        if (cityIndex >= 0)
            setCurrent(m_entries[cityIndex].m_parent);
        else if (index >= 0)
            setCurrent(index);
        else if (m_amount > 0)
            setCurrent(0);
        else
            restart(0);
        if (!enterText(2, city))
            return restoreTarget(this, &start);
        numberIndex = -1;
    } else {
        setCurrent(cityIndex);
    }
    int openLevel = 2;
    if (numberIndex < 0) {
        if (streetLocation.getBlock() >= 0 || street[0] != 0) {
            if (!enterText(4, street))
                return restoreTarget(this, &start);
            if (suffix[0] && findChild(m_current, 5)) {
                if (!enterText(5, suffix))
                    return restoreTarget(this, &start);
            }
            openLevel = 3;
        }
    } else {
        setCurrent(numberIndex);
        openLevel = 3;
    }
    bool isNew = true;
    if (findChild(m_current, 11) >= 0) {
        if (!enterValue(11, value))
            return restoreTarget(this, &start);
        if (!enterText(13, name))
            return restoreTarget(this, &start);
    } else if (findChild(m_current, 16) >= 0) {
        if (mode && isAt(level, openLevel)) {
            isNew = false;
            if (!isFirst) {
                setCurrent(current);
                return restoreTarget(this, &start);
            }
        }
        int saved = m_current;
        if (mode && isAt(level, openLevel)) {
            if (selectValue(16, 2) && selectValue(18, value) && selectValue(16, 1) && selectText(17, name) && isEqual(getCurrent().m_previous, start)) {
                setCurrent(current);
                return restoreTarget(this, &start);
            }
        }
        m_current = saved;
        if (!enterValue(16, 2) || !enterValue(18, value) || !enterValue(16, 1) || !enterText(17, name))
            return restoreTarget(this, &start);
    } else {
        return restoreTarget(this, &start);
    }
    if (mode && isNew) {
        copyChildren(current);
        if (!isFirst)
            setCurrent(current);
    }
    return 1;
}
