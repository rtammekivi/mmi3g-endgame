/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN13CPackIteratorC1ERKi=0x08204580 */
#include "CNavTrace.h"

extern const CNavTraceChannel packerTrace __asm__("d_09b9e6ec");
extern const char s_notInitialized[] __asm__("s_094235f0");

class CPackIterator {
public:
    CPackIterator() {}
    CPackIterator(const int &position);

private:
    int m_position;
};

class CPackStream {
public:
    int getSize() __asm__("FUN_082046bc");
    int getStart() __asm__("FUN_08204154");
    int append(const int &value) __asm__("FUN_08204f78");
    void append(const CPackIterator &position) __asm__("FUN_08204594");
    void skip(int size) __asm__("FUN_08204140");
};

class CPackBuffer {
public:
    void init(int start, int size) __asm__("FUN_08229b88");
    int getPosition() __asm__("FUN_08229464");
    int append(int value) __asm__("FUN_08229ca4");

private:
    int m_values[5];
};

class CPackVector {
public:
    int getX() __asm__("FUN_0822949a");
    int getY() __asm__("FUN_0822947a");
    int getZ() __asm__("FUN_0822948a");
};

class CGrmVectorPacker {
public:
    int init(CPackStream *stream) __asm__("FUN_082294f4");
    int add(CPackVector *vector) __asm__("FUN_08229628");
    int isOpen() __asm__("FUN_082294e4");
    void writeHeader(unsigned short count, int end) __asm__("FUN_082295dc");

private:
    int m_isInitialized;
    unsigned short m_count;
    CPackBuffer m_buffer;
    int m_start;
    unsigned short m_minimumSize;
    CPackStream *m_stream;
};

int CGrmVectorPacker::init(CPackStream *stream)
{
    m_count = 0;
    if ((unsigned int)stream->getSize() > m_minimumSize) {
        m_stream = stream;
        stream->append(143);
        m_start = m_stream->getStart();
        m_stream->append(CPackIterator(0));
        m_stream->append(CPackIterator(0));
        m_buffer.init(m_stream->getStart(), m_stream->getSize());
        m_isInitialized = 1;
        return 1;
    }
    m_isInitialized = 0;
    return 0;
}

int CGrmVectorPacker::add(CPackVector *vector)
{
    if (isOpen() && m_stream) {
        int start = m_buffer.getPosition();
        int isAdded = 0;
        if (m_buffer.append(vector->getX()) && m_buffer.append(vector->getY()) && m_buffer.append(vector->getZ())) {
            isAdded = 1;
            m_count++;
            int end = m_buffer.getPosition();
            m_stream->skip(end - start);
            writeHeader(m_count, end);
        }
        return isAdded;
    }
    navTrace(packerTrace, s_notInitialized);
    return 0;
}
