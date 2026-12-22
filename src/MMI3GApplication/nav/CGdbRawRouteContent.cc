/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer */
/* asmtree-syms: _ZN19CGdbRawRouteContentC1Eiii=0x08ca9240 */
#include "CGHydraScope.h"

struct SRoutePoint {
    int isSet() const { return m_x | m_y; }

    int m_x;
    int m_y;
};

struct SRouteVector {
    int m_0;
    int m_x;
    int m_y;
};

class CGdbRawRouteContent {
public:
    CGdbRawRouteContent(int size, int vectors, int owner);
    void clear() __asm__("FUN_08ca92a4");
    void setStart(int mode, const SRoutePoint &start) __asm__("FUN_08ca94e0");
    void setEnd(const SRoutePoint &end) __asm__("FUN_08ca9534");
    void setBackwardStart(int limit, int mode, const SRoutePoint &start) __asm__("FUN_08ca9596");
    void setBackwardEnd(const SRoutePoint &end) __asm__("FUN_08ca95fa");

private:
    const SRouteVector *vectors() const
    {
        return reinterpret_cast<const SRouteVector *>(reinterpret_cast<const char *>(this) + m_vectorOffset);
    }

    int m_0;
    int m_id;
    int m_8;
    char m_12;
    char m_13;
    int m_16;
    int m_20;
    int m_24;
    int m_backwardLimit;
    int m_mode;
    int m_backwardMode;
    SRoutePoint m_start;
    SRoutePoint m_position;
    SRoutePoint m_end;
    SRoutePoint m_target;
    SRoutePoint m_backwardStart;
    SRoutePoint m_backwardPosition;
    SRoutePoint m_backwardEnd;
    SRoutePoint m_backwardTarget;
    int m_104;
    int m_vectorCount;
    int m_size;
    int m_vectorOffset;
    int m_120;
    int m_124;
    int m_128;
    int m_132;
    int m_136;
    int m_owner;
};

extern int nextContentId __asm__("d_09a5a6e0");

CGdbRawRouteContent::CGdbRawRouteContent(int size, int vectors, int owner)
    : m_0(0), m_id(nextContentId++), m_8(0), m_12(0), m_13(0), m_16(0), m_20(0), m_24(0), m_backwardLimit(0), m_mode(0), m_backwardMode(0),
      m_104(0), m_vectorCount(0), m_size(size), m_vectorOffset(vectors), m_120(0), m_owner(owner)
{
    CGHydraScope scope;
    m_start.m_x = 0;
    m_start.m_y = 0;
    m_position.m_x = 0;
    m_position.m_y = 0;
    m_end.m_x = 0;
    m_end.m_y = 0;
    m_target.m_x = 0;
    m_target.m_y = 0;
    m_backwardStart.m_x = 0;
    m_backwardStart.m_y = 0;
    m_backwardPosition.m_x = 0;
    m_backwardPosition.m_y = 0;
    m_backwardEnd.m_x = 0;
    m_backwardEnd.m_y = 0;
    m_backwardTarget.m_x = 0;
    m_backwardTarget.m_y = 0;
}

void CGdbRawRouteContent::clear()
{
    CGHydraScope scope;
    m_0 = 0;
    m_id = 0;
    m_8 = 0;
    m_12 = 0;
    m_13 = 0;
    m_backwardLimit = 0;
    m_mode = 0;
    m_backwardMode = 0;
    m_start.m_x = 0;
    m_start.m_y = 0;
    m_position.m_x = 0;
    m_position.m_y = 0;
    m_end.m_x = 0;
    m_end.m_y = 0;
    m_target.m_x = 0;
    m_target.m_y = 0;
    m_backwardStart.m_x = 0;
    m_backwardStart.m_y = 0;
    m_backwardPosition.m_x = 0;
    m_backwardPosition.m_y = 0;
    m_backwardEnd.m_x = 0;
    m_backwardEnd.m_y = 0;
    m_backwardTarget.m_x = 0;
    m_backwardTarget.m_y = 0;
    m_104 = 0;
    m_vectorCount = 0;
    m_size = 0;
    m_vectorOffset = 0;
    m_120 = 0;
    m_124 = 0;
    m_128 = 0;
    m_132 = 0;
    m_136 = 0;
    m_owner = 0;
}

void CGdbRawRouteContent::setStart(int mode, const SRoutePoint &start)
{
    CGHydraScope scope;
    m_mode = mode;
    if (start.isSet()) {
        m_start = start;
    } else if (m_end.isSet()) {
        m_start = m_end;
    } else if (m_vectorCount > 0) {
        const SRouteVector *vector = vectors();
        m_start.m_x = vector->m_x;
        m_start.m_y = vector->m_y;
    } else {
        m_start.m_x = 0;
        m_start.m_y = 0;
    }
    m_position = m_start;
}

void CGdbRawRouteContent::setEnd(const SRoutePoint &end)
{
    CGHydraScope scope;
    if (end.isSet()) {
        m_end = end;
    } else if (m_vectorCount > 0) {
        const SRouteVector *vector = vectors();
        m_end.m_x = vector->m_x;
        m_end.m_y = vector->m_y;
    } else {
        m_end.m_x = 0;
        m_end.m_y = 0;
    }
    m_target = m_end;
    if (m_end.isSet() && !m_start.isSet()) {
        m_start = m_end;
        m_position = m_end;
    }
}

void CGdbRawRouteContent::setBackwardStart(int limit, int mode, const SRoutePoint &start)
{
    CGHydraScope scope;
    m_backwardMode = mode;
    m_backwardLimit = limit;
    if (start.isSet()) {
        m_backwardStart = start;
    } else if (m_backwardEnd.m_x | m_backwardEnd.m_y) {
        m_backwardStart = m_backwardEnd;
    } else if (m_vectorCount > 0) {
        int last = m_vectorCount - 1;
        const SRouteVector *vector = &vectors()[last];
        m_backwardStart.m_x = vector->m_x;
        m_backwardStart.m_y = vector->m_y;
    } else {
        m_backwardStart.m_x = 0;
        m_backwardStart.m_y = 0;
    }
    m_backwardPosition = m_backwardStart;
}

void CGdbRawRouteContent::setBackwardEnd(const SRoutePoint &end)
{
    CGHydraScope scope;
    if (end.isSet()) {
        m_backwardEnd = end;
    } else if (m_vectorCount > 0) {
        int last = m_vectorCount - 1;
        const SRouteVector *vector = &vectors()[last];
        m_backwardEnd.m_x = vector->m_x;
        m_backwardEnd.m_y = vector->m_y;
    } else {
        m_backwardEnd.m_x = 0;
        m_backwardEnd.m_y = 0;
    }
    m_backwardTarget = m_backwardEnd;
    if ((m_backwardEnd.m_x | m_backwardEnd.m_y) && !(m_backwardStart.m_x | m_backwardStart.m_y)) {
        m_backwardStart = m_backwardEnd;
        m_backwardPosition = m_backwardEnd;
    }
}
