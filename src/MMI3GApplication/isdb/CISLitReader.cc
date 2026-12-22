/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: memcpy=0x08049910 __movstrSI12_i4=0x0804d180 _ZN14CISLitLocationC1Ev=0x0822c3c6 _ZN14CISLitLocationC1Eit=0x08c9e3b0 _ZN15CISLitPathEntryC1Ev=0x08cc73a0 _ZN17CISLitReaderStateC1Ev=0x08cc73ac _ZN17CISLitBlockHeaderC1Ev=0x08ccf690 _ZN12CISLitReaderC2Ev=0x08cd0698 _ZN12CISLitCursorC1Ev=0x08cc71b4 */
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
    m_type = 0;
    return next(type, low, high, side);
}
