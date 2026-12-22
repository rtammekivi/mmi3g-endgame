/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: memcpy=0x08049910 */
#include "CHRINode.h"

extern "C" void *memcpy(void *to, const void *from, unsigned size);

#pragma interface

class CWayList {
public:
    unsigned capacity() const __asm__("FUN_08212764");
    void append(const CHRIWay &way) __asm__("FUN_08212774");

private:
    CHRIWay *m_ways;
    int m_capacity;
    unsigned m_count;
};

void CWayList::append(const CHRIWay &way)
{
    if (m_count < capacity()) {
        memcpy(&m_ways[m_count], &way, sizeof way);
        m_count++;
    }
}

class CAssignWayRequest : public CHRINodeRequest {
public:
    void visitDirectory(CHRIDirectoryNode *directory) __asm__("FUN_0821295c");
    void visitTripSegment(CHRITripSegment *segment) __asm__("FUN_08212a74");

private:
    int m_trip;
    int m_segment;
    int m_16;
    int m_wayNumber;
    int m_isAssigned;
};

void visitTripSegments(CHRIDirectoryNode *directory, CHRINodeRequest *request, int trip, int segment)
    __asm__("FUN_08218108");

void CAssignWayRequest::visitDirectory(CHRIDirectoryNode *directory)
{
    m_wayNumber = 0;
    visitTripSegments(directory, this, m_trip, m_segment);
}

void CAssignWayRequest::visitTripSegment(CHRITripSegment *segment)
{
    segment->assignWay(m_wayNumber);
    if (segment->way()->number() == m_wayNumber)
        m_isAssigned = 1;
}
