/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memcpy=0x08049910 __movstrSI12_i4=0x0804d180 _ZN8CPartRefC1EPK12SSegmentPart=0x082c2ecc */
#include "segmentPosition.h"

extern "C" void *memcpy(void *d, const void *s, unsigned int n);

class CPartRef {
public:
    CPartRef(const SSegmentPart *part);

    int twid() const { return m_part->m_twid | (m_part->m_direction == 1); }

    const SSegmentPart *m_part;
};

int readTurn(int from, int to, SSegmentPosition *position) __asm__("FUN_0829bc8c");

int readTurn(int from, int to, SSegmentPosition *position)
{
    if (from) {
        SCrossing crossing;
        if (readCrossing(from, &crossing))
            return -1;
        for (short i = 0; i < crossing.m_count; i++) {
            CPartRef part(&crossing.m_parts[i]);
            if (part.twid() == to) {
                position->m_start = crossing.m_part.m_end;
                memcpy(&position->m_part, &crossing.m_parts[i], sizeof(position->m_part));
                return 0;
            }
        }
        return -1;
    }
    if (!readPosition(to, position))
        return 0;
    return -1;
}
