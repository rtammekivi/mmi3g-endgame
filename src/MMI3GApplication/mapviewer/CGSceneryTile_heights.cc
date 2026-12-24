/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN19CGSceneryNamingHintC1Ev=0x093c5544 _ZNK7CHBListI17CGSceneryBuildingEixEi=0x093633b4 __fpscr_values=0x09a61230 */
#include "CGSceneryTile.h"

int roundToInteger(double value) __asm__("FUN_09259a98");

enum { HEIGHT_FOUND = 1 };

void CGSceneryTile::updateHeights(CGSceneryTerrain *terrain) const
{
    if (terrain) {
        const CGSceneryPoint &origin = m_origin;
        CGSceneryPlace place(roundToInteger(origin.m_x), roundToInteger(origin.m_y));
        if (terrain->findHeight(place, m_height, m_hint) != HEIGHT_FOUND) {
            m_height = 0.0f;
            m_hint = CGSceneryNamingHint();
        }
        for (int i = 0; i < m_buildings.count(); i++) {
            const CGSceneryBuilding &building = m_buildings[i];
            place = *(const CGSceneryPlace *)building.m_object.m_0;
            if (terrain->findHeight(place, building.m_object.m_elevation, building.m_object.m_hint) != HEIGHT_FOUND) {
                building.m_object.m_elevation = 0.0f;
                building.m_object.m_hint = CGSceneryNamingHint();
            }
        }
    } else if (m_hint.isValid()) {
        m_height = 0.0f;
        m_hint = CGSceneryNamingHint();
        for (int i = 0; i < m_buildings.count(); i++) {
            const CGSceneryBuilding &building = m_buildings[i];
            building.m_object.m_elevation = 0.0f;
            building.m_object.m_hint = CGSceneryNamingHint();
        }
    }
}
