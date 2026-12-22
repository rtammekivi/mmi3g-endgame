/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
int findWays(int way, short segment, short maximum, short *count, int *ways, int *segments) __asm__("FUN_08274558");

class CSegmentList {
public:
    int *getSegments() __asm__("FUN_082265ae");

private:
    int m_values[33];
};

class CWaySegmentCache {
public:
    void read(int way, int segment) __asm__("FUN_082265c0");
    int getCapacity() __asm__("FUN_0822658c");
    int *getWays() __asm__("FUN_0822659c");

private:
    int m_ways[33];
    CSegmentList m_segments;
    int m_way;
    int m_segment;
    int m_count;
};

void CWaySegmentCache::read(int way, int segment)
{
    if (m_way != way || m_segment != segment) {
        m_segment = segment;
        m_way = way;
        short count = 0;
        if (!findWays(way, segment, getCapacity(), &count, getWays(), m_segments.getSegments())) {
            if (count >= 0)
                m_count = count;
            else
                m_count = 0;
        }
    }
}
