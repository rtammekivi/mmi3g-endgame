/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7CHBListI13CGSceneryMeshEixEi=0x0936a8ac _ZNK7CHBListI19CGSceneryRangeEntryEixEi=0x093642dc _ZN7CHBListI15CGSceneryNormalEixEi=0x0936a8e8 _ZN7CHBListI17CGSceneryBuildingEixEi=0x0936bc4c __fpscr_values=0x09a61230 */
#include "CGSceneryTile.h"

template <> CGSceneryMesh &CHBList<CGSceneryMesh>::operator[](int index);
template <> CGSceneryNormal &CHBList<CGSceneryNormal>::operator[](int index);
template <> CGSceneryBuilding &CHBList<CGSceneryBuilding>::operator[](int index);

void CGSceneryTile::moveBuildingMeshes()
{
    const CGSceneryPoint &origin = m_origin;
    for (int i = 0; i < m_meshes.count(); i++) {
        CGSceneryMesh &mesh = m_meshes[i];
        if (mesh.m_material.m_pass)
            continue;
        int extra = mesh.m_material.m_mode == 5;
        const CGSceneryRangeMap &ranges = mesh.m_ranges;
        for (int k = 0; k < ranges.count(); k++) {
            const CGSceneryRange &range = ranges[k].m_value;
            if (range.m_count > 0) {
                const CGSceneryBuilding &building = m_buildings[ranges[k].m_key];
                float x = building.m_object.m_0[0] - origin.m_x;
                float y = building.m_object.m_0[1] - origin.m_y;
                CGSceneryPoint *point = (CGSceneryPoint *)&mesh.m_normals[range.m_first - extra];
                CGSceneryPoint *end = point + (range.m_count + extra);
                for (; point < end; point++) {
                    point->m_x += x;
                    point->m_y += y;
                }
            }
        }
    }
}
