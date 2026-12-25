/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: atoi=0x0804c9d8 strcpy=0x08048cd0 strcmp=0x0804bcd4 strchr=0x0804ce00 memcpy=0x08049910 _ZN14CISLitLocationC1Ev=0x0822c3c6 _ZN14CISLitLocationC1Eit=0x08c9e3b0 */
#include "CISLitSearch.h"

extern "C" int atoi(const char *text);
extern "C" char *strcpy(char *target, const char *source);
extern "C" int strcmp(const char *first, const char *second);
extern "C" char *strchr(const char *text, int character);

extern const char s_anySuffix[] __asm__("s_09827b08");

enum { LocationEnd = 0x1000000 };

static inline int isEqual(int first, int second) { return first == second; }

static inline int isValid(int index) { return index >= 0; }

static inline int isBetween(int value, int first, int last) { return (unsigned)(value - first) <= (unsigned)(last - first); }

static inline int isSet(int block) { if (block < 0) return 0; return 1; }

static inline int isIndexed(const CISLitIterator &iterator) { if (iterator.hasIndex()) return 1; return 0; }

static inline int isUnset(const CISLitLocation &location) { return location.m_block < 0; }

int CISLitSearch::search(int value, int isKept)
{
    CISLitSearchEntry &entry = getCurrent();
    entry.m_childAmount = 0;
    entry.m_total = 0;
    char previous[CISLitSearchEntry::TextSize];
    const char *name = entry.m_text;
    char *text = entry.m_text;
    strcpy(previous, *&text);
    CISLitLocation location;
    if (isBetween(entry.m_kind, 4, 6)) {
        if (!value)
            value = atoi(text);
        if (!setValue(value))
            return 0;
        if (entry.m_kind == 6)
            location = entry.m_location;
        else if (entry.m_kind != 4)
            location = m_iterator.getElementStart();
    } else if (entry.m_kind) {
        CISLitLocation last;
        name = readText(value, &location, &last, 0, 0, 0);
        if (!name)
            return 0;
        if (value > 0 || (::isUnset(entry.m_target) && entry.m_kind != 7)) {
            strcpy(text, name);
            if (m_iterator.isCrossing() && m_iterator.m_locationKind == 2 && getList()->m_amount == 1)
                m_mode = getListIndex(getList(), 0);
        }
    }
    entry.m_isFinished = 1;
    entry.m_previous = location;
    int parentType = 0;
    int ancestorType = 0;
    int parent = entry.m_origin;
    if (parent >= 0) {
        parentType = m_entries[parent].m_type;
        int ancestor = m_entries[parent].m_origin;
        if (ancestor >= 0)
            ancestorType = m_entries[ancestor].m_type;
    }
    switch (entry.m_type) {
    case 1:
        if (!::isUnset(location))
            addEntry(m_current, location, 2, 1);
        if (isUnset(m_iterator.getDistrict()) != 1)
            addEntry(m_current, m_iterator.getDistrict(), 20, 1);
        if (isUnset(m_iterator.getState()) != 1)
            addEntry(m_current, m_iterator.getState(), 16, 5);
        break;
    case 20: {
        if (!positionTarget(&location))
            return 0;
        CISLitSearchEntry &current = getCurrent();
        current.m_area = *m_targetIterator.getTileArea();
        current.m_firstValue = (unsigned short)m_targetIterator.m_flagsStreet;
        int index = 0;
        if (isEqual(parentType, 1) & isValid(parent))
            index = m_entries[parent].m_value;
        m_targetIterator.rewind();
        do {
            if (!m_targetIterator.parseNext(0, 0))
                break;
        } while (m_targetIterator.getElementIndex() != index);
        if (isUnset(m_targetIterator.getElementStart()) != 1)
            addEntry(m_current, m_targetIterator.getElementStart(), 2, 1);
        if (isUnset(m_targetIterator.getFirstTarget()) != 1) {
            CISLitSearchEntry *child = addEntry(m_current, m_targetIterator.getFirstTarget(), 4, 1);
            if (child) {
                child->m_first = m_targetIterator.getTargetText();
                child->m_last = m_targetIterator.getFirstChild();
            }
        }
        if (isUnset(m_targetIterator.getLastStreet()) != 1) {
            CISLitSearchEntry *child = addEntry(m_current, m_targetIterator.getLastStreet(), 21, 1);
            if (child) {
                child->m_first = m_targetIterator.getFirstCity();
                child->m_last = m_targetIterator.getLastCity();
            }
        }
        if (isUnset(m_targetIterator.getLastChild()) != 1)
            addEntry(m_current, m_targetIterator.getLastChild(), 3, 1);
        if (isUnset(m_targetIterator.getFirstPoi()) != 1) {
            CISLitSearchEntry *child = addEntry(m_current, m_targetIterator.getFirstPoi(), 7, 1);
            if (child) {
                child->m_first.reset();
                child->m_last = m_nextLocation;
            }
        }
        if (isUnset(m_targetIterator.getState()) != 1)
            addEntry(m_current, m_targetIterator.getState(), 16, 5);
        break;
    }
    case 2:
        if (!positionTarget(&location))
            return 0;
        if (!addDetails())
            return 0;
        break;
    case 3:
        if (!positionTarget(&location))
            return 0;
        if (isEqual(parentType, 7) & (isEqual(ancestorType, 2) | isEqual(ancestorType, 20)) || isEqual(parentType, 9) & isEqual(ancestorType, 7) || isEqual(parentType, 10) & isEqual(ancestorType, 7)) {
            if (m_targetIterator.isCrossing() && m_targetIterator.m_index.m_element < 0) {
                CISLitSearchEntry *child = addEntry(m_current, location, 8, 1);
                if (child)
                    child->m_filter = entry.m_filter;
            } else if (m_targetIterator.m_recordType == 17) {
                if (!restoreAddress(isKept))
                    return 0;
            } else if (m_targetIterator.isCrossing() && m_targetIterator.m_index.m_element >= 0) {
                if (!enterTarget(isKept))
                    return 0;
            } else {
                return 0;
            }
        } else {
            if (!addTargets())
                return 0;
        }
        break;
    case 4:
    case 21:
        if (!positionTarget(&location))
            return 0;
        if (isEqual(parentType, 2) | isEqual(parentType, 20) || parentType == 3) {
            if (m_targetIterator.m_recordType == 3) {
                if (!addTargetDetails(parentType == 3))
                    return 0;
            } else if (m_targetIterator.isCrossing() && m_targetIterator.m_index.m_element < 0) {
                addEntry(m_current, location, 5, 1);
            } else if (parentType == 3 && isEqual(ancestorType, 9) | isEqual(ancestorType, 7) && m_targetIterator.m_recordType == 17) {
                if (!restoreAddress(isKept))
                    return 0;
            } else if (parentType == 3 && m_targetIterator.isCrossing() && m_targetIterator.m_index.m_element >= 0) {
                CISLitLocation start = m_targetIterator.getElementStart();
                if (!positionTarget(&start))
                    return 0;
                if (!addTargetDetails(1))
                    return 0;
            } else {
                return 0;
            }
        } else if (parentType == 7 || (parentType == 9 && (ancestorType >= 7 && ancestorType <= 8)) || (parentType == 10 && (ancestorType >= 7 && ancestorType <= 8))) {
            if (m_targetIterator.isCrossing() && m_targetIterator.m_index.m_element < 0) {
                CISLitSearchEntry *child = addEntry(m_current, location, 8, 1);
                if (child)
                    child->m_filter = entry.m_filter;
            } else if (m_targetIterator.m_recordType == 17) {
                if (!restoreAddress(isKept))
                    return 0;
            } else if (m_targetIterator.isCrossing() && m_targetIterator.m_index.m_element >= 0) {
                if (!enterTarget(isKept))
                    return 0;
            } else {
                return 0;
            }
        } else {
            return 0;
        }
        break;
    case 5:
        if (!positionTarget(&location) || m_targetIterator.m_recordType != 3)
            return 0;
        if (!addTargetDetails(0))
            return 0;
        break;
    case 6:
        if (!positionTarget(&location))
            return 0;
        if (!addLocation())
            return 0;
        break;
    case 7:
        if (!positionTarget(&location))
            return 0;
        if (isEqual(parentType, 4) | isEqual(parentType, 21) || parentType == 5) {
            if (m_targetIterator.isRange()) {
                if (!readTarget())
                    return 0;
            } else if (m_targetIterator.isCrossing() && m_targetIterator.m_index.m_element < 0) {
                addEntry(m_current, location, 8, 1);
            } else if (m_targetIterator.m_recordType == CISLitIterator::RecordRange) {
                if (isUnset(m_targetIterator.getTarget()) != 1)
                    addEntry(m_current, m_targetIterator.getTarget(), 8, 1);
                if (m_targetIterator.hasRanges()) {
                    CISLitSearchEntry *child = addEntry(m_current, m_targetIterator.getLocation(), 10, 2);
                    if (child) {
                        child->m_firstValue = m_targetIterator.getLowestNumber();
                        child->m_lastValue = m_targetIterator.getHighestNumber();
                    }
                }
                if (isUnset(m_targetIterator.getNextGroup()) != 1)
                    addEntry(m_current, m_targetIterator.getNextGroup(), 9, 1);
            } else {
                return 0;
            }
        } else if (parentType == 3) {
            if (m_targetIterator.m_recordType == CISLitIterator::RecordRangeList) {
                if (isUnset(m_targetIterator.getFirstTarget()) != 1)
                    addEntry(m_current, m_targetIterator.getFirstTarget(), 8, 1);
                if (isUnset(m_targetIterator.getNextGroup()) != 1)
                    addEntry(m_current, m_targetIterator.getNextGroup(), 9, 1);
                if (m_targetIterator.hasRanges())
                    addEntry(m_current, location, 10, 2);
                if (isUnset(m_targetIterator.getNextName()) != 1)
                    addEntry(m_current, m_targetIterator.getNextName(), 19, 0);
            } else {
                if (!enterParentTarget(m_current, isKept))
                    return 0;
            }
        } else if (isEqual(parentType, 2) | isEqual(parentType, 20)) {
            if (m_targetIterator.m_recordType == CISLitIterator::RecordRangeList) {
                if (isUnset(m_targetIterator.getFirstTarget()) != 1) {
                    CISLitSearchEntry *child = addEntry(m_current, m_targetIterator.getFirstTarget(), 4, 1);
                    if (child)
                        child->m_last = m_nextLocation;
                }
                if (isUnset(m_targetIterator.getPreviousGroup()) != 1) {
                    CISLitSearchEntry *child = addEntry(m_current, m_targetIterator.getPreviousGroup(), 3, 1);
                    if (child)
                        child->m_last = m_nextLocation;
                }
                if (isUnset(m_targetIterator.getNextGroup()) != 1) {
                    CISLitSearchEntry *child = addEntry(m_current, m_targetIterator.getNextGroup(), 9, 1);
                    if (child)
                        child->m_last = m_nextLocation;
                }
                if (m_targetIterator.hasRanges())
                    addEntry(m_current, location, 10, 2);
                if (isUnset(m_targetIterator.getNextName()) != 1) {
                    CISLitSearchEntry *child = addEntry(m_current, m_targetIterator.getNextName(), 19, 0);
                    if (child)
                        child->m_last = m_nextLocation;
                }
            } else if (m_targetIterator.isCrossing() && m_targetIterator.m_index.m_element >= 0) {
                if (!enterTarget(isKept))
                    return 0;
            } else {
                return 0;
            }
        } else {
            return 0;
        }
        break;
    case 8:
        if (parentType == 7) {
            if (!positionTarget(&location))
                return 0;
            if (m_targetIterator.isRange()) {
                if (!readTarget())
                    return 0;
            } else if (ancestorType == 3 && m_targetIterator.isCrossing() && m_targetIterator.m_index.m_element >= 0) {
                if (!enterParentTarget(entry.m_parent, isKept))
                    return 0;
            } else {
                return 0;
            }
        } else if (parentType >= 9 && parentType <= 10) {
            const CISLitSearchEntry *source = getEntry(entry.m_origin);
            if (source->m_parent < 0 || m_entries[source->m_origin].m_type != 7)
                return 0;
            int index = m_current;
            setCurrent(source->m_origin);
            if (!enterText(8, text))
                return 0;
            if (!enterText(parentType, source->m_text))
                return 0;
            copyChildren(index);
            if (!isKept)
                setCurrent(index);
        } else if ((isEqual(parentType, 4) | isEqual(parentType, 21) || parentType == 3) && (isBetween(ancestorType, 9, 10) | isEqual(ancestorType, 7))) {
            if (!positionTarget(&location))
                return 0;
            if (m_targetIterator.m_recordType == 17) {
                if (!restoreAddress(isKept))
                    return 0;
            } else if (m_targetIterator.isCrossing() && m_targetIterator.m_index.m_element >= 0) {
                if (!enterTarget(isKept))
                    return 0;
            } else {
                return 0;
            }
        } else {
            return 0;
        }
        break;
    case 9:
        if (!positionTarget(&location))
            return 0;
        if (entry.m_kind == 3) {
            entry.m_area = *m_targetIterator.getTileArea();
            if (strchr(text, '\t') || m_indexBuffer.m_type) {
                int first;
                int second;
                if (m_indexBuffer.find(text, &first, &second)) {
                    entry.m_area.m_position.m_x = first;
                    entry.m_area.m_position.m_y = second;
                }
            }
            addEntry(m_current, m_targetIterator.getLocation(), 99, 0);
        } else if (parentType == 7 && isEqual(ancestorType, 2) | isEqual(ancestorType, 20) && m_targetIterator.isCrossing()) {
            if (m_targetIterator.m_index.m_element >= 0) {
                if (!enterTarget(isKept))
                    return 0;
            } else {
                CISLitSearchEntry *child = addEntry(m_current, location, 4, 1);
                if (child)
                    child->m_last = m_nextLocation;
            }
        } else if (isEqual(parentType, 7) & isEqual(ancestorType, 3) && m_targetIterator.isCrossing() && m_targetIterator.m_index.m_element >= 0) {
            if (!enterTarget(isKept))
                return 0;
        } else if (parentType == 7 && m_targetIterator.isCrossing() && m_targetIterator.m_index.m_element >= 0) {
            const char *record = getRecordText(&m_targetIterator);
            if (!record)
                return 0;
            char crossing[CISLitSearchEntry::TextSize];
            strcpy(crossing, record);
            int index = m_current;
            setCurrent(entry.m_parent);
            if (!enterText(8, crossing))
                return 0;
            if (!enterText(9, text))
                return 0;
            copyChildren(index);
        } else if (parentType == 7 && m_targetIterator.isCrossing() && m_targetIterator.m_index.m_element < 0) {
            addEntry(m_current, location, 8, 1);
        } else if (parentType == 7 && m_targetIterator.m_recordType == 18) {
            if (isUnset(m_targetIterator.getPreviousName()) != 1) {
                CISLitSearchEntry *child = addEntry(m_current, m_targetIterator.getPreviousName(), 4, 1);
                if (child)
                    child->m_last = m_nextLocation;
            }
            if (isUnset(m_targetIterator.getNameText()) != 1) {
                CISLitSearchEntry *child = addEntry(m_current, m_targetIterator.getNameText(), 3, 1);
                if (child)
                    child->m_last = m_nextLocation;
            }
        } else {
            return 0;
        }
        break;
    case 10:
        if (!positionTarget(&location))
            return 0;
        if (m_targetIterator.m_recordType == CISLitIterator::RecordLastRange) {
            entry.m_area = *m_targetIterator.getTileArea();
            if (!m_isStreet)
                strcpy(text, previous);
            addEntry(m_current, m_targetIterator.getLocation(), 99, 0);
        } else if (m_targetIterator.m_recordType == CISLitIterator::RecordRange) {
            if (!value)
                strcpy(text, previous);
            if (isUnset(m_targetIterator.getTarget()) != 1) {
                CISLitSearchEntry *child = addEntry(m_current, m_targetIterator.getTarget(), 8, 1);
                if (child)
                    child->m_filter = 1;
            }
        } else if (m_targetIterator.m_recordType == CISLitIterator::RecordRangeList) {
            if (!value)
                strcpy(text, previous);
            if (isUnset(m_targetIterator.getFirstTarget()) != 1) {
                CISLitSearchEntry *child = addEntry(m_current, m_targetIterator.getFirstTarget(), 4, 1);
                if (child) {
                    child->m_filter = 1;
                    child->m_last = m_nextLocation;
                }
            }
            if (isSet(m_targetIterator.m_previousGroup.m_block) && ((m_flags >> 17) & 1)) {
                CISLitLocation group = m_targetIterator.getPreviousGroup();
                if (m_targetIterator.position(&group, 0, 0) && isIndexed(m_targetIterator)) {
                    int isFound = 0;
                    m_targetIterator.rewind();
                    int number = atoi(previous);
                    while (m_targetIterator.parseNext((const CISLitLocationList *)&m_list, 0) && !isFound) {
                        if (m_targetIterator.containsNumber((const CISLitLocationList *)&m_list, number, s_anySuffix))
                            isFound = 1;
                    }
                    if (isFound) {
                        CISLitSearchEntry *child = addEntry(m_current, group, 3, 1);
                        if (child) {
                            child->m_filter = 1;
                            child->m_last = m_nextLocation;
                        }
                    }
                }
            }
        } else {
            return 0;
        }
        break;
    case 16:
        if (!positionTarget(&location))
            return 0;
        if (m_targetIterator.m_recordType == 52 || isEqual(entry.m_kind, 6) & isEqual(value, 16)) {
            addEntry(m_current, location, 19, 0);
        } else if (m_targetIterator.m_recordType == 51) {
            CISLitSearchEntry *child = addEntry(m_current, location, 18, 5);
            if (child)
                child->m_last = CISLitLocation(LocationEnd, 0);
        } else {
            CISLitSearchEntry *child = addEntry(m_current, location, 17, 1);
            if (child)
                child->m_last = CISLitLocation(LocationEnd, 0);
        }
        break;
    case 17:
    case 18: {
        int isLinked = ::isUnset(entry.m_target) ^ 1;
        if (entry.m_type != 17 || !strcmp(text, name) || !isEqual(isKept, 0) || !isLinked) {
            if (!positionTarget(&location))
                return 0;
            if (m_targetIterator.m_recordType == CISLitIterator::RecordFirstText) {
                if (!openName(isKept, 1))
                    return 0;
                if (isKept)
                    break;
            } else if (m_targetIterator.m_recordType == 51) {
                if (isEqual(isLinked, 0) || !isEqual(isKept, 0)) {
                    addEntry(m_current, location, 16, 5);
                    break;
                }
            } else if (m_targetIterator.m_recordType == CISLitIterator::RecordLastText) {
                addEntry(m_current, m_targetIterator.getLocation(), 99, 0);
                break;
            } else {
                return 0;
            }
        }
        if (isLinked) {
            CISLitSearchEntry *child = addEntry(m_current, entry.m_target, 16, 6);
            if (child)
                child->m_firstValue = 16;
        }
        break;
    }
    case 11:
        if (!positionTarget(&location))
            return 0;
        if (m_targetIterator.m_locationKind == 2)
            addEntry(m_current, location, 12, 4);
        addEntry(m_current, location, 13, 1);
        break;
    case 12: {
        if (!positionTarget(&entry.m_location))
            return 0;
        CISLitSearchEntry *child = addEntry(m_current, entry.m_location, 13, 1);
        if (child && (entry.m_value > 0 || *text))
            child->m_filter = 2;
        break;
    }
    case 13:
        if (!positionTarget(&location))
            return 0;
        if (!addLocations(0))
            return 0;
        break;
    case 14: {
        if (!positionTarget(&entry.m_location))
            return 0;
        CISLitSearchEntry *child = addEntry(m_current, entry.m_location, 15, 1);
        if (child && (entry.m_value > 0 || *text))
            child->m_filter = 2;
        break;
    }
    case 15:
        if (!positionTarget(&location))
            return 0;
        if (!addLocations(1))
            return 0;
        break;
    case 19:
    case 99:
        break;
    default:
        return 0;
    }
    entry.m_total = 1;
    entry.m_isFinished = 0;
    return 1;
}
