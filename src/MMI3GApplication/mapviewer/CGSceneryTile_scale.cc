/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7CHBListI17CGSceneryBuildingEixEi=0x0936bc4c __fpscr_values=0x09a61230 */
#include "CGSceneryTile.h"

template <> CGSceneryBuilding &CHBList<CGSceneryBuilding>::operator[](int index);

void CGSceneryTile::setScale(const CGSceneryPoint &scale)
{
    CGSceneryPoint size = m_box.size();
    size.set(size.x() * scale.x(), size.y() * scale.y(), size.z() * scale.z());
    m_radius = size.length() * 0.5f;
    m_scaledOrigin.setProduct(m_origin, scale);
    for (int i = 0; i < m_buildings.count(); i++) {
        CGSceneryBuilding &building = m_buildings[i];
        CGSceneryPoint size = building.m_object.m_box.size();
        size.set(size.x() * scale.x(), size.y() * scale.y(), size.z() * scale.z());
        building.m_object.m_radius = size.length() * 0.5f;
        size.m_z = 0.0f;
        building.m_object.m_flatRadius = size.length() * 0.5f;
        building.m_object.m_scaledCentre.setProduct(building.m_object.m_centre, scale);
    }
}
