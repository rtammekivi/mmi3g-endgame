/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: atoi=0x0804c9d8 strcpy=0x08048cd0 strncpy=0x0804b1ac strncmp=0x0804b0cc memcpy=0x08049910 _ZN14CISLitLocationC1Ev=0x0822c3c6 */
#include "CISLitSearch.h"

extern "C" int atoi(const char *text);
extern "C" char *strcpy(char *target, const char *source);
extern "C" char *strncpy(char *target, const char *source, unsigned size);
extern "C" int strncmp(const char *first, const char *second, unsigned size);
extern const short *_Ctype __asm__("d_09a610f0");

enum { CharacterDigit = 0x20, CharacterSpace = 0x144 };

static inline int isDigit(char character) { return _Ctype[character] & CharacterDigit; }

static inline int isMissing(const void *data) { return data == 0; }

static inline int isEqual(int first, int second) { return first == second; }

static inline int isEmpty(int size) { return size <= 0; }

static inline int isBetween(int value, int first, int last) { return (unsigned)(value - first) <= (unsigned)(last - first); }

static inline int isEnd(int type) { return type == CISLitIterator::RecordCrossingEnd; }

static inline int isTextOpen(const CISLitIterator &iterator) { return iterator.hasIndex() && !isEnd(iterator.m_recordType); }

static inline int isUnset(const CISLitLocation &location) { return location.m_block < 0; }

static inline int getAmount(const CISLitIterator &iterator)
{
    if (iterator.m_recordType == CISLitIterator::RecordCrossingEnd)
        return iterator.m_firstElement;
    return iterator.m_index.m_text;
}

static inline int isBefore(const CISLitLocation &first, const CISLitLocation &second)
{
    if (first.m_block == second.m_block)
        return (unsigned short)first.m_index < (unsigned short)second.m_index;
    return first.m_block < second.m_block;
}

int CISLitSearch::searchText(const char *text, int size, int mode, int isExact)
{
    enum { CharacterAmount = 12, NameSize = 152 };

    if (isEmpty(size) | isMissing(text))
        return size == 0;
    CISLitSearchEntry &entry = getCurrent();
    if (!entry.m_position || entry.m_isFinished)
        return 0;
    if (entry.m_isRestricted) {
        if (!isExact)
            return 0;
        return searchRemaining(text, size);
    }
    if (m_position + size >= CISLitSearchEntry::TextSize)
        return 0;
    entry.m_total = 0;
    if (entry.m_kind == 2) {
        int character;
        while ((character = readCharacter((const unsigned char **)&text, &size)) != 0) {
            short characters[CharacterAmount];
            int amount = getNumberCharacters(1, CharacterAmount, characters);
            bool isFound = false;
            for (int i = 0; i < amount && !isFound; i++) {
                if ((unsigned short)characters[i] == character) {
                    entry.m_text[m_position++] = character;
                    entry.m_text[m_position] = 0;
                    if (i > 0)
                        entry.m_state = 0;
                    isFound = 1;
                }
            }
            if (!isFound)
                return 0;
        }
        countNumbers();
        return 1;
    } else if (isBetween(entry.m_kind, 4, 6)) {
        for (int i = 0; i < size; i++) {
            if (!isDigit(text[i]) && !(_Ctype[text[i]] & CharacterSpace) && (m_position + i == 0 || !atoi(entry.m_text)))
                return 0;
        }
        strncpy(entry.m_text + m_position, text, size);
        m_position += size;
        entry.m_text[m_position] = 0;
        entry.m_value = atoi(entry.m_text);
        return 1;
    } else if (entry.m_kind == 3) {
        int amount = 0;
        int range = 0;
        int first = m_textIndex;
        strncpy(entry.m_text + m_position, text, size);
        int end = m_position + size;
        entry.m_text[end] = 0;
        for (int i = m_textIndex; i < m_textIndex + m_lastIndex && i < m_indexBuffer.getSize(); i++) {
            char buffer[NameSize];
            short character;
            const char *name = m_indexBuffer.getText(i, sizeof(buffer), buffer);
            character = 0;
            int result = compareLitText(entry.m_text, name, end);
            if (result && m_tree && m_tree->match(entry.m_text, name, &character, end))
                result = 0;
            if (!result) {
                if (!amount)
                    first = i;
                amount++;
                range = i - first + 1;
            }
        }
        if (amount > 0) {
            if (m_textIndex != first)
                m_block = -1;
            m_lastIndex = range;
            m_firstIndex = amount;
            m_textIndex = first;
            m_position = end;
            if (first > 0)
                entry.m_state = 0;
            return 1;
        }
        entry.m_text[m_position] = 0;
        m_block = -1;
        return 0;
    } else if (entry.m_kind == 7) {
        strncpy(entry.m_text + m_position, text, size);
        m_position += size;
        entry.m_text[m_position] = 0;
        return 1;
    } else if (entry.m_kind != 1) {
        return 0;
    }
    m_block = -1;
    while (size > 0) {
        if (isTextOpen(m_iterator)) {
            if (m_iterator.m_index.m_text == 1 && m_position > 0 && m_iterator.m_textOffset == m_position) {
                m_targetIterator = m_iterator;
                if (m_targetIterator.previous() && m_targetIterator.m_recordType == CISLitIterator::RecordCrossingEnd && m_targetIterator.m_textOffset == m_position) {
                    if (!compareLitText(m_targetIterator.getDisplayText(), m_iterator.getDisplayText(), m_position))
                        m_iterator = m_targetIterator;
                }
            }
        }
        if (m_iterator.hasIndex() && m_position < m_iterator.m_textOffset && (m_iterator.getDisplayText()[m_position] == *text || !isTreeWanted())) {
            m_iterator.rewind();
            if (!m_iterator.parseNext(getList(), 0)) {
                if (isExact)
                    return searchRemaining(text, size);
                return 0;
            }
            int length = m_iterator.m_textOffset - m_position;
            if (length > size)
                length = size;
            const char *name = m_iterator.getDisplayText();
            if (m_iterator.m_recordType == CISLitIterator::RecordNested) {
                CISLitLocation nested = m_iterator.getNestedStart();
                if (m_targetIterator.position(&nested, 0, 0))
                    name = getIteratorText(&m_targetIterator);
                else
                    return 0;
            }
            if (compareLitText(name + m_position, text, length)) {
                if (isExact)
                    return searchRemaining(text, size);
                return 0;
            }
            strncpy(entry.m_text + m_position, text, length);
            m_position += length;
            entry.m_text[m_position] = 0;
            text += length;
            size -= length;
            m_firstIndex = m_lastIndex = getAmount(m_iterator);
            m_textIndex = 0;
        } else if (m_iterator.m_recordType == CISLitIterator::RecordCrossingEnd) {
            const char *position = text;
            readCharacter((const unsigned char **)&text, &size);
            int length = text - position;
            int isFound = 0;
            m_iterator.rewind();
            while (m_iterator.parseNext(getList(), 0)) {
                if (m_position > m_iterator.m_textOffset && compareLitText(entry.m_text, m_iterator.getDisplayText(), m_position))
                    continue;
                if (strncmp(m_iterator.getDisplayText() + m_position, position, length))
                    continue;
                if (!isAccepted(&m_iterator))
                    break;
                CISLitLocation start = m_iterator.getElementStart();
                CISLitLocation location = m_iterator.getLocation();
                int index = m_iterator.m_index.m_element;
                if (index > 0)
                    entry.m_state = 0;
                int isPartial = m_iterator.getDisplayText()[m_position + 1] != 0;
                if (!mode) {
                    if (!isPartial)
                        isPartial = m_iterator.getDisplayText()[m_position] != 0;
                }
                if (isPartial && !::isUnset(entry.m_first)) {
                    CISLitLocation element = m_iterator.getElementStart();
                    if (isBefore(entry.m_first, element)) {
                        m_firstIndex = m_lastIndex = 1;
                        m_textIndex = index;
                        strcpy(entry.m_text + m_position, position);
                        m_position += length;
                        isFound = 1;
                        break;
                    }
                }
                if (m_iterator.position(&start, getList(), 0)) {
                    m_firstIndex = m_lastIndex = getAmount(m_iterator);
                    strncpy(entry.m_text + m_position, position, length);
                    m_position += length;
                    entry.m_text[m_position] = 0;
                    if (m_iterator.hasIndex()) {
                        if (isEqual(m_iterator.m_recordNumber, start.getIndex()))
                            m_textIndex = 0;
                        else
                            m_textIndex = start.getIndex() - m_iterator.m_recordNumber - 1;
                        if (isTextOpen(m_iterator)) {
                            if (!countMatches(entry.m_text, m_position))
                                return 0;
                            if (!::isUnset(entry.m_target))
                                entry.m_target = m_iterator.getLocation();
                        } else if (m_iterator.m_recordType == CISLitIterator::RecordCrossingEnd && !::isUnset(entry.m_target)) {
                            if (isUnset(m_iterator.getGroup()) != 1)
                                entry.m_target = m_iterator.getGroup();
                        }
                    } else if (isPartial) {
                        m_firstIndex = m_lastIndex = 1;
                        m_textIndex = index;
                        isFound = m_iterator.position(&location, getList(), 0);
                        break;
                    }
                    isFound = 1;
                    break;
                } else {
                    if (isExact)
                        return searchRemaining(text, size);
                    entry.m_isFinished = 1;
                    return 0;
                }
            }
            if (isFound)
                continue;
            if (isExact)
                return searchRemaining(text, size);
            return 0;
        } else {
            if (!m_iterator.hasIndex())
                return 0;
            strncpy(entry.m_text + m_position, text, size);
            m_position += size;
            entry.m_text[m_position] = 0;
            if (!countMatches(entry.m_text, m_position)) {
                m_position -= size;
                entry.m_text[m_position] = 0;
                entry.m_isRestricted = 1;
                if (isExact)
                    return searchRemaining(text, size);
                entry.m_isFinished = 1;
                return 0;
            }
            if (m_textIndex > 0)
                entry.m_state = 0;
            return 1;
        }
    }
    return 1;
}
