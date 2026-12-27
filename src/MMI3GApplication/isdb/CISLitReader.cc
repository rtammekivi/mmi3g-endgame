/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: memcpy=0x08049910 __movstrSI12_i4=0x0804d180 _ZN14CISLitLocationC1Ev=0x0822c3c6 _ZN14CISLitLocationC1Eit=0x08c9e3b0 _ZN15CISLitPathEntryC1Ev=0x08cc73a0 _ZN17CISLitReaderStateC1Ev=0x08cc73ac _ZN17CISLitBlockHeaderC1Ev=0x08ccf690 _ZN12CISLitReaderC2Ev=0x08cd0698 _ZN12CISLitCursorC1Ev=0x08cc71b4 _ZN17CISLitBlockReaderC2Ev=0x08ccf6a4 */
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
    m_offsets[0] = 0;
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

int CISLitBlockReader::nextRecord()
{
    int result = next();
    switch (result) {
    case ResultEnd:
        if (!m_level) {
            if (m_isFirst) {
                m_isFirst = 0;
                m_blockPosition.m_index = 0;
                m_records = m_entries[m_level].m_data;
                m_range.m_type = 0;
                m_range.m_length = m_text - m_blockHeader.m_text;
                m_range.m_first = m_next.m_block;
                m_range.m_last = m_next.m_index;
            } else {
                m_blockPosition.m_index++;
                if (m_entries[m_level].m_data == m_records) {
                    m_range.m_type = m_blockPosition.m_index;
                    m_range.m_length = m_text - m_blockHeader.m_text;
                    m_range.m_first = m_next.m_block;
                    m_range.m_last = m_next.m_index;
                }
            }
        }
        m_position = m_blockPosition;
        break;
    case ResultLast:
        if (!m_level)
            m_blockPosition.m_index++;
        break;
    case ResultTruncated:
        if (!m_level)
            m_blockPosition.m_index++;
        break;
    case 2:
        switch (m_value) {
        case 37:
            m_cursor.m_first = (int)m_begin;
            break;
        case 38:
            m_cursor.m_last = (int)m_begin;
            break;
        case 41:
            m_cursor.m_depth = (int)m_begin;
            break;
        case 70:
            m_blockHeader.m_block = (int)m_begin;
            break;
        case 1028:
            m_cursor.m_mode = (int)m_begin;
            break;
        case 1027:
            m_cursor.m_state = (int)m_begin;
            break;
        case 1055:
            m_cursor.m_kind = (int)m_begin;
            break;
        case 1056:
            m_cursor.m_flags = (int)m_begin;
            break;
        case 91:
            if ((unsigned short)m_flags >> 12 & 1)
                m_lastIndex = (unsigned char)(int)m_begin + m_lastIndex;
            else
                m_lastIndex = (unsigned char)(int)m_begin;
            break;
        }
        break;
    case 4:
        m_point.m_x = ((int)m_begin << m_cursor.m_depth) + m_cursor.m_first;
        m_point.m_y = ((int)m_end << m_cursor.m_depth) + m_cursor.m_last;
        break;
    case 5:
    case 6:
        if (m_value == 93 && m_isFirst && m_lastIndex >= 0) {
            while (m_cursor.m_length < m_lastIndex)
                m_cursor.m_text[m_cursor.m_length++] = 0;
            m_cursor.m_text[m_lastIndex] = m_parentIndex;
            m_cursor.m_offsets[m_lastIndex] = m_parentType - (int)m_blockHeader.m_text;
            if (m_cursor.m_length == m_lastIndex)
                m_cursor.m_length = m_lastIndex + 1;
        }
        break;
    case 7:
        if (m_value == 1082 && m_isFirst) {
            m_cursor.m_count = m_parentIndex;
            m_cursor.m_attribute = m_parentType - (int)m_blockHeader.m_text;
        }
        break;
    }
    return result;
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

CISLitBlockReader::CISLitBlockReader()
{
    m_isFirst = 1;
    m_lastIndex = -1;
    m_point.m_x = 0;
    m_point.m_y = 0;
    m_range.m_type = 0;
    m_records = 0;
}
