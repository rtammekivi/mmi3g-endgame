/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
extern const char s_iteratorFile[] __asm__("s_09423b7c");

void assertFailed(const char *file, int line) __asm__("FUN_08235cfc");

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
};

struct CWayStream {
    int readNext(int *way, char *isReverse) __asm__("FUN_0827be2c");

    int m_values[1388];
    int m_isBuffered;
    int m_values2[2];
};

class CWayStreamIterator {
public:
    void seekTo(int index) __asm__("FUN_0822aa54");
    void close() __asm__("FUN_0822a950");
    int readWay(int mode) __asm__("FUN_0822a800");

private:
    int m_values[2];
    CWayRange m_range;
    int m_isSequential;
    IWaySource *m_source;
    int m_way;
    int m_firstWay;
    CWayStream m_stream;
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
                assertFailed(s_iteratorFile, 143);
                m_stream.m_isBuffered = 0;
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
