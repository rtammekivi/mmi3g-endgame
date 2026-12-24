/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CGDrawTilePointerC1ERKS_=0x0925a604 _ZN17CGDrawTilePointerD1Ev=0x0925a654 _ZN17CGDrawTileObjectsC1ERK10CGDrawTileP12CGDrawObject=0x09336e1c _ZN10CGDrawTileC1Ev=0x092a30a4 */
#include "CGDrawJob.h"
#include "CHBTrace.h"

enum { Trace_Info = 8, Trace_Debug = 0x40 };

extern const CHBTraceInfo traceUpdateTileList __asm__("d_09d8a8d4");
extern const char s_delete[] __asm__("s_09a10548");
extern const char s_use[] __asm__("s_09a105b0");

static inline int isTileUnused(const CGDrawJobOwner *owner, const CGDrawTile &tile, const CGDrawTilePointer &content,
                               const CGDrawArea &square, unsigned scale)
{
    return owner->m_isViewChanged || tile.m_52[0] || content->isOutdated() ||
           content->firstLevel() >= scale || content->lastLevel() < scale ||
           !square.isIntersecting(content->m_area) || content->isPending() == 2;
}

void CGDrawJob::updateTileList(CGDrawTileObjectsList &tiles)
{
    CHBTrace trace(&traceUpdateTileList);
    CGDrawArea square(calcRotationSquare());
    unsigned scale = m_owner->m_loadScale;
    int index;
    CGDrawObjectQueue &queue = m_owner->queue();
    for (index = 0; index < queue.m_count; index++) {
        CGDrawTile *stored = queue.m_tiles;
        CGDrawTile &tile = stored[index];
        CGDrawTilePointer content(tile.m_content);
        CGDrawObject *object = (&queue.m_objects.at(queue.m_used.m_count))[index];
        if (tile.m_isCollected)
            continue;
        const bool isUnused = isTileUnused(m_owner, tile, content, square, scale);
        if (isUnused) {
            if (trace.isEnabled(Trace_Debug))
                trace.debug(s_delete, content->left(), content->top(), content->right(), content->bottom(),
                            content->isPending(), content->id(), content->segment(), object, content->firstLevel(),
                            content->lastLevel(), content->isOutdated(), tile.m_52[0], tile.m_52[1]);
            m_owner->m_pool->release(object);
            const bool isRoute = tile.m_context == 2;
            if (!tile.m_52[1] && m_owner->m_pool->tileCache() && (tile.m_context == 0 || isRoute))
                m_owner->m_pool->tileCache()->remove(content, tile.m_isValid, isRoute, tile.m_key,
                                                       m_owner->m_view.scale());
            m_owner->m_hasNewTiles = 1;
        } else {
            tiles.append(tile, object);
        }
    }
    int count = tiles.m_count;
    for (index = 0; index < count; index++) {
        const CGDrawTile &tile = tiles.at(index).m_tile;
        CGDrawObject *object = tiles.at(index).m_objects;
        if (trace.isEnabled(Trace_Info))
            trace.info(s_use, tile.m_content->left(), tile.m_content->top(), tile.m_content->right(),
                       tile.m_content->bottom(), tile.m_content->isPending(), tile.m_content->id(),
                       tile.m_content->segment(), object, tile.m_content->firstLevel(), tile.m_content->lastLevel(),
                       tile.m_content->updates(), tile.m_content->isOutdated());
        queue.storeTile(tile, index);
        queue.storeObject(object, index);
    }
    for (; index < queue.m_count; index++)
        queue.storeTile(CGDrawTile(), index);
    queue.m_count = count;
}
