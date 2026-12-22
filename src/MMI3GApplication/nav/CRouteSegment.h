#ifndef CROUTESEGMENT_H
#define CROUTESEGMENT_H

#pragma interface

struct SRouteSegmentId;
struct SRouteSegmentRef;
class CNavLog;

enum {
    SEGMENT_TRAIL = 3,
    SEGMENT_ROOT = 8
};

class CRouteSegment {
public:
    CRouteSegment();
    CRouteSegment(const SRouteSegmentId &id);
    CRouteSegment(const SRouteSegmentRef &ref);
    int isEmpty() const __asm__("FUN_081fcf18");
    int hasIndex() const __asm__("FUN_081fcf64");
    int type() const __asm__("FUN_081fcf8c");
    int target() const __asm__("FUN_081fcf9c");
    int index() const __asm__("FUN_081fcfc0");
    int trailId() const __asm__("FUN_081fcfe8");
    int trailState() const __asm__("FUN_081fd026");
    int alternative() const __asm__("FUN_081fd03a");
    void assign(const int *id) __asm__("FUN_08213e2c");
    void print(CNavLog &log, const char *prefix, const char *suffix) const __asm__("FUN_0821420c");
    void store(SRouteSegmentId *id) const __asm__("FUN_082141f8");

private:
    int m_target;
    short m_index;
    int m_8;
    int m_12;
    unsigned char m_trailState;
    int m_type;
    int m_alternative;
};

#endif
