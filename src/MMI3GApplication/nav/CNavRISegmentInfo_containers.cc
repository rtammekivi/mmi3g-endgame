/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CHBByteReaderC1ERK12CMostPayload=0x08df0cd0 _ZN13CHBByteReaderD1Ev=0x08df0cec _ZN13CNavContainerC1Ev=0x08e3ecec _ZN23CNavLocationDescriptionC1Ev=0x08e3a9fc _Znwj=0x0807e738 _ZN17CNavRoadSegmentIdC1Ev=0x081b030c _ZN17CNavRoadSegmentIdD1Ev=0x081b0388 _ZN14CNavLinkNumberListC1Ei=0x08e34118 _ZN18CNavLinkNumberListC1Ei=0x08e34118 _ZN18CNavLinkNumberListD1Ev=0x08e34290 */
#include "CNavRISegmentInfoList.h"

void *operator new(unsigned size) throw();

void readSigned(CHBByteReader *reader, signed char &value) __asm__("FUN_08df0da4");
void writeSigned(CNavDataBuffer *buffer, int value) __asm__("FUN_08df0460");
int hasReadError(const CNavDataBuffer &buffer) __asm__("FUN_08df0450");

class CNavRoadSegmentId {
public:
    CNavRoadSegmentId();
    ~CNavRoadSegmentId();
    bool readFromStream(const CMostPayload &payload) __asm__("FUN_081b04b4");
    bool serialize(CNavDataBuffer &buffer) const __asm__("FUN_081b05d4");

private:
    int m_0[5];
};

class CNavLinkNumberList {
public:
    CNavLinkNumberList(int capacity);
    ~CNavLinkNumberList();
    bool write(CNavDataBuffer &buffer) const __asm__("FUN_08e3418c");
    bool readFromStream(const CMostPayload &payload) __asm__("FUN_08e3445c");

private:
    int m_0[10];
};

inline void CNavRISegmentInfo::createContainer()
{
    if (!m_container)
        m_container = new CNavContainer;
}

bool CNavRISegmentInfo::getContainer(CNavContainer &container) const
{
    bool ok = false;
    container.clear();
    if (m_container) {
        ok = true;
        container = *m_container;
    }
    return ok;
}

bool CNavRISegmentInfo::getLocation(CNavLocationDescription &location) const
{
    bool ok = false;
    location.clear();
    if (m_location) {
        ok = true;
        location = *m_location;
    }
    return ok;
}

CNavRISegmentInfo &CNavRISegmentInfo::operator=(const CNavRISegmentInfo &other)
{
    if (this != &other) {
        m_type = other.m_type;
        m_value = other.m_value;
        m_second = other.m_second;
        m_text = other.m_text;
        if (!m_location && other.m_location)
            m_location = new CNavLocationDescription;
        if (m_location && !other.m_location) {
            delete m_location;
            m_location = 0;
        }
        if (m_location)
            *m_location = *other.m_location;
        if (!m_container && other.m_container)
            m_container = new CNavContainer;
        if (m_container && !other.m_container) {
            delete m_container;
            m_container = 0;
        }
        if (m_container)
            *m_container = *other.m_container;
    }
    return *this;
}

int CNavRISegmentInfo::readNumberPair(const CMostPayload &payload)
{
    CHBByteReader reader(payload);
    reader.readCount(m_value);
    reader.readCount(m_second);
    createContainer();
    int ok;
    if (m_container) {
        CNavDataBuffer &buffer = m_container->buffer(2);
        buffer.clear();
        int value = 0;
        for (int i = 0; i < 2; i++) {
            reader.readCount(value);
            buffer.writeCount(value);
        }
        ok = reader.isReadErr() ^ 1;
    } else {
        ok = 0;
    }
    return ok;
}

int CNavRISegmentInfo::readColors(const CMostPayload &payload)
{
    int ok = 0;
    CHBByteReader reader(payload);
    unsigned char value = 0;
    reader.read(value);
    m_value = value;
    reader.read(value);
    m_second = value;
    int count = 0;
    reader.readCount(count);
    int size = count * 3;
    createContainer();
    if (m_container) {
        CNavDataBuffer &buffer = m_container->buffer(size);
        buffer.clear();
        signed char part = 0;
        for (int i = 0; i < size; i++) {
            readSigned(&reader, part);
            writeSigned(&buffer, part);
        }
        ok = reader.isReadErr() ^ 1;
    } else {
        ok = 0;
    }
    return ok;
}

int CNavRISegmentInfo::writeColors(CNavDataBuffer &buffer) const
{
    unsigned char value = m_value;
    buffer.writeByte(value);
    value = m_second;
    buffer.writeByte(value);
    int ok;
    if (m_container) {
        int size = m_container->size();
        buffer.writeCount(size / 3);
        CNavDataBuffer &data = m_container->buffer();
        data.rewind();
        for (int i = 0; i < size; i++) {
            data.readByte(&value);
            buffer.writeByte(value);
        }
        ok = hasReadError(data);
        ok ^= 1;
        data.rewind();
    } else {
        buffer.writeCount(0);
        ok = 0;
    }
    return ok;
}

int CNavRISegmentInfo::writeNumberPair(CNavDataBuffer &buffer) const
{
    int ok = 1;
    buffer.writeCount(m_value);
    buffer.writeCount(m_second);
    if (m_container) {
        if (m_container->size() == 8) {
            CNavDataBuffer &data = m_container->buffer();
            data.rewind();
            for (int i = 2; i; i--) {
                int value = 0;
                data.readCount(&value);
                buffer.writeCount(value);
            }
            ok = hasReadError(data);
            ok ^= 1;
            data.rewind();
        }
    } else {
        buffer.writeCount(0);
        buffer.writeCount(0);
        ok = 0;
    }
    return ok;
}

bool CNavRISegmentInfo::readRoadSegment(const CMostPayload &payload)
{
    CHBByteReader reader(payload);
    createContainer();
    bool ok;
    if (m_container) {
        CNavRoadSegmentId segment;
        ok = segment.readFromStream(payload);
        if (ok) {
            CNavDataBuffer &buffer = m_container->resize(20);
            buffer.clear();
            ok = segment.serialize(buffer);
        }
    } else {
        ok = false;
    }
    return ok;
}

bool CNavRISegmentInfo::readLinkNumbers(const CMostPayload &payload)
{
    CHBByteReader reader(payload);
    createContainer();
    bool ok;
    if (m_container) {
        CNavLinkNumberList numbers(16);
        ok = numbers.readFromStream(payload);
        if (ok) {
            CNavDataBuffer &buffer = m_container->resize(40);
            buffer.clear();
            ok = numbers.write(buffer);
        }
    } else {
        ok = false;
    }
    return ok;
}
