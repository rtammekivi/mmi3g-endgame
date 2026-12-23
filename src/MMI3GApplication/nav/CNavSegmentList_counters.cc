/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CNavDataBufferC1Ei=0x08defe44 _ZN14CNavDataBufferD1Ev=0x08defea8 */
#include "CNavDataBuffer.h"

class CNavSegmentList {
public:
    int serialize(CNavDataBuffer &buffer) const __asm__("FUN_081b05d4");
    int deserialize(CNavDataBuffer &buffer) __asm__("FUN_081b0544");
};

enum { SEGMENT_COUNTERS = 4 };

void readSegmentCounters(const CNavSegmentList &segments, int *counters) __asm__("FUN_08e595e4");
void writeSegmentCounters(CNavSegmentList &segments, const int *counters) __asm__("FUN_08e5964c");

void readSegmentCounters(const CNavSegmentList &segments, int *counters)
{
    CNavDataBuffer buffer(16);
    segments.serialize(buffer);
    buffer.rewind();
    for (int i = 0; i < SEGMENT_COUNTERS; i++) {
        int count;
        buffer.readCount(&count);
        counters[i] = count;
    }
}

void writeSegmentCounters(CNavSegmentList &segments, const int *counters)
{
    CNavDataBuffer buffer(16);
    for (int i = 0; i < SEGMENT_COUNTERS; i++)
        buffer.writeCount(counters[i]);
    buffer.rewind();
    segments.deserialize(buffer);
}
