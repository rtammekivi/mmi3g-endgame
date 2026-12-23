/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
#include "SotTrace.h"
#include "CCISSotGpsMost.h"

struct SVectorShape {
    int m_0[7];
    unsigned int m_flags;
    int m_32[2];
    unsigned char m_kind;
    int m_44[6];
};

class SotVectorInfo {
public:
    void update(const int *segment) __asm__("FUN_08f42f60");

private:
    int m_kind;
    int m_4;
    int m_isKindChanged;
    int m_isRestricted;
    int m_wasRestricted;
};

extern const char s_noVectorInfo[] __asm__("s_09928784");

int readShape(int segment, int isReverse, SVectorShape *shape) __asm__("FUN_082731a4");

void SotVectorInfo::update(const int *segment)
{
    SVectorShape shape;
    if (!readShape(*segment, 0, &shape)) {
        m_wasRestricted = m_isRestricted;
        switch (shape.m_flags >> 10 & 7) {
        case 0:
            m_isRestricted = 1;
            break;
        case 5:
            break;
        default:
            m_isRestricted = 0;
            break;
        }
        if (m_kind != shape.m_kind) {
            m_kind = shape.m_kind;
            m_isKindChanged = 1;
        } else {
            m_isKindChanged = 0;
        }
    } else {
        sotTrace(&sotError, s_noVectorInfo, *segment);
    }
}
