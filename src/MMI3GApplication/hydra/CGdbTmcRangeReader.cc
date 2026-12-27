/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN18CGdbTmcRangeReaderC1Ev=0x09252224 _ZN14CBlockIteratorC1EPKvj=0x080b625e */
#include "CGdbTmcRangeReader.h"

void CGdbTmcLocation::set(unsigned value)
{
    m_country = value >> 26;
    m_table = value >> 20;
    m_direction = value >> 17;
    m_code = value >> 1;
    m_isReverse = value;
    m_isFirst = 0;
    m_isLast = 0;
}

CGdbTmcRangeReader::CGdbTmcRangeReader() : m_reader(0, 0)
{
    m_isOpen = 0;
    m_isValid = 0;
    m_hasHeader = 0;
    m_size = -1;
    m_numberOfRanges = -1;
    m_range = -1;
    m_isShort = 0;
    m_isList = 0;
    m_kind = -1;
    m_hasNextSegment = 0;
    m_nextSegment = -1;
    m_data = 0;
    m_segment = -1;
    m_location.set(0);
    m_values[0] = 0;
    m_count = -1;
}

void CGdbTmcRangeReader::readHeader()
{
    char bytes[4];
    if (m_hasHeader || !m_isOpen)
        return;
    if (!m_data) {
        m_size = 0;
        m_hasHeader = 1;
        return;
    }
    m_kind = m_reader.readUInt8();
    int sign = m_kind;
    unsigned kind = static_cast<unsigned char>(m_kind);
    if (sign < 0) {
        m_size = 4;
        m_numberOfRanges = 0;
        m_isList = 0;
        unsigned char second = m_reader.readUInt8();
        unsigned char third = m_reader.readUInt8();
        unsigned char fourth = m_reader.readUInt8();
        unsigned location = (kind & 127) << 24 | second << 16 | third << 8 | fourth;
        m_location.set(location & ValueMask);
    } else if (kind >> 6 & 1) {
        m_isList = 0;
        m_numberOfRanges = 1;
        if (!(kind >> 5 & 1))
            m_numberOfRanges = m_reader.readUInt8();
        if (static_cast<unsigned char>(m_kind) >> 3 & 1)
            m_isShort = 1;
        else
            m_isShort = 0;
        if (m_numberOfRanges == 1)
            m_size = 1;
        else
            m_size = 2;
        if (m_isShort)
            m_size += m_numberOfRanges;
        else
            m_size += m_numberOfRanges * 2;
        m_size += m_numberOfRanges * 4 + 4;
    } else {
        m_isList = 1;
        m_numberOfRanges = m_reader.readUInt8();
        if (static_cast<unsigned char>(m_kind) >> 3 & 1)
            m_isShort = 1;
        else
            m_isShort = 0;
        m_size = m_reader.readUInt16();
    }
    m_hasNextSegment = 0;
    m_hasHeader = 1;
}

void CGdbTmcRangeReader::restart()
{
    m_reader.set(m_data, 0);
    if (m_data) {
        m_range = 0;
        m_isOpen = 1;
        m_count = 0;
        m_segment = -1;
        m_hasHeader = 0;
        m_size = -1;
        m_isValid = 1;
        readHeader();
    } else {
        m_isOpen = 0;
        m_segment = -1;
        m_size = -1;
        m_range = 0;
        m_count = 0;
        m_hasHeader = 0;
        m_isValid = 1;
    }
}

void CGdbTmcRangeReader::setData(const char *data)
{
    m_data = data;
    m_reader.set(data, 0);
    m_isOpen = 1;
    m_range = 0;
    m_segment = -1;
    m_size = -1;
    m_count = 0;
    m_hasHeader = 0;
}

inline void CGdbTmcRangeReader::readNextSegment()
{
    if (!m_hasNextSegment) {
        if (m_isShort)
            m_nextSegment = m_reader.readUInt8();
        else
            m_nextSegment = (short)m_reader.readUInt16();
        m_hasNextSegment = 1;
    }
}

inline void CGdbTmcRangeReader::readElement()
{
    unsigned value = m_reader.readUInt32();
    if (value)
        m_values[m_count++] = value & ValueMask;
}

inline void CGdbTmcRangeReader::readElements()
{
    int amount = m_reader.readUInt8();
    for (int i = 0; i < amount; i++) {
        unsigned value = m_reader.readUInt32();
        if ((m_count < MaxElements) & (value != 0))
            m_values[m_count++] = value & ValueMask;
    }
}

void CGdbTmcRangeReader::next()
{
    if (!m_data)
        return;
    if (m_size <= 0) {
        m_count = 0;
        m_isValid = 0;
        return;
    }
    m_segment++;
    if (!m_isList && !m_numberOfRanges) {
        m_count = 1;
        m_isValid = m_segment == 0;
        return;
    }
    if (!m_isList) {
        if (m_segment == 0) {
            m_count = 0;
            readElement();
            m_hasNextSegment = 0;
            m_isValid = 1;
            return;
        }
        m_isValid = 0;
        if (reinterpret_cast<const char *>(m_reader.getData()) - m_data >= m_size)
            return;
        readNextSegment();
        if (m_segment >= m_nextSegment) {
            m_count = 0;
            readElement();
            m_isValid = 1;
            m_hasNextSegment = 0;
            m_range++;
        }
    } else {
        if (m_segment == 0) {
            m_count = 0;
            readElements();
            m_isValid = 1;
            m_hasNextSegment = 0;
            return;
        }
        m_isValid = 0;
        if (reinterpret_cast<const char *>(m_reader.getData()) - m_data >= m_size)
            return;
        readNextSegment();
        if (m_segment >= m_nextSegment) {
            m_count = 0;
            readElements();
            m_isValid = 1;
            m_range++;
            m_hasNextSegment = 0;
        }
    }
}

CGdbTmcLocation CGdbTmcRangeReader::get(int index) const
{
    char bytes[4];
    CGdbTmcLocation location;
    if (index < 0 || index >= m_count) {
        location.set(0);
        return location;
    }
    if (!m_isList && !m_numberOfRanges)
        return m_location;
    location.set(m_values[index]);
    return location;
}
