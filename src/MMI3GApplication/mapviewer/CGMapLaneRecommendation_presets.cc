/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10CGLaneDataC1Ev=0x0833a9e0 _ZN15CGLanePresetRowC1EPK12CGLanePresetj=0x08d055b6 _ZN12CGLanePresetC1Ehhhh=0x08d05594 _ZN7CHBListI10CGLaneDataE6insertEiiPKS0_=0x085cdbd8 _Z17appendPresetLanesP7CHBListI10CGLaneDataEi=0x08d06278 */
#include "CGMapLaneRecommendation.h"

template <> void CHBList<CGLaneData>::insert(int index, int count, const CGLaneData *values);

void appendPresetLanes(CHBList<CGLaneData> *lanes, int row)
{
    const CGLanePreset motorway[] = {
        CGLanePreset(128, 0, 1, 0),
        CGLanePreset(13, 0, 1, 0),
        CGLanePreset(129, 0, 1, 0),
        CGLanePreset(13, 0, 1, 0),
        CGLanePreset(129, 0, 1, 0),
        CGLanePreset(13, 0, 0, 0),
        CGLanePreset(129, 0, 1, 0),
        CGLanePreset(15, 0, 0, 0),
        CGLanePreset(128, 0, 1, 5)
    };
    const CGLanePreset exit[] = {
        CGLanePreset(128, 0, 1, 0),
        CGLanePreset(16, 0, 1, 0),
        CGLanePreset(129, 0, 1, 0),
        CGLanePreset(13, 0, 1, 0),
        CGLanePreset(129, 0, 1, 0),
        CGLanePreset(13, 0, 0, 0),
        CGLanePreset(129, 0, 1, 0),
        CGLanePreset(15, 0, 2, 0),
        CGLanePreset(129, 0, 1, 5),
        CGLanePreset(15, 0, 1, 7),
        CGLanePreset(128, 0, 1, 6)
    };
    const CGLanePreset city[] = {
        CGLanePreset(128, 0, 1, 0),
        CGLanePreset(13, 0, 2, 0),
        CGLanePreset(129, 0, 1, 0),
        CGLanePreset(13, 0, 0, 0),
        CGLanePreset(129, 0, 1, 0),
        CGLanePreset(13, 0, 2, 0),
        CGLanePreset(128, 0, 1, 0)
    };
    const CGLanePresetRow rows[] = {
        CGLanePresetRow(motorway, sizeof(motorway) / sizeof(motorway[0])),
        CGLanePresetRow(exit, sizeof(exit) / sizeof(exit[0])),
        CGLanePresetRow(city, sizeof(city) / sizeof(city[0]))
    };
    row %= 3;
    const CGLanePreset *preset = rows[row].m_lanes;
    if (preset) {
        CGLaneData lane;
        for (unsigned i = 0; i < rows[row].m_count; i++) {
            lane.m_type = preset->m_type;
            lane.m_direction1 = preset->m_direction;
            lane.m_highlight = preset->m_highlight;
            lane.m_shape = preset->m_shape;
            preset++;
            lanes->insert(lanes->count(), 1, &lane);
        }
    }
}
