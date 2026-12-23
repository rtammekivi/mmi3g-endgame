/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CNavRISegmentInfoList.h"

class CNavStreamPayload {
public:
    virtual ~CNavStreamPayload();
    virtual void v2();
    virtual void v3();
    virtual int assign(const void *data, int size);
    virtual int read(void *data, int size);
};

class CNavLocationDescriptionStream {
public:
    enum { CAPACITY = 8192, BLOCK_SIZE = 256, BLOCK_MAXIMUM = 64 };

    const CNavLocationDescription &next(int isFirst) __asm__("FUN_08e3a358");
    bool readPayload(CNavStreamPayload &payload) __asm__("FUN_08e3a478");
    bool writePayload(CNavStreamPayload &payload) const __asm__("FUN_08e3a528");

private:
    void clear() __asm__("FUN_08e3a2d4");
    void rewind() __asm__("FUN_08e3a308");

    int m_0;
    int m_count;
    int m_index;
    CNavLocationDescription m_location;
    CNavDataBuffer m_buffer;
};

bool readLocation(CNavLocationDescription *location, CNavDataBuffer &buffer) __asm__("FUN_08e3b0f8");

const CNavLocationDescription &CNavLocationDescriptionStream::next(int isFirst)
{
    bool isRead = false;
    if (m_count > 0) {
        if (isFirst)
            rewind();
        if (isFirst ? m_index == 0 : m_index > 0 && m_index < m_count) {
            isRead = readLocation(&m_location, m_buffer);
            m_index++;
            if (m_index >= m_count)
                m_index = -1;
        }
    }
    if (!isRead) {
        m_location.clear();
        m_index = -1;
    }
    return m_location;
}

bool CNavLocationDescriptionStream::readPayload(CNavStreamPayload &payload)
{
    char data[BLOCK_SIZE];
    clear();
    m_buffer.reset(CAPACITY);
    int size;
    int blocks = 0;
    do {
        size = payload.read(data, BLOCK_SIZE);
        if (size)
            m_buffer.writeData(data, size);
    } while (size == BLOCK_SIZE && ++blocks < BLOCK_MAXIMUM);
    rewind();
    return m_count > 0;
}

bool CNavLocationDescriptionStream::writePayload(CNavStreamPayload &payload) const
{
    const char *data = m_buffer.data();
    int length = m_buffer.length();
    payload.read(const_cast<char *>(data), length);
    return true;
}
