/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: memcpy=0x08049910 _ZN14CISLitLocationC1Ev=0x0822c3c6 */
#include "CISLitSearch.h"

extern "C" char *strcpy(char *target, const char *source);
extern "C" void *memcpy(void *target, const void *source, unsigned size);

static inline int isPresent(const void *data) { return data != 0; }
static inline int isPresent(int value) { return value != 0; }
static inline int isMissing(const void *data) { return data == 0; }

int CISLitSearch::openLocation(unsigned index)
{
    if (index >= EntryAmount)
        return 0;
    CISLitSearchEntry &entry = m_entries[index];
    if (!m_iterator.position(&entry.m_location, 0, 0))
        return 0;
    if (m_iterator.m_recordType == CISLitIterator::RecordCrossingEnd)
        entry.m_target = m_iterator.getGroup();
    else
        entry.m_target.reset();
    switch (entry.m_type) {
    case 1: {
        entry.m_kind = 5;
        m_flags = m_iterator.m_lowestValue;
        m_result = m_iterator.m_highestValue;
        m_hasNext = m_iterator.m_separator;
        m_nextLocation = m_iterator.getCountry();
        int key = m_iterator.m_poiKey;
        if (((unsigned)m_result >> 8) & 1) {
            if (!m_tree || m_nextValue != key)
            {
                int length = (unsigned short)m_iterator.m_nameLength;
                loadTree(m_iterator.getCity(), length);
            }
        }
        m_nextValue = key;
        break;
    }
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        break;
    case 9:
        if (m_iterator.isRange()) {
            if (!collectTexts(entry))
                return 0;
        }
        break;
    case 10:
        if (!m_iterator.hasRanges() && m_iterator.m_recordType != CISLitIterator::RecordFirstRange)
            return 0;
        if (m_isStreet)
            collectRanges();
        break;
    case 16:
        if (entry.m_kind == 6)
            *(short *)&entry.m_reserved = 1;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 99:
        break;
    default:
        return 0;
    }
    entry.m_position = 1;
    return 1;
}

const char *CISLitSearch::getNextText(int *state, int mode, char *prefix, CISLitLocation *last, CISLitLocation *first, char *suffix)
{
    CISLitSearchEntry &entry = getCurrent();
    m_locationIndex++;
    if (entry.m_kind == 1) {
        const char *text;
        do {
            m_block++;
            if (!nextRange(&m_rangeIterator))
                return 0;
            if (m_rangeIterator.m_recordType == CISLitIterator::RecordNested) {
                if (last)
                    *last = m_rangeIterator.getNestedStart();
                CISLitLocation nested = m_rangeIterator.getNestedStart();
                if (m_targetIterator.position(&nested, 0, 0)) {
                    if (suffix && *(const int *)m_targetIterator.getPhone())
                        memcpy(suffix, m_targetIterator.getPhone(), 32);
                    if (isPresent(mode) & isPresent(prefix))
                        text = getTexts(&m_targetIterator, mode, prefix);
                    else
                        text = getIteratorText(&m_targetIterator);
                } else {
                    return 0;
                }
            } else {
                if (last) {
                    *last = m_rangeIterator.getLocation();
                    last->m_index = m_rangeIterator.m_index.m_element + last->m_index + 1;
                }
                if (suffix && *(const int *)m_rangeIterator.getPhone())
                    memcpy(suffix, m_rangeIterator.getPhone(), 32);
                if (isPresent(mode) & isPresent(prefix))
                    text = getTexts(&m_rangeIterator, mode, prefix);
                else
                    text = getIteratorText(&m_rangeIterator);
            }
            if (state) {
                CISLitLocation element = m_rangeIterator.getElementStart();
                *state = getState(&element);
            }
            if (first)
                *first = m_rangeIterator.getElementStart();
        } while (text && !isAccepted(&m_rangeIterator));
        return text;
    }
    CISLitLocation firstLocation;
    CISLitLocation lastLocation;
    const char *text = readText(m_locationIndex, &firstLocation, last ? last : &lastLocation, mode, prefix, 0);
    if (isPresent(state) & isPresent(text))
        *state = getState(&firstLocation);
    if (first)
        *first = firstLocation;
    return text;
}

