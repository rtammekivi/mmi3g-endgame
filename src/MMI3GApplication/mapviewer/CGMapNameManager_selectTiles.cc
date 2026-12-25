/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
#define MAPNAME_FILE "s_099fe8b0"
#include "CGMapNameManager.h"
#include "CGMapNameCollection.h"
#include "CGMapNamingTileCollection.h"
int CGMapNameManager::selectTiles(int category, CGMapNameContext &view)
{
    unsigned long long tiles[150];
    short count = 0;
    for (short i = m_tiles->m_count - 1; !(i < 0 || (short)(count + 0) >= 150); i--) {
        if ((m_tiles->isMap(i) && category != CategoryPoi) || (m_tiles->isPoi(i) && category == CategoryPoi)) {
            if (m_tiles->isLoaded(i)) {
                const CGMapNameRect &area = view.bufferRect();
                if (m_tiles->bounds(i).overlaps(area)) {
                    tiles[count] = m_tiles->id(i);
                    count++;
                }
            }
        }
    }
    if (count > 0)
        m_collection->selectTiles(tiles, count, view);
    else
        m_collection->selectTiles(0, 0, view);
    return count;
}

