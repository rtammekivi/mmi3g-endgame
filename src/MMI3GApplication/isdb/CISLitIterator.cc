/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: __sdivsi3_i4=0x08048e3c _ZN11CHeapObjectC2EhP22CHeapObjectBasePointer=0x080b6a3c _ZN11CHeapObjectD2Ev=0x080b6b00 _ZN18CHeapObjectPointerC2ERKS_=0x08cc4888 _ZN18CHeapObjectPointerC1ERKS_=0x08cc4888 _ZN18CHeapObjectPointerC2EP11CHeapObject=0x08cc48a0 _ZN18CHeapObjectPointerC2ER22CHeapObjectBasePointer=0x08cc48b4 _ZN18CHeapObjectPointerC2ER22CHeapObjectBasePointerP17CHeapObjectLoaderP13CHeapJobQueuei=0x08cc48cc _ZN18CHeapObjectPointerD2Ev=0x08cc48ec _ZN18CHeapObjectPointerD1Ev=0x08cc4900 _ZN11CDataBufferC1Ei=0x0924b5dc _ZN11CDataBufferD1Ev=0x0924b5ec _ZN14CBlockIteratorC1EPKvj=0x080b625e _ZN22CHeapObjectBasePointerC1Ev=0x080b8be0 _ZN22CHeapObjectBasePointerD1Ev=0x080b8bec _ZN17CGdbRefTableEntryC1Ev=0x08cb7080 _ZN17CGdbRefTableEntryD1Ev=0x08cb709c memset=0x0804b7cc memcpy=0x08049910 sprintf=0x0804bf58 strcpy=0x08048cd0 _ZN9CHeapLockC1ER6CMutex=0x080b8bb8 _ZN9CHeapLockD1Ev=0x080b8b88 strlen=0x0804cc08 strcmp=0x0804bcd4 _ZN14CISLitLocationC1Ev=0x0822c3c6 _ZN17CISLitReaderStateC1Ev=0x08cc73ac _ZN12CISLitReaderC1Ev=0x08cd0698 _ZN17CISLitBlockReaderC2Ev=0x08ccf6a4 _ZN17CISLitRangeReaderC1Ev=0x08cc73fc _ZN14CISLitIteratorC2Ev=0x08cc7440 _ZN10CISLitAreaC1Ev=0x08301d74 */
#include "CISLitIterator.h"
#include "CISLitHouseNumber.h"

extern "C" unsigned strlen(const char *text);
extern "C" int strcmp(const char *left, const char *right);
unsigned getTextLength(const char *text) __asm__("strlen");
extern "C" void *memcpy(void *target, const void *source, unsigned size);

static inline int isPresent(const void *data) { return data != 0; }

static inline int isMissing(const void *data) { return data == 0; }

static inline int isNotNegative(int index) { return index >= 0; }

static inline int isBelow(int index, int amount) { return index < amount; }

static inline int isElement(int result, int attribute, int expectedResult, int expectedAttribute)
{
    return (result == expectedResult) & (attribute == expectedAttribute);
}

static inline int isAtMost(int value, int limit) { return value <= limit; }

static inline int isPositive(unsigned size) { return size != 0; }

void CISLitIterator::start()
{
    m_isRestored = 0;
    m_recordAmount = 0;
    m_index.m_text = -1;
    m_index.m_element = -1;
    m_index.m_isFirst = 1;
    m_recordNumber = -1;
    m_recordType = 0;
    restoreCursor(&m_cursor);
}

void CISLitIterator::startFromPage()
{
    m_isRestored = 0;
    m_recordAmount = 0;
    int result;
    do {
        result = nextRecord();
        if (result < ResultTruncated)
            break;
        if (m_level > 0)
            continue;
        if (result < -1)
            break;
    } while (1);
    saveCursor();
    m_index.m_text = -1;
    m_index.m_element = -1;
    m_index.m_isFirst = 1;
    m_recordNumber = -1;
    m_recordType = 0;
}

void CISLitIterator::open(const char *text, unsigned blockSize, int block, void *tree, const char *data, const CISLitCursor *cursor)
{
    m_blockSize = blockSize;
    m_tree = tree;
    if (openBlock(data, text, blockSize, block) <= ResultEnd) {
        m_isRestored = 0;
        return;
    }
    if (cursor && cursor->isValid()) {
        restoreCursor(cursor);
        start();
        return;
    }
    startFromPage();
}

void CISLitIterator::rewind()
{
    if (m_index.m_text <= 0) {
        m_index.m_element = -1;
        m_index.m_isFirst = 1;
        return;
    }
    m_index.m_element = -1;
    m_index.m_isFirst = 0;
    m_elementIndex = 0;
    restore(&m_state);
    m_blockPosition.m_index = m_recordNumber + 1;
    switch (m_recordType) {
    case RecordNested:
        m_nested.restore(&m_nestedState);
        break;
    case RecordTextGroup:
        m_elementIndex = m_firstElement;
        break;
    }
}

int CISLitIterator::containsLocation(const CISLitLocationList *list, int index) const
{
    if (!list)
        return index == 0;
    if (m_locationKind != LocationKindList || !list->m_type)
        return index == 0;
    for (int i = 0; i < list->m_amount; i++) {
        if (index == list->m_indices[i])
            return 1;
    }
    return 0;
}

int CISLitIterator::getRawText(unsigned size, char *text)
{
    if ((isPositive(size) & isPresent(text)) && hasRawText() && m_rawText) {
        unsigned length = m_rawTextSize;
        if (length >= size)
            length = size - 1;
        memcpy(text, m_rawText, length);
        text[length] = 0;
        if (m_rawTextEncoding == EncodingUtf8) {
            int used = length + 1;
            expandText(text, &used, size);
        }
        return 1;
    }
    return 0;
}

const char *CISLitIterator::getText()
{
    if (m_isTextCompressed) {
        int size = getTextLength(m_text + m_textOffset) + 1;
        expandText(m_text + m_textOffset, &size, TextSize - m_textOffset);
        m_isTextCompressed = 0;
    }
    return m_text;
}

const char *CISLitIterator::getName()
{
    if (m_isNameCompressed) {
        int size = strlen(m_name) + 1;
        expandText(m_name, &size, NameSize);
        m_isNameCompressed = 0;
    }
    return m_name;
}

CISLitLocation CISLitIterator::getTarget() const { return m_target; }

int CISLitIterator::hasRanges() const
{
    return isRangeRecord() && m_ranges.hasRange();
}

int CISLitIterator::getLowestNumber()
{
    int highest;
    int lowest;
    if (!hasRanges())
        return -1;
    m_ranges.getLimits(&lowest, &highest);
    return lowest;
}

int CISLitIterator::getHighestNumber()
{
    int highest;
    int lowest;
    if (!hasRanges())
        return -1;
    m_ranges.getLimits(&lowest, &highest);
    return highest;
}

void CISLitIterator::collectCharacters(int number, const char *text, int *characters)
{
    const char *side;
    unsigned type;
    int low;
    int high;
    if (hasRanges()) {
        for (int isFound = m_ranges.first(&type, &low, &high, &side); isFound; isFound = m_ranges.next(&type, &low, &high, &side))
            collectNextCharacters(number, text, type, low, high, side, characters);
    }
}

unsigned CISLitIterator::getSides(int number)
{
    const char *side;
    unsigned type;
    int low;
    int high;
    unsigned sides = 0;
    if (hasRanges()) {
    for (int isFound = m_ranges.first(&type, &low, &high, &side); isFound; isFound = m_ranges.next(&type, &low, &high, &side)) {
        if (containsHouseNumber(number, type, low, high))
            sides |= 1 << parseLitDirection(side);
    }
    }
    return sides;
}

int CISLitIterator::getFirstRange(unsigned *type, int *low, int *high, const char **side)
{
    if (!hasRanges())
        return 0;
    return m_ranges.first(type, low, high, side);
}

int CISLitIterator::getNextRange(unsigned *type, int *low, int *high, const char **side)
{
    if (!hasRanges())
        return 0;
    return m_ranges.next(type, low, high, side);
}

int CISLitIterator::containsNumber(const CISLitLocationList *list, int number, const char *suffix)
{
    if (m_locationKind != LocationKindRange)
        return number == 0;
    unsigned type;
    int low;
    int high;
    const char *side;
    if (m_ranges.first(&type, &low, &high, &side)) {
        do {
            if (containsHouseNumber(number, type, low, high) && (isPresent(side) & isPresent(suffix)) && !strcmp(suffix, side))
                return 1;
        } while (m_ranges.next(&type, &low, &high, &side));
    }
    return 0;
}

int CISLitIterator::collectNumbers(const CISLitLocationList *list, int *characters, int amount)
{
    if (isMissing(list) | isMissing(characters))
        return 0;
    int isComplete = 1;
    for (int i = 0; i < amount; i++)
        characters[i] = 0;
    if (m_locationKind == LocationKindList) {
        rewind();
        while (parseNext(list, 0)) {
            for (int i = 0; i < list->m_amount; i++) {
                int index = getListIndex(list, i);
                if (isNotNegative(index) & isBelow(index, amount))
                    characters[index] = 1;
                else
                    isComplete = 0;
            }
        }
    }
    return isComplete;
}

int CISLitIterator::readList(CISLitLocationList *list, int mode)
{
    int level = m_level;
    if (list)
        resetLitList(list);
    int result = nextRecord();
    if (!result)
        return 0;
    if (isPresent(list) & isAtMost(mode, 1)) {
        if (isElement(result, getAttribute(), 2, 82) && getNumber() == 0x1001) {
            result = nextRecord();
            int attribute = getAttribute();
            if (isElement(result, attribute, 1, 72)) {
                list->m_type = 2;
                int offset = 0;
                do {
                    result = nextRecord();
                    if (isElement(result, getAttribute(), 2, 63)) {
                        if (list->m_amount <= 79) {
                            if ((unsigned short)m_flags >> 12 & 1)
                                offset += getNumber();
                            else
                                offset = getNumber();
                            list->m_indices[list->m_amount++] = offset;
                        }
                    }
                } while (result > ResultEnd && (result || m_level > level));
                return 2;
            }
            if (isElement(result, attribute, -1, 51)) {
                list->m_type = 1;
                int isFound = m_ranges.begin(this, 0);
                m_ranges.skip(this);
                if (isFound) {
                    nextRecord();
                    return 1;
                }
            } else if (!result && m_level < level) {
                list->m_type = result;
                return 0;
            }
        }
    }
    do {
        result = nextRecord();
    } while (result > ResultEnd && (result || m_level >= level));
    return 0;
}
