/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN10CGDrawTileC1Ev=0x092a30a4 _ZN17CGDrawTilePointerD1Ev=0x0925a654 _ZN16CGDrawObjectListC1Ev=0x092d2da8 _ZN16CGDrawObjectListD1Ev=0x08d33c3c _ZN15CGDrawUsageListC1Ev=0x09336ac8 _ZN15CGDrawUsageListD1Ev=0x09336ae0 _ZN17CGDrawObjectQueueC1EP16CGDrawObjectPool=0x09338f14 _ZN17CGDrawObjectQueueD1Ev=0x09336b08 _ZN17CGDrawTileObjectsC1ERK10CGDrawTileP12CGDrawObject=0x09336e1c _ZN17CGDrawTilePointerC1Ev=0x0925a5d0 _ZN17CGDrawTilePointerC1ERKS_=0x0925a604 */
#include "CGDrawJob.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceValidateTileIndex __asm__("d_09d8a8a4");
extern const CHBTraceInfo traceFindTileIndex __asm__("d_09d8a8b0");
extern const CHBTraceInfo traceGetRouteStyle __asm__("d_09d8a8e0");
extern const char textIndexInvalid[] __asm__("s_09a0fb5c");
extern const char textTileOutdated[] __asm__("s_09a0fb90");
extern const char textSearch[] __asm__("s_09a0fba4");
extern const char textTile[] __asm__("s_09a0fbb8");
extern const char textFound[] __asm__("s_09a0fbcc");
extern const char textRouteStyle[] __asm__("s_09a0fbd4");
extern const char textBackwards[] __asm__("s_09a0fc10");
extern const char textTypeStyle[] __asm__("s_09a0fc30");

CGDrawObjectQueue::~CGDrawObjectQueue()
{
    if (m_tiles) {
        delete[] m_tiles;
        m_tiles = 0;
    }
}

CGDrawObjectQueue::CGDrawObjectQueue(CGDrawObjectPool *pool)
{
    m_capacity = 100;
    m_count = 0;
    m_pool = pool;
    m_objects.resize(100, 0);
    m_tiles = new CGDrawTile[m_capacity];
    for (int i = 0; i < m_capacity; i++) {
        m_tiles[i].m_key = 0;
        m_tiles[i].m_context = 0;
        m_tiles[i].m_isValid = 0;
    }
}

int CGDrawJob::validateTileIndex(int index) const
{
    CHBTrace trace(&traceValidateTileIndex);
    if (index == -1 || m_owner->m_isViewChanged) {
        if (trace.isEnabled(64))
            trace.debug(textIndexInvalid, index == -1, m_owner->m_isViewChanged);
        return -1;
    }
    const CGDrawTile *tiles = m_owner->m_queue->m_tiles;
    const CGDrawTile &tile = tiles[index];
    if (tile.m_content->isOutdated()) {
        if (trace.isEnabled(64))
            trace.debug(textTileOutdated, tile.m_content->id(), tile.m_content->m_segment);
        return -1;
    }
    return index;
}

int CGDrawJob::findTileIndex(const CGDrawTilePointer &content) const
{
    CHBTrace trace(&traceFindTileIndex);
    const CGDrawObjectQueue *queue = m_owner->m_queue;
    if (trace.isEnabled(64))
        trace.debug(textSearch, content->id(), content->m_segment);
    for (int i = queue->m_count - 1; i != -1; i--) {
        const CGDrawTile &tile = queue->tile(i);
        if (trace.isEnabled(8))
            trace.info(textTile, i, tile.m_content->id(), tile.m_content->m_segment);
        if (tile.m_content == content) {
            trace.info(textFound);
            return i;
        }
    }
    return -1;
}

CGDrawRouteStyle *CGDrawJob::getRouteStyle(const CGDrawTilePointer &content, CGDrawJobOwner *owner, int style,
                                           int element, int isBackward) const
{
    CHBTrace trace(&traceGetRouteStyle);
    CGDrawElement info;
    content->m_data->getElement(element, info);
    trace.info(textRouteStyle, style, element, info.m_type);
    if (style != -1) {
        info.m_style = style;
    } else if (isBackward) {
        info.m_style = owner->m_route->m_backwardStyle;
        trace.info(textBackwards, info.m_style);
    } else {
        int type = content->m_source->info().m_routeType;
        info.m_style = owner->m_route->typeStyle(type);
        trace.info(textTypeStyle, info.m_style, type);
    }
    return owner->m_styles->find(info);
}

void CGDrawJob::collectTiles(CGDrawObjectQueue &queue, CGDrawTileObjectsList &tiles, int context) const
{
    for (int i = 0; i < queue.m_count; i++) {
        if (context == queue.tile(i).m_context) {
            CGDrawObject *objects = (&queue.m_objects.at(queue.m_used.m_count))[i];
            tiles.append(CGDrawTileObjects(queue.tile(i), objects));
            queue.tile(i).m_isCollected = 1;
        }
    }
}

CGDrawTilePointer CGDrawJob::findContent(unsigned long long segment, int id, CGDrawTileRequest *const *requests, int count) const
{
    if (requests) {
        for (int i = 0; i < count; i++) {
            const CGDrawTilePointer &content = requests[i]->m_content;
            if (content->m_segment == segment && content->id() == id)
                return content;
        }
    }
    return CGDrawTilePointer();
}

void CGDrawEntries::set(const CGDrawEntry *entries, unsigned count)
{
    m_entries.resize(0, CGDrawEntry());
    if (entries) {
        for (unsigned short i = 0; i < count; i++)
            m_entries.append(entries[i]);
    }
}
