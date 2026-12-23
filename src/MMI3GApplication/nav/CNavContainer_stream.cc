/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CHBByteReaderC1ERK12CMostPayload=0x08df0cd0 _ZN13CHBByteReaderD1Ev=0x08df0cec _ZN14CNavDataBufferC1Ei=0x08defe44 _Znwj=0x0807e738 atexit=0x0804bfac */
#include "navStreamObject.h"

void *operator new(unsigned size) throw();
inline void *operator new(unsigned, void *place) throw()
{
    return place;
}
extern "C" int atexit(void (*handler)());
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void copyBuffer(CNavDataBuffer *target, const CNavDataBuffer &source) __asm__("FUN_08df096c");
void readData(CHBByteReader *reader, int size, CNavDataBuffer &data) __asm__("FUN_08df1094");
void destroyFallbackBuffer() __asm__("FUN_08e3ee48");
extern const char containerFile[] __asm__("s_0986a17c");
extern bool isFallbackCreated __asm__("d_09d110f8");
extern CNavDataBuffer fallbackBuffer __asm__("d_09d11100");

class CNavContainer {
public:
    enum { CAPACITY_MAXIMUM = 4096, CAPACITY_MINIMUM = 4 };

    virtual ~CNavContainer();
    void clear() __asm__("FUN_08e3ed14");
    int size() const __asm__("FUN_08e3edd4");
    CNavDataBuffer &buffer(int capacity) __asm__("FUN_08e3ee64");
    void copy(const CNavContainer &other) __asm__("FUN_08e3ef18");
    bool readFromStream(const CMostPayload &payload) __asm__("FUN_08e3efec");

private:
    CNavDataBuffer *m_buffer;
};

CNavDataBuffer &CNavContainer::buffer(int capacity)
{
    if (!m_buffer) {
        if (capacity > CAPACITY_MAXIMUM)
            capacity = CAPACITY_MAXIMUM;
        m_buffer = new CNavDataBuffer(capacity);
        if (!m_buffer) {
            m_buffer = new CNavDataBuffer(CAPACITY_MINIMUM);
            if (!m_buffer) {
                if (!isFallbackCreated) {
                    new (&fallbackBuffer) CNavDataBuffer(CAPACITY_MINIMUM);
                    isFallbackCreated = true;
                    atexit(destroyFallbackBuffer);
                }
                if (!m_buffer)
                    hbAssertFailed(121, containerFile);
                return fallbackBuffer;
            }
        }
    }
    return *m_buffer;
}

void CNavContainer::copy(const CNavContainer &other)
{
    clear();
    if (other.m_buffer) {
        CNavDataBuffer &data = buffer(other.size());
        if (m_buffer)
            copyBuffer(&data, *other.m_buffer);
    }
}

bool CNavContainer::readFromStream(const CMostPayload &payload)
{
    bool isRead = true;
    clear();
    CHBByteReader reader(payload);
    unsigned short size = 0;
    reader.read(size);
    if (!reader.isReadErr() && size) {
        CNavDataBuffer &data = buffer(size);
        if (!m_buffer) {
            hbAssertFailed(147, containerFile);
            isRead = false;
        } else {
            readData(&reader, size, data);
            if (reader.isReadErr()) {
                clear();
                isRead = false;
            }
        }
    }
    return isRead;
}
