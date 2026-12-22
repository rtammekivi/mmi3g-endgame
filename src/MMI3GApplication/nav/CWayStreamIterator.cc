/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
#include "CNavTrace.h"

extern const char s_bufferLock[] __asm__("s_09423b54");
extern const char s_seekLock[] __asm__("s_09423b7c");
extern const char s_nextLock[] __asm__("s_09423b94");
extern const char s_previousLock[] __asm__("s_09423bac");
extern const char s_iteratorFile[] __asm__("s_094239a0");
extern const char s_noNextBuffer[] __asm__("s_094239f8");
extern const char s_nextBufferDiffers[] __asm__("s_09423a54");
extern const char s_noPreviousBuffer[] __asm__("s_09423a98");
extern const char s_previousBufferDiffers[] __asm__("s_09423af4");

void lockNdl(const char *name) __asm__("FUN_08ea3cac");
void unlockNdl(const char *name, int line) __asm__("FUN_08ea3d14");
void releaseNdl(const char *name, int line) __asm__("FUN_08235cfc");
void assertFailed(int level, const char *file, int line) __asm__("FUN_08e8ba78");

struct CWayHeader {
    int m_values[10];
    unsigned int m_unused : 9;
    unsigned int m_kind : 2;
    unsigned int m_unused2 : 21;
    int m_values2[6];
};

int readWayHeader(int way, int isReverse, CWayHeader *header) __asm__("FUN_082731a4");

struct CWayRange {
    int m_values[222];
};

class IWaySource {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int open(CWayRange *range, int index);
    virtual void v4();
    virtual int getFirst(CWayRange *range);
    virtual int getCurrent(CWayRange *range);
    virtual int getNext(CWayRange *range);
    virtual int getPrevious(CWayRange *range);
};

struct CWayStream {
    int readNext(int *way, char *isReverse) __asm__("FUN_0827be2c");

    int open(const char *buffer, int size, int way, int isReverse, int *firstWay, char *isFirstReverse)
        __asm__("FUN_0827c114");

    int m_values[7];
    int m_wayCount;
    int m_values2[130];
};

int readWayBuffer(int way, char *buffer, int size, int *length) __asm__("FUN_0827b84c");

class CWayStreamIterator {
public:
    CWayStreamIterator &operator++() __asm__("FUN_0822ac30");
    CWayStreamIterator &operator--() __asm__("FUN_0822ad98");
    int getCount() __asm__("FUN_0822a9c0");
    void seekTo(int index) __asm__("FUN_0822aa54");
    void close() __asm__("FUN_0822a950");
    int readWay(bool mode) __asm__("FUN_0822a800");

private:
    int m_values[2];
    CWayRange m_range;
    int m_isSequential;
    IWaySource *m_source;
    int m_way;
    int m_firstWay;
    CWayStream m_stream;
    char m_buffer[5000];
    int m_length;
    int m_isReverse;
    int m_position;
    int m_index;
};

void CWayStreamIterator::seekTo(int index)
{
    if (m_isSequential) {
        close();
        m_way = m_source->getFirst(&m_range);
        while (m_way) {
            m_firstWay = m_way;
            int count = readWay(0);
            if (m_index >= index)
                return;
            if (count > 0) {
                if (m_index + count > index) {
                    while (m_way) {
                        int way;
                        char isReverse;
                        m_stream.readNext(&way, &isReverse);
                        m_way = way | (isReverse == 1);
                        m_index++;
                        if (!m_way)
                            return;
                        if (m_index >= index)
                            return;
                    }
                    return;
                }
                releaseNdl(s_seekLock, 143);
                m_length = 0;
                m_index += count;
            } else {
                m_index++;
            }
            m_way = m_source->getNext(&m_range);
        }
    } else {
        m_source->open(&m_range, index);
        m_way = m_source->getCurrent(&m_range);
        m_firstWay = m_way;
        m_index = index;
    }
}

int CWayStreamIterator::readWay(bool mode)
{
    CWayHeader header;
    if (!m_isSequential)
        return 0;
    if (readWayHeader(m_firstWay & 0xffff7ffe, m_firstWay & 1, &header))
        return 0;
    if (header.m_kind <= 1)
        return 0;
    if (m_length <= 0)
        lockNdl(s_bufferLock);
    int error = readWayBuffer(m_firstWay & 0xffff7ffe, m_buffer, sizeof(m_buffer), &m_length);
    if (error) {
        unlockNdl(s_bufferLock, 217);
        m_length = 0;
        return 0;
    }
    if (m_length <= 0)
        unlockNdl(s_bufferLock, 223);
    char isReverse;
    int way;
    if (m_stream.open(m_buffer, m_length, m_firstWay & 0xffff7ffe, mode ? (m_firstWay & 1) ^ 1 : m_firstWay & 1, &way,
                      &isReverse)) {
        releaseNdl(s_bufferLock, 236);
        m_length = 0;
        return 0;
    }
    m_isReverse = mode;
    m_position = mode ? m_stream.m_wayCount : 0;
    m_way = way | (isReverse == 1);
    return m_stream.m_wayCount + 1;
}

CWayStreamIterator &CWayStreamIterator::operator++()
{
    m_index++;
    if (m_isSequential) {
        if (m_length > 0) {
            char isReverse;
            int way;
            if (m_isReverse) {
                int position = m_position;
                int count = readWay(0);
                if (count - position <= 0) {
                    if (!count)
                        navTrace(wayWarningTrace, s_noNextBuffer);
                    else
                        navTrace(wayErrorTrace, s_nextBufferDiffers);
                    m_isSequential = 0;
                    seekTo(getCount() - 1);
                    return *this;
                }
                m_position = position;
                while (position--) {
                    if (m_stream.readNext(&way, &isReverse))
                        assertFailed(0, s_iteratorFile, 287);
                }
            }
            m_position++;
            if (!m_stream.readNext(&way, &isReverse)) {
                m_way = way | (isReverse == 1);
                return *this;
            }
            releaseNdl(s_nextLock, 298);
            m_length = 0;
        }
        m_way = m_source->getNext(&m_range);
        m_firstWay = m_way;
        if (m_way)
            readWay(0);
    } else {
        m_way = m_source->getNext(&m_range);
    }
    return *this;
}

CWayStreamIterator &CWayStreamIterator::operator--()
{
    m_index--;
    if (m_isSequential) {
        if (m_length > 0) {
            char isReverse;
            int way;
            if (!m_isReverse) {
                int position = m_position;
                int count = readWay(1);
                m_position = position;
                if (count - position <= 0) {
                    if (!count)
                        navTrace(wayWarningTrace, s_noPreviousBuffer);
                    else
                        navTrace(wayErrorTrace, s_previousBufferDiffers);
                    m_isSequential = 0;
                    close();
                    return *this;
                }
                for (int i = count - position; --i;) {
                    if (m_stream.readNext(&way, &isReverse))
                        assertFailed(0, s_iteratorFile, 358);
                }
            }
            m_position--;
            if (!m_stream.readNext(&way, &isReverse)) {
                if (m_position < 0)
                    assertFailed(0, s_iteratorFile, 365);
                m_way = way | (isReverse == 1);
                return *this;
            }
            releaseNdl(s_previousLock, 371);
            m_length = 0;
        }
        m_way = m_source->getPrevious(&m_range);
        m_firstWay = m_way;
        if (m_way)
            readWay(1);
    } else {
        m_way = m_source->getPrevious(&m_range);
    }
    return *this;
}
