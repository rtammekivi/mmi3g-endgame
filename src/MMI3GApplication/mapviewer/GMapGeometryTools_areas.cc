/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c __udivsi3_i4=0x0804a33c */
#include "GMapAreaIntersection.h"

extern const TSegmentRegions mapSegmentRegions[256] __asm__("d_099f62ec");
extern const UInt16 mapSegmentMasks[256] __asm__("d_099f66ec");

static inline int isEmpty(const CScreenPoint *points, int count)
{
    return points == 0 || count <= 0;
}

int isAreaIntersecting(const CScreenPoint *points, unsigned count, const CScreenRect &bounds) __asm__("FUN_09256ad4");
int isAreaIntersecting(const CScreenPoint *points, unsigned count, const CScreenRect &bounds)
{
    if (isEmpty(points, count))
        return 0;
    CScreenPoint max(bounds.m_origin.m_x + bounds.m_width, bounds.m_origin.m_y + bounds.m_height);
    unsigned *codes = new unsigned[count];
    unsigned i = 0;
    int regions = 0;
    do {
        codes[i] = classify(points[i], bounds.m_origin, max);
    } while (++i < count);
    unsigned first = codes[0];
    for (i = 1; i < count; i++)
        codes[i - 1] = codes[i - 1] << 4 | codes[i];
    codes[count - 1] = codes[count - 1] << 4 | first;
    i = 0;
    do {
        regions |= static_cast<UInt8>(mapSegmentMasks[codes[i]]);
    } while (regions != Region_All && ++i < count);
    if (regions != Region_All) {
        i = 0;
        do {
            if (mapSegmentMasks[codes[i]] >> 8)
                regions |= static_cast<UInt8>(mapSegmentRegions[codes[i]](bounds.m_origin, points[i], points[(i + 1) % count], max));
        } while (regions != Region_All && ++i < count);
    }
    delete[] codes;
    return regions == Region_All;
}
