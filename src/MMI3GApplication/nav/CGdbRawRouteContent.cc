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
    int m_28;
    int m_mode;
    int m_36;
    SRoutePoint m_start;
    SRoutePoint m_position;
    SRoutePoint m_end;
    SRoutePoint m_target;
    int m_72[8];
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
    : m_0(0), m_id(nextContentId++), m_8(0), m_12(0), m_13(0), m_16(0), m_20(0), m_24(0), m_28(0), m_mode(0), m_36(0),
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
    m_72[0] = 0;
    m_72[1] = 0;
    m_72[2] = 0;
    m_72[3] = 0;
    m_72[4] = 0;
    m_72[5] = 0;
    m_72[6] = 0;
    m_72[7] = 0;
}

void CGdbRawRouteContent::clear()
{
    CGHydraScope scope;
    m_0 = 0;
    m_id = 0;
    m_8 = 0;
    m_12 = 0;
    m_13 = 0;
    m_28 = 0;
    m_mode = 0;
    m_36 = 0;
    m_start.m_x = 0;
    m_start.m_y = 0;
    m_position.m_x = 0;
    m_position.m_y = 0;
    m_end.m_x = 0;
    m_end.m_y = 0;
    m_target.m_x = 0;
    m_target.m_y = 0;
    m_72[0] = 0;
    m_72[1] = 0;
    m_72[2] = 0;
    m_72[3] = 0;
    m_72[4] = 0;
    m_72[5] = 0;
    m_72[6] = 0;
    m_72[7] = 0;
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
