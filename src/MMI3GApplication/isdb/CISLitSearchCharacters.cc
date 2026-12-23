/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: strchr=0x0804ce00 strlen=0x0804cc08 _ZN14CISLitLocationC1Ev=0x0822c3c6 */
#include "CISLitSearch.h"

extern "C" char *strchr(const char *text, int character);
extern "C" unsigned strlen(const char *text);
extern const short *_Ctype __asm__("d_09a610f0");

enum { CharacterDigit = 0x20 };

static inline int isDigit(char character) { return _Ctype[character] & CharacterDigit; }

static inline int isMissing(const void *data) { return data == 0; }

static inline int isNegative(int value) { return value < 0; }

static inline int isEqual(int first, int second) { return first == second; }

static inline int isLess(int first, int second) { return first < second; }

static inline int isBetween(int value, int first, int last) { return (unsigned)(value - first) <= (unsigned)(last - first); }

static inline int isEnd(int type) { return type == CISLitIterator::RecordCrossingEnd; }

static inline int isTextOpen(const CISLitIterator &iterator) { return iterator.hasIndex() && !isEnd(iterator.m_recordType); }

static inline int readA(int encoding, const char *text) { int character = (unsigned char)*text; if (character & 0x80) { if (encoding) { const unsigned char *position = (const unsigned char *)text; character = decodeUtf8(&position); } } return character; }

static inline int readB(int encoding, const char *text) { unsigned char character = *text; if (character & 0x80) { if (encoding) { const unsigned char *position = (const unsigned char *)text; return decodeUtf8(&position); } } return character; }

static inline int isUnset(const CISLitLocation &location) { return location.m_block < 0; }

int CISLitSearch::getNextCharacters(short *characters, int maximum, int isComplete)
{
    if (isNegative(m_current) | isMissing(characters) || maximum <= 0)
        return 0;
    CISLitSearchEntry &entry = getCurrent();
    if (!entry.m_position || entry.m_isRestricted || entry.m_isFinished)
        return 0;
    if (entry.m_filter && entry.m_filter != m_iterator.m_locationKind && m_iterator.m_textAmount)
        entry.m_filter = 0;
    if (entry.m_kind == 2) {
        return getNumberCharacters(strchr(entry.m_text, '.') != 0, maximum, characters);
    } else if (entry.m_kind == 3) {
        return getTextCharacters(characters, maximum, isComplete);
    } else if (entry.m_kind == 7) {
        if (!m_targetIterator.position(&entry.m_location, 0, 0))
            return 0;
        const char *text = m_targetIterator.getDisplayText();
        if (!text)
            return 0;
        if (m_position > (int)strlen(text))
            return 0;
        if (compareLitText(entry.m_text, text, m_position)) {
            characters[0] = 0;
            return 1;
        }
        const unsigned char *position = (const unsigned char *)text + m_position;
        unsigned character = *position;
        if (character > 127) {
            if (getTreeEncoding())
                character = decodeUtf8(&position);
        }
        characters[0] = character;
        return 1;
    } else if (isBetween(entry.m_kind, 4, 6)) {
        int amount = 0;
        if (isDigit(entry.m_text[0]))
            characters[amount++] = 0;
        if (m_position <= 7) {
            if (m_position > 0)
                characters[amount++] = '0';
            for (int i = 1; i <= 9; i++)
                characters[amount++] = i + '0';
        }
        characters[amount] = 0;
        return amount;
    } else if (entry.m_kind == 1) {
        if (isTextOpen(m_iterator)) {
            m_rangeIterator = m_iterator;
            m_block = -1;
            m_rangeIterator.rewind();
            int amount = 0;
            if (!m_rangeIterator.parseNext(getList(), 0))
                return 0;
            const char *text = m_rangeIterator.getDisplayText();
            if (m_rangeIterator.m_recordType == CISLitIterator::RecordNested && m_rangeIterator.m_index.m_element + 1 >= m_textIndex) {
                CISLitLocation nested = m_rangeIterator.getNestedStart();
                if (!m_targetIterator.position(&nested, 0, 0))
                    return 0;
                text = getIteratorText(&m_targetIterator);
            }
            if (m_position > m_rangeIterator.m_textOffset) {
                while (m_rangeIterator.m_index.m_element < m_textIndex) {
                    if (!m_rangeIterator.parseNext(getList(), 0))
                        return 0;
                    text = m_rangeIterator.getDisplayText();
                    if (m_rangeIterator.m_recordType == CISLitIterator::RecordNested && m_rangeIterator.m_index.m_element + 1 >= m_textIndex) {
                        CISLitLocation nested = m_rangeIterator.getNestedStart();
                        if (m_targetIterator.position(&nested, 0, 0)) {
                            text = getIteratorText(&m_targetIterator);
                        } else {
                            return 0;
                        }
                    }
                }
            }
            if (!::isUnset(entry.m_target)) {
                characters[0] = 0;
                amount = 1;
            }
            int recordAmount = 0;
            while ((!m_position || isTreeWanted() || !compareLitText(entry.m_text, text, m_position)) && amount < maximum) {
                if (isAccepted(&m_rangeIterator)) {
                    short decoded[20];
                    const unsigned char *rest = 0;
                    decoded[0] = 0;
                    if (!isTreeWanted() || !compareLitText(entry.m_text, text, m_position))
                        rest = (const unsigned char *)text + m_position;
                    else if (m_tree)
                        rest = m_tree->match(entry.m_text, text, decoded, m_position);
                    if (rest) {
                        int length;
                        if (m_tree) {
                            if (decoded[0])
                                length = 1;
                            else
                                length = m_tree->decode(rest, 20, decoded, 1);
                            if (length > 1) {
                                if (!isComplete)
                                    length = 1;
                            }
                        } else {
                            unsigned character = *rest;
                            decoded[0] = character;
                            if (character > 127) {
                                if (getTreeEncoding()) {
                                    const unsigned char *position = rest;
                                    decoded[0] = decodeUtf8(&position);
                                }
                            }
                            length = 1;
                        }
                        for (int j = 0; isLess(j, length) & isLess(amount, maximum); j++) {
                            int depth = 8; int index = amount - j - 1; int first = index > depth ? index - depth : 0;
                            while (index >= first && !isEqual((unsigned short)characters[index], (unsigned short)decoded[j]))
                                index--;
                            if (index < 0 || !isEqual((unsigned short)characters[index], (unsigned short)decoded[j]))
                                characters[amount++] = decoded[j];
                        }
                    }
                }
                if (!m_rangeIterator.parseNext(getList(), 0)) {
                    if (isTreeWanted() && recordAmount <= 50) {
                        do {
                            if (!m_rangeIterator.next())
                                return amount;
                            if (!m_rangeIterator.isCrossing() || m_rangeIterator.m_textAmount)
                                return amount;
                            m_rangeIterator.rewind();
                            if (!m_rangeIterator.parseNext(getList(), 0))
                                return amount;
                        } while (m_rangeIterator.m_recordType == CISLitIterator::RecordCrossingEnd);
                    } else {
                        return amount;
                    }
                }
                recordAmount++;
                text = m_rangeIterator.getDisplayText();
                if (m_rangeIterator.m_recordType == CISLitIterator::RecordNested) {
                    CISLitLocation nested = m_rangeIterator.getNestedStart();
                    if (m_targetIterator.position(&nested, 0, 0)) {
                        text = getIteratorText(&m_targetIterator);
                    } else {
                        return 0;
                    }
                }
            }
            return amount;
        }
        if (isEnd(m_iterator.m_recordType)) {
            if (m_tree && m_iterator.m_textOffset > 0) {
                characters[0] = 0;
                const char *text = m_iterator.getDisplayText();
                const unsigned char *rest = m_tree->match(entry.m_text, text, characters, m_iterator.m_textOffset);
                if (rest) {
                    if (characters[0])
                        return 1;
                    if (rest < (const unsigned char *)text + m_iterator.m_textOffset)
                        return m_tree->decode(rest, maximum, characters, 1);
                }
            }
            m_rangeIterator = m_iterator;
            m_block = -1;
            m_rangeIterator.rewind();
            int amount = 0;
            if (!::isUnset(entry.m_target)) {
                characters[0] = 0;
                amount = 1;
            }
            while (m_rangeIterator.parseNext(getList(), 0)) {
                if (isAccepted(&m_rangeIterator)) {
                    const char *text = m_rangeIterator.getDisplayText();
unsigned char first = text[m_position]; int character; if ((first & 0x80) && getTreeEncoding()) { const unsigned char *position = (const unsigned char *)text + m_position; character = decodeUtf8(&position); } else { character = first; }
                    if ((!amount || character != (unsigned short)characters[amount - 1]) && amount < maximum && (!m_tree || !m_tree->isTerminal(character)))
                        characters[amount++] = character;
                }
            }
            return amount;
        }
        return 0;
    }
    return 0;
}
