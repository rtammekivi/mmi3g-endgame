/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: memcpy=0x08049910 strlen=0x0804cc08 */
#include "CISLitIterator.h"
#include "CISLitHouseNumber.h"

extern "C" unsigned strlen(const char *text);
unsigned getTextLength(const char *text) __asm__("strlen");
extern "C" void *memcpy(void *target, const void *source, unsigned size);

static inline int isPresent(const void *data) { return data != 0; }

static inline int isPair(int type) { return type == CISLitIterator::RecordFirstRange || type == CISLitIterator::RecordLastRange; }
static inline int isRangeRecord(int type)
{
    if (isPair(type))
        return 1;
    if (type == CISLitIterator::RecordRangeList)
        return 1;
    return type == CISLitIterator::RecordRange;
}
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
    return isRangeRecord(m_recordType) && m_ranges.hasRange();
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
