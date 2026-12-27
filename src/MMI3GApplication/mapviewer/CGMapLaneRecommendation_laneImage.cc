/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CGMapLaneRecommendation.h"

extern const unsigned laneTypes[6] __asm__("d_0982e918");
extern const char s_0982e930[] __asm__("s_0982e930");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

static inline int findType(unsigned type)
{
    int i;
    for (i = 5; i >= 0; i--)
        if (laneTypes[i] == type)
            break;
    if (i < 0) {
        hbAssertFailed(148, s_0982e930);
        i = 0;
    }
    return i;
}

const CGImage *CGMapLaneRecommendation::laneImage(const CGLaneData &lane, CGLaneRenderer *renderer) const
{
    const CGImage *image = 0;
    switch (lane.m_type) {
    case 128:
        if (m_leftLineImage != -1)
            image = renderer->image(m_leftLineImage);
        break;
    case 129:
        if (m_leftLineImage != -1)
            image = renderer->image(m_rightLineImage);
        break;
    default:
        if (lane.m_type)
            image = renderer->image(m_images[lane.m_highlight][lane.m_direction1][findType(lane.m_type)]);
        break;
    }
    return image;
}
