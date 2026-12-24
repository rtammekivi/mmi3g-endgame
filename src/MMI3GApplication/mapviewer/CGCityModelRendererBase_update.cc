/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CHBListI25CGCityTransparentBuildingE6resizeEiRKS0_=0x093654f4 _ZN7CHBListI17CGCityVisibleSpotEixEi=0x093630a8 _ZN25CGCityTransparentBuildingC1Ev=0x09362724 sqrtf=0x08049788 */
#include "CGGMemTracker.h"
#include "CGCityModelRendererBase.h"
#include "CHBTrace.h"

extern CGGMemTracker memTracker __asm__("d_09d0b444");
extern const CHBString cityModelRendererName __asm__("d_09d8c34c");
extern const CHBTraceInfo traceUpdate __asm__("d_09d8c3bc");
extern const char textRange[] __asm__("s_09a17a08");
extern const char textFadingPoint[] __asm__("s_09a17a2c");

template <> void CHBList<CGCityTransparentBuilding>::resize(int count, const CGCityTransparentBuilding &value);

class CGGMemConsumer {
public:
    CGGMemConsumer(const CHBString &consumer) { memTracker.pushConsumer(consumer); }
    ~CGGMemConsumer() { memTracker.popConsumer(); }
};

static inline CGCityOrigin operator+(const CGCitySpotPosition &spot, const CGCityOrigin &origin)
{
    return CGCityOrigin(spot.m_x + origin.m_x, spot.m_y + origin.m_y);
}

static inline CGCityVector operator-(const CGCityVector &a, const CGCityVector &b)
{
    return CGCityVector(a.m_values[0] - b.m_values[0], a.m_values[1] - b.m_values[1], a.m_values[2] - b.m_values[2]);
}

extern "C" float sqrtf(float value);

static inline float rootOf(float value)
{
    return sqrtf(value);
}

void CGCityModelRendererBase::update(float resolution, const CGCityFrustum &frustum, const CGSceneryPoint &scale,
                                     const CGCityOrigin &origin, CGSceneryTerrain *terrain)
{
    CGCityModelLock lock(&m_semaphore);
    CHBTrace trace(&traceUpdate);
    {
        CGGMemConsumer consumer(cityModelRendererName);
        processNewTile();
        while (m_textures.createNextTexture())
            ;
    }
    m_transparentBuildings.resize(0, CGCityTransparentBuilding());
    m_292 = resolution;
    setScale(scale);
    m_fadeStart = 0;
    m_fadeLength = 1.0f;
    if (m_style) {
        float eyeDistance = -frustum.nearPlane().distance(frustum.eye());
        float range = frustum.farPlane().distance(frustum.eye()) - eyeDistance;
        float area = m_style->height() * range - 1.0f;
        float factor = area > 0 ? rootOf(area) : 0;
        m_fadeStart = m_style->from() * factor;
        float end = m_style->to() * factor;
        m_fadeLength = end - m_fadeStart;
        trace.info(textRange, range, factor, m_fadeStart, end);
    }
    m_496 = frustum.eye();
    for (int i = 0; i < m_visibleSpots.count(); i++) {
        CGCityVisibleSpot &spot = m_visibleSpots[i];
        float z = spot.m_centre.m_values[2];
        if (!terrain || terrain->findHeight(CGSceneryGroundPoint(spot.m_position.m_x, spot.m_position.m_y), z,
                                            reinterpret_cast<CGSceneryNamingHint &>(spot.m_hint)) != 1)
            z = 0;
        CGCityOrigin place = spot.m_position + origin;
        spot.m_centre = CGCityVector(place.m_x, place.m_y, z);
        m_visibleSpots[i].m_direction = m_496 - spot.m_centre;
        m_visibleSpots[i].m_direction.normalize();
        m_visibleSpots[i].m_distance = frustum.nearPlane().distance(spot.m_centre);
        if (m_visibleSpots[i].m_distance > frustum.depth())
            m_visibleSpots[i].m_distance = 0;
        trace.info(textFadingPoint, spot.m_centre.x(), spot.m_centre.y(), spot.m_centre.z(), spot.m_distance,
                   spot.m_direction.x(), spot.m_direction.y(), spot.m_direction.z());
    }
    m_origin = origin;
    for (int i = 0; i < tileCount(); i++)
        updateVisibility(i, frustum, origin, terrain);
}
