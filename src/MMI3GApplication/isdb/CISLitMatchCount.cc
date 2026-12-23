/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN14CISLitLocationC1Ev=0x0822c3c6 */
#include "CISLitSearch.h"

static inline int isSame(const void *first, const void *second) { return first == second; }

static inline int isUnknown(int value)
{
    if (value)
        return 0;
    return 1;
}

static inline int isEnd(int type) { return type == CISLitIterator::RecordCrossingEnd; }

static inline int isPositive(int value) { return value > 0; }

int CISLitSearch::countMatches(const char *text, int size)
{
    int amount = 0;
    int lastPosition = 0;
    int position = 0;
    int index = m_textIndex;
    m_iterator.rewind();
    for (int i = 0; i < m_textIndex; i++) {
        if (!m_iterator.parseNext(getList(), 0))
            break;
    }
    CISLitDatabaseIterator *iterator = &m_iterator;
    int recordAmount = 0;
    CISLitDatabaseIterator *const start = iterator;
    int isFound;
    do {
        isFound = iterator->parseNext(getList(), 0);
        if (!isFound) {
            if (!isTreeWanted() || recordAmount > 50)
                break;
            if (isSame(iterator, start) & isPositive(amount)) {
                iterator = &m_rangeIterator;
                *iterator = *start;
            }
            do {
                if (!iterator->next() || !iterator->isCrossing() || iterator->m_textAmount)
                    break;
                iterator->rewind();
                if (!iterator->parseNext(getList(), 0))
                    break;
                if (iterator->hasIndex() && !isEnd(iterator->m_recordType)) {
                    isFound = 1;
                    if (isUnknown(amount))
                        index = 0;
                }
            } while (isEnd(iterator->m_recordType));
            if (!isFound)
                break;
        }
        recordAmount++;
        const char *name = iterator->getDisplayText();
        if (iterator->m_recordType == CISLitIterator::RecordNested) {
            CISLitLocation location = iterator->m_nestedStart;
            if (m_textIterator.position(&location, 0, 0) != 1)
                break;
            name = getIteratorText(&m_textIterator);
        }
        short characters[2];
        characters[0] = 0;
        position++;
        int result;
        if (m_tree)
            result = m_tree->match(text, name, characters, size) == 0;
        else
            result = compareLitText(text, name, size);
        if (!result) {
            if (!amount)
                position = 1;
            amount++;
            lastPosition = position;
        } else {
            if (result < 0 && !isTreeWanted())
                break;
            if (!amount) {
                index++;
                position = 0;
            }
        }
    } while (isFound);
    if (!amount)
        return 0;
    m_textIndex = index;
    m_firstIndex = amount;
    m_lastIndex = lastPosition;
    return amount;
}
