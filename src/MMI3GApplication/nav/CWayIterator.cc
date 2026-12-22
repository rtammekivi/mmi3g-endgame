/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CWayIteratorC1Ev=0x0822a308 memset=0x0804b7cc */
extern "C" void *memset(void *data, int value, unsigned int size);

struct CWaySegmentIndex {
    unsigned long m_index;
    short m_number;
};

class CWayIterator {
public:
    CWayIterator();

private:
    int m_handle;
    int m_buffer;
    char m_way[896];
    short m_segment;
    CWaySegmentIndex m_position;
    int m_atEnd;
};

CWayIterator::CWayIterator()
{
    memset(this, 0, 904);
    m_segment = 0;
    m_position.m_index = 0;
    m_position.m_number = 0;
    m_atEnd = 0;
    m_buffer = 0;
}
