/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: atoi=0x0804c9d8 sprintf=0x0804bf58 memcpy=0x08049910 strlen=0x0804cc08 _ZN14CISLitLocationC1Ev=0x0822c3c6 */
#include "CISLitSearch.h"

extern "C" int atoi(const char *text);
extern "C" int sprintf(char *target, const char *format, ...);
extern "C" void *memcpy(void *target, const void *source, unsigned size);
extern "C" unsigned strlen(const char *text);

extern const char s_litColumnFormat[] __asm__("s_09827b0c");
extern const char s_litNumberFormat[] __asm__("s_09827b14");
extern const char s_litSideFormat[] __asm__("s_09827b1c");

static inline int isPresent(int value) { return value != 0; }

static inline int isPresent(const void *data) { return data != 0; }

static inline int isEnd(int type) { return type == CISLitIterator::RecordCrossingEnd; }

static inline int isTextOpen(const CISLitIterator &iterator) { return iterator.hasIndex() && !isEnd(iterator.m_recordType); }

static inline const CISLitLocation &getStart(const CISLitIndexBuffer &buffer, int index) { return buffer.m_keys[index].m_start; }

static inline const CISLitLocation &getEnd(const CISLitIndexBuffer &buffer, int index) { return buffer.m_keys[index].m_end; }

static inline int isSame(const CISLitLocation &first, const CISLitLocation &second)
{
    return first.m_block == second.m_block && (unsigned short)first.m_index == (unsigned short)second.m_index;
}

const char *CISLitSearch::readText(int index, CISLitLocation *const first, CISLitLocation *const last, int mode, char *prefix, char *suffix)
{
    enum { NumberAmount = 250, ColumnAmount = 8 };

    first->reset();
    last->reset();
    if (isPresent(prefix) & isPresent(mode))
        *prefix = 0;
    if (suffix)
        *(int *)suffix = 0;
    CISLitSearchEntry &entry = getCurrent();
    if (!entry.m_position || entry.m_isRestricted || entry.m_isFinished)
        return 0;
    if (index < 0 || !entry.m_kind)
        return 0;
    if (entry.m_kind == 2) {
        if (isStreetSearch()) {
            int start = m_buffer.findSide(entry.m_text, -1, 1);
            if (start == m_buffer.getAmount())
                start = 0;
            int position = start + index;
            if (position >= m_buffer.getAmount())
                return 0;
            return m_buffer.getEntry(position, m_resultText, first);
        }
        int number = atoi(entry.m_text);
        unsigned sides = getSides();
        for (int side = 0; side <= 14; side++) {
            if (sides & (1 << side)) {
                index--;
                if (index < 0) {
                    *first = getSideLocation(side);
                    sprintf(m_resultText, s_litSideFormat, number, getLitDirectionName(side));
                    return m_resultText;
                }
            }
        }
        return 0;
    } else if (entry.m_kind == 3) {
        if (m_textIndex + index >= m_indexBuffer.getSize())
            return 0;
        *first = getStart(m_indexBuffer, m_textIndex + index);
        *last = getEnd(m_indexBuffer, m_textIndex + index);
        if (isPresent(mode) & isPresent(prefix)) {
            m_textIterator.position(last, 0, 0);
            const char *text = getTexts(&m_textIterator, mode, prefix);
            if (m_indexBuffer.isAmbiguous(index + m_textIndex))
                return m_indexBuffer.getText(index + m_textIndex, sizeof(m_resultText), m_resultText);
            return text;
        }
        return m_indexBuffer.getText(index + m_textIndex, sizeof(m_resultText), m_resultText);
    } else if (entry.m_kind == 5) {
        int i = index * ColumnAmount;
        int end = i + ColumnAmount;
        if (end > m_iterator.m_index.m_text)
            end = m_iterator.m_index.m_text;
        if (end <= i)
            return 0;
        if (m_iterator.m_index.m_element > i)
            m_iterator.rewind();
        while (m_iterator.m_index.m_element < i) {
            if (!m_iterator.parseNext(getList(), 0))
                return 0;
        }
        char *text = m_resultText;
        *text = 0;
        for (; i < end; i++) {
            sprintf(text, s_litColumnFormat, m_iterator.getElementIndex());
            text += strlen(text);
            *first = m_iterator.getElementStart();
            if (!m_iterator.parseNext(getList(), 0))
                break;
        }
        return m_resultText;
    } else if (entry.m_kind == 4) {
        int numbers[NumberAmount];
        char *text = m_resultText;
        *text = 0;
        int i = 0;
        int amount = 0;
        m_iterator.collectNumbers(getList(), numbers, NumberAmount);
        for (; i < NumberAmount; i++) {
            if (numbers[i]) {
                if (amount >= index * ColumnAmount) {
                    sprintf(text, s_litColumnFormat, i);
                    text += strlen(text);
                }
                amount++;
                if (amount >= index * ColumnAmount + ColumnAmount)
                    break;
            }
        }
        if (m_resultText[0])
            return m_resultText;
        return 0;
    } else if (entry.m_kind == 6) {
        if (index)
            return 0;
        sprintf(m_resultText, s_litNumberFormat, entry.m_firstValue);
        return m_resultText;
    }
    if (entry.m_kind == 7) {
        *last = entry.m_location;
        if (!m_targetIterator.position(last, 0, 0))
            return 0;
        *first = entry.m_previous;
        if (index)
            return 0;
        if (isPresent(mode) & isPresent(prefix))
            return getTexts(&m_targetIterator, mode, prefix);
        return getIteratorText(&m_targetIterator);
    }
    if (entry.m_kind != 1)
        return 0;
    if (m_block < 0 || m_block > index) {
        m_block = -1;
        m_rangeIterator = m_iterator;
        m_location = m_iterator.getLocation();
        int position = m_textIndex;
        if (m_rangeIterator.m_recordType == CISLitIterator::RecordCrossingEnd) {
            CISLitLocation parent = m_rangeIterator.getParentLocation();
            if (position > 0 || entry.m_filter) {
                int remaining = 5000;
                do {
                    remaining--;
                    m_rangeIterator.rewind();
                    if (!m_rangeIterator.parseNext(getList(), 0))
                        return 0;
                    while (!isAccepted(&m_rangeIterator)) {
                        if (!m_rangeIterator.parseNext(getList(), 0))
                            return 0;
                        if (isCancelled()) {
                            m_block = -1;
                            return 0;
                        }
                    }
                    parent = m_rangeIterator.getElementStart();
                    CISLitLocation location = m_rangeIterator.getLocation();
                    if (isSame(parent, location))
                        return 0;
                    if (!m_rangeIterator.position(&parent, getList(), 0)) {
                        m_block = -1;
                        return 0;
                    }
                } while (isEnd(m_rangeIterator.m_recordType) && remaining > 0);
            }
            if (!m_rangeIterator.position(&parent, getList(), 0)) {
                m_block = -1;
                return 0;
            }
            if (!isTextOpen(m_rangeIterator))
                return 0;
            if (parent.getIndex() == m_rangeIterator.m_recordNumber)
                position = 0;
            else
                position = parent.getIndex() - m_rangeIterator.m_recordNumber - 1;
        }
        if (m_rangeIterator.m_index.m_element > position)
            m_rangeIterator.rewind();
        while (m_rangeIterator.m_index.m_element != position) {
            if (!m_rangeIterator.parseNext(getList(), 0) || isCancelled()) {
                m_block = -1;
                return 0;
            }
        }
        while (!isAccepted(&m_rangeIterator)) {
            if (!nextRange(&m_rangeIterator)) {
                m_block = -1;
                return 0;
            }
        }
        m_block = 0;
    }
    while (m_block < index) {
        if (!nextRange(&m_rangeIterator)) {
            m_block = -1;
            return 0;
        }
        if (isCancelled()) {
            m_block = -1;
            return 0;
        }
        if (isAccepted(&m_rangeIterator))
            m_block++;
    }
    if (m_block == index) {
        *first = m_rangeIterator.getElementStart();
        *last = m_rangeIterator.getLocation();
        last->m_index = m_rangeIterator.m_index.m_element + last->m_index + 1;
        if (m_rangeIterator.m_recordType == CISLitIterator::RecordNested) {
            *last = m_rangeIterator.getNestedStart();
            m_textIterator.position(last, 0, 0);
            if (suffix && *(const int *)m_textIterator.getPhone())
                memcpy(suffix, m_textIterator.getPhone(), 32);
            if (isPresent(mode) & isPresent(prefix))
                return getTexts(&m_textIterator, mode, prefix);
            return getIteratorText(&m_textIterator);
        }
        if (suffix && *(const int *)m_rangeIterator.getPhone())
            memcpy(suffix, m_rangeIterator.getPhone(), 32);
        if (isPresent(mode) & isPresent(prefix))
            return getTexts(&m_rangeIterator, mode, prefix);
        return getIteratorText(&m_rangeIterator);
    }
    m_block = -1;
    return 0;
}
