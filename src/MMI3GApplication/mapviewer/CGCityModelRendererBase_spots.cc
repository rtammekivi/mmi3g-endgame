/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN17CGCityVisibleSpotC1Ev=0x09362788 _Z10hbListCopyI17CGCityVisibleSpotEvPT_PKS1_i=0x09363e20 _ZN7CHBListI17CGCityVisibleSpotE6resizeEiRKS0_=0x09363ff8 _ZN14CGCitySpotHintC1Ev=0x093c5544 _ZN17CGCityVisibleSpotC1ERK18CGCitySpotPosition=0x093627dc _ZN18CGCitySpotPositionC1Ev=0x0931b208 _ZN7CHBListI17CGCityVisibleSpotE7reserveEi=0x09363f38 _ZN7CHBListI17CGCityVisibleSpotEixEi=0x093630a8 _ZNK7CHBListI17CGCityVisibleSpotEixEi=0x09363118 _ZNK7CHBListI18CGCitySpotPositionEixEi=0x093630e0 */
#include "CGCityModelRendererBase.h"

template <class T> void hbListCopy(T *to, const T *from, int count)
{
    int isInvalid = to == 0 || from == 0 || count < 0;
    if (isInvalid) {
        hbAssertFailed(51, cityModelRendererFile);
        return;
    }
    while (count-- > 0)
        to[count] = from[count];
}

template void hbListCopy(CGCityVisibleSpot *to, const CGCityVisibleSpot *from, int count);
template void CHBList<CGCityVisibleSpot>::resize(int count, const CGCityVisibleSpot &value);

CGCityVisibleSpot::CGCityVisibleSpot() : m_distance(0)
{
}

void CGCityModelRendererBase::setVisibleSpots(const CGCitySpotPositions &positions)
{
    {
        CGCityVisibleSpot empty;
        m_visibleSpots.resize(positions.count(), empty);
    }
    for (int i = 0; i < positions.count(); i++)
        m_visibleSpots[i] = CGCityVisibleSpot(positions[i]);
}

float CGCityModelRendererBase::visibility(unsigned type, const float *position, float radius, float distance,
                                          float fadeLength) const
{
    float result = distance > m_fadeStart ? 1.0f : 0.0f;
    if (m_fadeLength > 0) {
        float depth = distance - m_fadeStart;
        if (depth > radius)
            depth = radius;
        if (m_fadeLength > depth)
            result = depth / m_fadeLength;
    }
    for (int i = 0; i < m_visibleSpots.count(); i++) {
        const CGCityVisibleSpot &spot = m_visibleSpots[i];
        float size = spot.m_position.m_radius;
        if (m_style)
            size *= m_style->scale(type);
        if (size > 0 && spot.m_distance + size > distance) {
            CGCityVector offset(position[0] - spot.m_centre.m_values[0], position[1] - spot.m_centre.m_values[1],
                                position[2] - spot.m_centre.m_values[2], 1.0f);
            float along = spot.m_direction.m_values[0] * offset.m_values[0] +
                          spot.m_direction.m_values[1] * offset.m_values[1] +
                          spot.m_direction.m_values[2] * offset.m_values[2];
            float gap = offset.m_values[0] * offset.m_values[0] + offset.m_values[1] * offset.m_values[1] +
                        offset.m_values[2] * offset.m_values[2] - along * along - size * size;
            if (gap < 0) {
                result = 0;
                break;
            }
            float ratio = gap / ((size + size + fadeLength) * fadeLength);
            if (result > ratio)
                result = ratio;
        }
    }
    return result;
}
