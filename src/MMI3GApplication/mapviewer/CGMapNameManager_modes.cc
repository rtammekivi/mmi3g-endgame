/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
#define MAPNAME_FILE "s_099fe8b0"
#include "CGMapNameManager.h"
#include "CGMapNameCollection.h"
#include "CGMapNamingTileCollection.h"
void clearCollisions(CGMapCollision *collision) __asm__("FUN_092a0c40");

void CGMapNameManager::setModes(const int *modes)
{
    int i;
    if (modes) {
        m_hasShownMode = 0;
        m_hasHiddenMode = 0;
        int isChanged = 0;
        for (i = TypeCount - 1; i >= 0; i--) {
            m_hasShownMode = m_hasShownMode || modes[i] == 1;
            m_hasHiddenMode = m_hasHiddenMode || modes[i] == 0;
            if (m_modes[i] != modes[i])
                isChanged = 1;
        }
        if (isChanged) {
            setKindVisible(VisiblePoi, m_modes[5] != 1);
            m_areModesChanged = 1;
            releaseNames(m_device);
            m_collection->clearMarks(TypeCount);
            clearNames();
            clearCollisions(collisions());
            for (i = TypeCount - 1; i >= 0; i--) {
                if (m_modes[i] != modes[i])
                    m_modes[i] = modes[i];
            }
        }
    }
}

