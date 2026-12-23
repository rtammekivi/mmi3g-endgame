/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "GMapAreaIntersection.h"

extern const TSegmentRegions scenerySegmentRegions[256] __asm__("d_099f7708");
extern const UInt16 scenerySegmentMasks[256] __asm__("d_099f7b08");

int isAreaIntersecting(const CScreenPoint *corners, const CScreenRect &bounds) __asm__("FUN_0925b310");
int isAreaIntersecting(const CScreenPoint *corners, const CScreenRect &bounds)
{
    if (!corners)
        return 0;
    CScreenPoint max(bounds.m_origin.m_x + bounds.m_width, bounds.m_origin.m_y + bounds.m_height);
    unsigned codes[4];
    unsigned i = 0;
    int regions = 0;
    do {
        codes[i] = classify(corners[i], bounds.m_origin, max);
    } while (++i < 4);
    unsigned first = codes[0];
    codes[0] = codes[0] << 4 | codes[1];
    codes[1] = codes[1] << 4 | codes[2];
    codes[2] = codes[2] << 4 | codes[3];
    codes[3] = codes[3] << 4 | first;
    i = 0;
    do {
        regions |= static_cast<UInt8>(scenerySegmentMasks[codes[i]]);
    } while (regions != Region_All && ++i < 4);
    if (regions != Region_All) {
        i = 0;
        do {
            if (scenerySegmentMasks[codes[i]] >> 8)
                regions |= static_cast<UInt8>(scenerySegmentRegions[codes[i]](bounds.m_origin, corners[i], corners[(i + 1) & 3], max));
        } while (regions != Region_All && ++i < 4);
    }
    return regions == Region_All;
}
