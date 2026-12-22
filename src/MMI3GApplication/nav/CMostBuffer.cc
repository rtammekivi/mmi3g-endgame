/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: _ZN11CMostBufferC2EPcj=0x08e9cbc0 _ZN11CTextWriterC1EPcj=0x08e9cc34 */
#include "CMostBuffer.h"
#include "MOSTStream.h"

CTextWriter::CTextWriter(char *data, unsigned int size)
    : CMostBuffer(data, size)
{
    m_position = 0;
    m_count = 0;
    clear();
}

int CTextWriter::add(unsigned int first, unsigned int second, unsigned int third)
{
    unsigned int start = m_position;
    if (m_count * 3u >= getCapacity())
        return 0;
    if (!writeChar(getData(), getSize(), &m_position, first)) {
        m_position = start;
        return 0;
    }
    if (!writeChar(getData(), getSize(), &m_position, second)) {
        m_position = start;
        return 0;
    }
    if (!writeChar(getData(), getSize(), &m_position, third)) {
        m_position = start;
        return 0;
    }
    m_count++;
    return 1;
}

int CMessageWriter::setSize(unsigned int position, unsigned int size)
{
    return writeInt(getData(), getSize(), &position, size);
}

int CMessageWriter::setCount(unsigned int position, unsigned int count)
{
    return writeShort(getData(), getSize(), &position, count);
}

int CMessageWriter::addText(const CTextWriter &text)
{
    unsigned int start = m_position;
    if (!writeShort(getData(), getSize(), &m_position, 1)) {
        m_position = start;
        return 0;
    }
    unsigned int length = text.getLength();
    int count = text.getCount();
    if (!writeInt(getData(), getSize(), &m_position, length + 2)) {
        m_position = start;
        return 0;
    }
    if (!writeShort(getData(), getSize(), &m_position, count)) {
        m_position = start;
        return 0;
    }
    m_position += text.copyTo(getData() + m_position, text.getUsedSize());
    return 1;
}

int CMessageWriter::addSymbols(unsigned int symbols)
{
    unsigned int start = m_position;
    if (!writeShort(getData(), getSize(), &m_position, 3)) {
        m_position = start;
        return 0;
    }
    if (!writeInt(getData(), getSize(), &m_position, 4)) {
        m_position = start;
        return 0;
    }
    if (!writeInt(getData(), getSize(), &m_position, symbols)) {
        m_position = start;
        return 0;
    }
    return 1;
}

int CMessageWriter::addDistance(const void *data)
{
    unsigned int start = m_position;
    if (!writeShort(getData(), getSize(), &m_position, 2)) {
        m_position = start;
        return 0;
    }
    unsigned int length = getSpeedDataSize(data);
    if (!writeInt(getData(), getSize(), &m_position, length + 4)) {
        m_position = start;
        return 0;
    }
    if (!writeInt(getData(), getSize(), &m_position, length)) {
        m_position = start;
        return 0;
    }
    if (!packSpeedData(data, getData() + m_position, getSize() - m_position - 1)) {
        m_position = start;
        return 0;
    }
    m_position += length;
    return 1;
}
