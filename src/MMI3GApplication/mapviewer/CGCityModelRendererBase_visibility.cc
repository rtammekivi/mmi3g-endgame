/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZNK7CHBListI17CGSceneryBuildingEixEi=0x093633b4 _ZNK7CHBListI15CGSceneryBufferEixEi=0x093633ec _ZN25CGCityTransparentBuildingC1Eiif=0x09362748 _ZN13CHBSortedListI25CGCityTransparentBuilding22CGCityCompareDistancesE12insertSortedERKS0_=0x09364e74 */
#include "CGCityModelRendererBase.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceUpdateVisibility __asm__("d_09d8c368");
extern const char textBuilding[] __asm__("s_09a1796c");
extern const char textChosenLevel[] __asm__("s_09a179c0");
extern const char textLevel[] __asm__("s_09a179f0");

void CGCityModelRendererBase::updateVisibility(int index, const CGCityFrustum &frustum, const CGCityOrigin &offset,
                                               CGSceneryTerrain *terrain)
{
    CHBTrace trace(&traceUpdateVisibility);
    CGSceneryTile &tile = editableTile(index);
    tile.updateHeights(terrain);
    CGCityVector centre(tile.scaledOrigin().x() + offset.m_x, tile.scaledOrigin().y() + offset.m_y,
                        tile.scaledOrigin().z() + m_scale.z() * tile.height());
    float radius = tile.radius();
    unsigned short planes = 63;
    float eyeDistance = -frustum.nearPlane().distance(frustum.eye());
    float distance = frustum.nearPlane().distance(centre);
    float scale = 1.0f;
    float gap = distance - radius;
    if (gap > 0) {
        gap += eyeDistance;
        scale = m_292 / gap;
    }
    if (detailLevel(tile.levels(), 0, scale) >= 0 && frustum.intersects(centre, radius, planes)) {
        int visibility;
        float limit = m_fadeStart + m_fadeLength;
        if (distance - radius >= limit && planes == 0)
            visibility = 2;
        else
            visibility = 1;
        bool isAnyHidden = false;
        bool isAnyFaded = false;
        const CGSceneryBuildings &buildings = tile.buildings();
        for (int i = 0; i < buildings.count(); i++) {
            const CGSceneryBuilding &building = buildings[i];
            const CGSceneryBuffer &buffer = tile.buffers()[building.m_type];
            const CGSceneryObject &object = building.m_object;
            CGCityVector position(object.m_scaledCentre.x() + offset.m_x, object.m_scaledCentre.y() + offset.m_y,
                                  object.m_scaledCentre.z() + m_scale.z() * object.m_elevation);
            float size = object.m_radius;
            CGCityVector top(object.m_scaledCentre.x() + offset.m_x, object.m_scaledCentre.y() + offset.m_y,
                             (object.m_box.maximum().z() + object.m_elevation) * m_scale.z());
            CGCityVector bottom(object.m_scaledCentre.x() + offset.m_x, object.m_scaledCentre.y() + offset.m_y,
                                (object.m_box.minimum().z() + object.m_elevation) * m_scale.z());
            float flatRadius = object.m_flatRadius;
            float topDistance = frustum.nearPlane().distance(top);
            float bottomDistance = frustum.nearPlane().distance(bottom);
            float topGap = topDistance - flatRadius;
            float bottomGap = bottomDistance - flatRadius;
            float scale;
            if (topDistance > 0)
                scale = m_292 / (topDistance + eyeDistance);
            else
                scale = 0;
            trace.info(textBuilding, i, index, buffer.m_id, buffer.m_level, buffer.m_alternateLevel,
                       topDistance + eyeDistance, scale);
            int level = detailLevel(buffer.m_level, buffer.m_alternateLevel, scale);
            trace.info(textChosenLevel, level, m_fadeStart, topGap);
            if (level >= 0 && (visibility == 2 || frustum.intersects(position, size)) && bottomGap > m_fadeStart) {
                object.m_level = level;
                object.m_alpha = this->visibility(level, position.m_values, topGap, bottomDistance, size);
                if (object.m_alpha < 1.0f) {
                    m_transparentBuildings.insertSorted(CGCityTransparentBuilding(index, i, bottomGap + size));
                    isAnyFaded = 1;
                }
                trace.info(textLevel, level, object.m_alpha);
            } else {
                object.m_level = 0;
                object.m_alpha = 0;
                isAnyHidden = 1;
            }
        }
        if (isAnyHidden || isAnyFaded)
            visibility = 1;
        tile.setVisibility(visibility);
    } else {
        tile.setVisibility(0);
    }
}
