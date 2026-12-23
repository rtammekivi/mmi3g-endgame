/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CGDrawTileObjectsC1Ev=0x09336df8 _ZN17CGDrawTileObjectsC1ERK10CGDrawTileP12CGDrawObject=0x09336e1c _ZN17CGDrawTilePointerD1Ev=0x0925a654 */
#include "CGDrawJob.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceProcessTileInfo __asm__("d_09d8a898");
extern const char s_generate[] __asm__("s_09a10604");

int CGDrawJob::processTileInfo(CGDrawTileObjectsList &tiles, const CGDrawTilePointer &content, int index)
{
    CHBTrace trace(&traceProcessTileInfo);
    CGDrawObjectQueue &queue = m_owner->queue();
    if (!queue.m_tiles)
        hbAssertFailed(1251, drawJobFile);
    if (index == -1) {
        m_owner->m_hasNewTiles = 1;
        tiles.append(CGDrawTileObjects());
        startTile(tiles.last(), content);
        trace.info(s_generate, content->left(), content->top(), content->right(), content->bottom(),
                   content->isPending(), content->id(), content->segment(), content->firstLevel(), content->lastLevel(),
                   content->isOutdated(), tiles.last().m_objects);
    } else if (&queue.m_objects.at(queue.m_used.m_count)) {
        tiles.append(queue.m_tiles[index], (&queue.m_objects.at(queue.m_used.m_count))[index]);
        queue.m_tiles[index].m_isCollected = 1;
    } else {
        if (!&queue.m_objects.at(queue.m_used.m_count))
            hbAssertFailed(1278, drawJobFile);
        return 0;
    }
    return 1;
}
