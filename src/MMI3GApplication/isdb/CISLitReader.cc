/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: __sdivsi3_i4=0x08048e3c _ZN11CHeapObjectC2EhP22CHeapObjectBasePointer=0x080b6a3c _ZN11CHeapObjectD2Ev=0x080b6b00 _ZN18CHeapObjectPointerC2ERKS_=0x08cc4888 _ZN18CHeapObjectPointerC1ERKS_=0x08cc4888 _ZN18CHeapObjectPointerC2EP11CHeapObject=0x08cc48a0 _ZN18CHeapObjectPointerC2ER22CHeapObjectBasePointer=0x08cc48b4 _ZN18CHeapObjectPointerC2ER22CHeapObjectBasePointerP17CHeapObjectLoaderP13CHeapJobQueuei=0x08cc48cc _ZN18CHeapObjectPointerD2Ev=0x08cc48ec _ZN18CHeapObjectPointerD1Ev=0x08cc4900 _ZN11CDataBufferC1Ei=0x0924b5dc _ZN11CDataBufferD1Ev=0x0924b5ec _ZN14CBlockIteratorC1EPKvj=0x080b625e _ZN22CHeapObjectBasePointerC1Ev=0x080b8be0 _ZN22CHeapObjectBasePointerD1Ev=0x080b8bec _ZN17CGdbRefTableEntryC1Ev=0x08cb7080 _ZN17CGdbRefTableEntryD1Ev=0x08cb709c memset=0x0804b7cc memcpy=0x08049910 sprintf=0x0804bf58 strcpy=0x08048cd0 _ZN9CHeapLockC1ER6CMutex=0x080b8bb8 _ZN9CHeapLockD1Ev=0x080b8b88 __movstrSI12_i4=0x0804d180 _ZN14CISLitLocationC1Ev=0x0822c3c6 _ZN14CISLitLocationC1Eit=0x08c9e3b0 _ZN15CISLitPathEntryC1Ev=0x08cc73a0 _ZN17CISLitReaderStateC1Ev=0x08cc73ac _ZN17CISLitBlockHeaderC1Ev=0x08ccf690 _ZN12CISLitReaderC2Ev=0x08cd0698 _ZN12CISLitCursorC1Ev=0x08cc71b4 _ZN17CISLitBlockReaderC2Ev=0x08ccf6a4 _ZN17CISLitRangeReaderC1Ev=0x08cc73fc */
#include "CISLitReader.h"

static inline int isPresent(const void *data) { return data != 0; }
static inline int isMissing(const void *data) { return data == 0; }

CISLitCursor::CISLitCursor() { reset(); }

void CISLitCursor::reset()
{
    m_textOffset = 0xffff;
    m_dataOffset = 0xffff;
    m_block = -1;
    m_size = 0;
    m_length = 0;
    m_text[0] = 0;
    m_textLength = 0;
    m_start = 0;
    m_depth = 0;
    m_first = 0;
    m_last = 0;
    m_kind = -1;
    m_mode = 0;
    m_state = 0;
    m_flags = 0;
    m_attribute = 0;
    m_count = 0;
}

int CISLitCursor::isValid() const
{
    return m_block > 0 && (short)m_textOffset != -1 && m_size;
}

CISLitPathEntry::CISLitPathEntry() { initialise(0); }

void CISLitPathEntry::initialise(const char *data)
{
    m_data = data;
    m_offset = 0;
    m_type = 0;
    m_length = 0;
    m_flags = 0;
    m_count = 0;
    m_begin = 0;
    m_end = 0;
    m_firstChild = -1;
    m_lastChild = -1;
}

CISLitReaderState::CISLitReaderState()
{
    m_data = 0;
    m_index = 0;
}

void CISLitBlockHeader::reset()
{
    m_data = 0;
    m_text = 0;
    m_size = 0;
    m_version = m_start = -1;
    m_block = -1;
}

CISLitReader::CISLitReader()
{
    m_text = 0;
    m_header = 0;
    m_isFinished = 0;
    m_level = 0;
    m_flags = 0;
    m_begin = 0;
    m_end = 0;
    m_parentType = 0;
    m_parentIndex = 0;
    m_key = 0;
    m_value = 0;
}

int CISLitReader::open(const char *data, const char *text, const CISLitBlockHeader *header, const CISLitLocation *position, int parent)
{
    m_level = 0;
    m_header = header;
    m_position = *position;
    m_isFinished = 0;
    m_text = text;
    m_entries[0].initialise(data);
    m_entries[0].m_parent = parent;
    m_parent.reset();
    if (header && header->isSupported() & isPresent(data) && text && *(const short *)data == RecordMark)
        return 1;
    m_header = 0;
    return ResultInvalid;
}

void CISLitReader::save(CISLitReaderState *state) const
{
    state->m_entry = m_entries[m_level];
    state->m_data = m_text;
    state->m_index = m_position.m_index;
    state->m_next = m_next;
}

void CISLitReader::restore(const CISLitReaderState *const state)
{
    m_level = 0;
    m_entries[0] = state->m_entry;
    m_text = state->m_data;
    m_position.m_index = state->m_index;
    m_next = state->m_next;
    m_isFinished = 0;
}

CISLitBlockHeader::CISLitBlockHeader() { reset(); }

int CISLitBlockReader::openBlock(const char *data, const char *text, unsigned short size, int block)
{
    if (isMissing(data) | isMissing(text))
        return ResultInvalid;
    m_lastIndex = -1;
    m_isFirst = 1;
    m_cursor.m_length = 0;
    m_cursor.m_mode = 0;
    m_cursor.m_state = 0;
    m_cursor.m_flags = 0;
    m_blockPosition.m_block = block;
    m_blockPosition.m_index = -1;
    m_blockHeader.reset();
    m_blockHeader.m_text = text;
    m_blockHeader.m_size = size;
    m_blockHeader.m_data = data;
    m_blockHeader.m_version = *(const short *)(data + 8);
    m_records = 0;
    m_range.m_type = -1;
    m_range.m_length = 0;
    return open(data + 2 * *(const unsigned short *)(data + 2), text, &m_blockHeader, &m_blockPosition, 0);
}

void CISLitBlockReader::saveCursor()
{
    m_cursor.m_start = m_blockHeader.m_start;
    m_cursor.m_block = m_blockHeader.m_block;
    m_cursor.m_size = m_blockHeader.m_size;
    m_cursor.m_textOffset = m_text - m_blockHeader.m_text;
    m_cursor.m_dataOffset = (m_entries[m_level].m_data - m_blockHeader.m_data) >> 1;
}

void CISLitBlockReader::restoreCursor(const CISLitCursor *cursor)
{
    if (&m_cursor != cursor)
        m_cursor = *cursor;
    m_blockHeader.m_start = m_cursor.m_start;
    m_blockHeader.m_block = m_cursor.m_block;
    m_blockHeader.m_size = m_cursor.m_size;
    m_blockPosition.m_index = 0;
    m_isFirst = 0;
    m_records = m_blockHeader.m_data + 2 * m_cursor.m_dataOffset;
    open(m_records, m_blockHeader.m_text + m_cursor.m_textOffset, &m_blockHeader, &m_blockPosition, 0);
}

int CISLitBlockReader::follow(const CISLitContinuation *continuation)
{
    if (continuation->m_offset < m_blockHeader.m_size && !m_isFirst && isPresent(m_header) && m_records) {
        CISLitLocation position(m_blockPosition.m_block, continuation->m_index);
        if (open(m_records, m_blockHeader.m_text + continuation->m_offset, &m_blockHeader, &position, 0) > ResultTruncated) {
            setNext(continuation->m_block, continuation->m_nextIndex);
            m_blockPosition = position;
            return 1;
        }
        return 0;
    }
    return 0;
}

void CISLitBlockReader::getRange(CISLitRecordRange *range) const { *range = m_range; }

void CISLitRangeReader::getLimits(int *lowest, int *highest)
{
    if (hasRange() && m_highest < 0) {
        const char *side;
        unsigned type;
        int low;
        int high;
        if (first(&type, &m_lowest, &m_highest, &side)) {
            while (next(&type, &low, &high, &side)) {
                if (m_lowest > low)
                    m_lowest = low;
                if (m_highest < high)
                    m_highest = high;
            }
        } else {
            m_lowest = -1;
            m_highest = -1;
        }
    }
    *lowest = m_lowest;
    *highest = m_highest;
}

int CISLitRangeReader::first(unsigned *type, int *low, int *high, const char **side)
{
    if (!hasRange())
        return 0;
    restore(&m_start);
    m_index = 0;
    m_isComplete = 0;
    return next(type, low, high, side);
}

extern const char s_noLitSide[] __asm__("s_09827adc");
extern const char s_litSides[][2] __asm__("d_09827ac8");

static inline int isSame(int first, int second) { return first == second; }

inline int CISLitRangeReader::isInside(const CISLitReader *reader, int result) const
{
    if (result <= ResultEnd)
        return 0;
    if (!result) {
        if (reader->m_level <= m_startLevel)
            return 0;
    }
    if (reader->m_level <= m_startLevel) {
        if (result <= ResultLast)
            return 0;
    }
    return 1;
}

int CISLitRangeReader::begin(CISLitReader *reader, int isPeek)
{
    m_startLevel = reader->m_level;
    m_isActive = 0;
    m_lowest = -1;
    m_highest = -1;
    m_index = 0;
    if (reader->next() != 2 || reader->getAttribute() != 82 || reader->getNumber() != 0x1002)
        return 0;
    m_sideBits = 0;
    m_sides = 0;
    int result;
    for (result = reader->next(); isInside(reader, result); result = reader->next()) {
        switch (reader->getAttribute()) {
        case 89:
            if (reader->getNumber() > 7)
                m_sides = reader->m_text;
            else
                m_sides = s_litSides[reader->getNumber()];
            break;
        case 88:
            m_sideBits = reader->getNumber();
            break;
        }
    }
    if (result == ResultLast) {
        m_isActive = reader->m_entries[reader->m_level].m_flags;
        if (!isPeek) {
            reader->save(&m_start);
            if (reader != this)
                (CISLitReader &)*this = *reader;
        }
    } else {
        m_isActive = 0;
    }
    return 1;
}

void CISLitRangeReader::skip(CISLitReader *reader)
{
    if (reader->m_level >= m_startLevel) {
        int result;
        do {
            result = reader->next();
        } while (result > ResultEnd && (result || reader->m_level > m_startLevel));
    }
}

int CISLitRangeReader::next(unsigned *type, int *low, int *high, const char **side)
{
    if (m_isComplete)
        return 0;
    *low = -1;
    *high = -1;
    int number = -1;
    *type = (unsigned)-1;
    *side = s_noLitSide;
    int result;
    for (result = CISLitReader::next(); isInside(this, result); result = CISLitReader::next()) {
        switch (getAttribute()) {
        case 49:
            *low = getNumber();
            break;
        case 48:
            *high = getNumber();
            break;
        case 50:
            *type = getNumber();
            break;
        case 105:
        case 515:
            number = getNumber();
            break;
        }
    }
    if (result != ResultLast)
        m_isComplete = 1;
    if (number >= 0 && *low < 0 && m_sides) {
        *type = number & 3;
        number >>= 2;
        int index = number & ((1 << m_sideBits) - 1);
        number >>= index;
        int position = index * 2;
        int direction = (unsigned char)m_sides[position];
        if (index & 1)
            direction >>= 4;
        else
            direction &= 15;
        *side = getLitDirectionName(direction);
        *low = number;
        if (*type == 0) {
            *high = number;
        } else {
            if (m_isComplete)
                return 0;
            number = -1;
            for (result = CISLitReader::next(); isInside(this, result); result = CISLitReader::next()) {
                if (isSame(getAttribute(), 515) | isSame(getAttribute(), 105))
                    number = getNumber();
            }
            if (number < 0)
                return 0;
            *high = *low + number;
            if (result != ResultLast)
                m_isComplete = 1;
        }
    }
    if (*type == 1) {
        *low *= 2;
        *high *= 2;
    } else if (*type == 2) {
        *low = *low * 2 | 1;
        *high = *high * 2 | 1;
    }
    m_index++;
    return 1;
}
