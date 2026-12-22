/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CWaySegmentsC1Ei=0x0822a618 _ZN16CWaySegmentsBaseC2Ev=0x0822a534 _ZTV12CWaySegments=0x09423960 */
#pragma interface

struct CWaySegmentRecord {
    int m_values[61];
};

int readWaySegments(int way, CWaySegmentRecord **segments, unsigned int count) __asm__("FUN_08edcd84");

class CWaySegmentsBase {
public:
    CWaySegmentsBase();
    virtual ~CWaySegmentsBase();

protected:
    CWaySegmentRecord m_segments[4];
};

class CWaySegments : public CWaySegmentsBase {
public:
    CWaySegments(int way);
    virtual ~CWaySegments();

    void clear() __asm__("FUN_0822a5d4");
    unsigned int getCapacity() __asm__("FUN_0822a54c");

private:
    int m_count;
};

CWaySegments::CWaySegments(int way) : m_count(0)
{
    CWaySegmentRecord *segments[4];
    clear();
    for (unsigned int i = 0; i < getCapacity(); i++)
        segments[i] = &m_segments[i];
    int count = readWaySegments(way, segments, getCapacity());
    if (count > 0)
        m_count = count;
}
