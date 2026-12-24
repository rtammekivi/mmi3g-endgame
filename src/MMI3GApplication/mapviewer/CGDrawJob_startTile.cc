/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __fpscr_values=0x09a61230 _ZN9CGDrawBoxC1Eiiii=0x08d0b664 _ZN17CGDrawTilePointerC1ERKS_=0x0925a604 _ZN17CGDrawTilePointerD1Ev=0x0925a654 */
#include "CGDrawJob.h"
#include "CHBTrace.h"

enum { Trace_Info = 8 };

enum { Coordinate_Max = 32767 };

extern const CHBTraceInfo traceGenerateDrawTile __asm__("d_09d8a8c8");
extern const char s_newTile[] __asm__("s_09a10460");
extern const char s_staticTile[] __asm__("s_09a10494");
extern const char s_poiTile[] __asm__("s_09a104b8");
extern const char s_routeTile[] __asm__("s_09a104d4");
extern int isFrameShown __asm__("d_09a5f718");

static inline int left(const CGDrawPoint &corner)
{
    return corner.m_x;
}

static inline int top(const CGDrawPoint &corner)
{
    return corner.m_y;
}

static inline int isLarge(int width, int height)
{
    return (width > Coordinate_Max) | (height > Coordinate_Max);
}

static inline void getBoxOrigin(const CGDrawBox &box, CGDrawShapePoint &origin, unsigned char &shift)
{
    shift = 0;
    origin.m_position.m_x = box.m_values[0];
    origin.m_position.m_y = box.m_values[1];
    int width = box.m_values[2] - box.m_values[0];
    int height = box.m_values[3] - box.m_values[1];
    while (isLarge(width, height)) {
        width >>= 1;
        height >>= 1;
        shift++;
    }
}

void CGDrawJob::startTile(CGDrawTileObjects &tile, const CGDrawTilePointer &content)
{
    CHBTrace trace(&traceGenerateDrawTile);
    const CGDrawTileContent *data = content.operator->();
    const CGDrawPoint &corner = reinterpret_cast<const CGDrawPoint &>(data->m_area);
    if (trace.isEnabled(Trace_Info))
        trace.info(s_newTile, left(corner), top(corner), left(corner) + data->m_area.m_width, top(corner) + data->m_area.m_height,
                   content->isPending() * 20 + 50, content->isPending() * 20 + 50, content->isPending(), content->id(),
                   content->segment());
    CGDrawBox box(left(corner), top(corner), left(corner) + data->m_area.m_width, top(corner) + data->m_area.m_height);
    unsigned layer = content->isPending();
    unsigned char shift;
    CGDrawShapePoint origin;
    if (layer == 1)
        getBoxOrigin(box, origin, shift);
    else
        content->m_data->getOrigin(origin, shift);
    float scale = 1 << shift;
    CGDrawVector position(origin.m_position.m_x, origin.m_position.m_y);
    tile.m_tile.m_context = layer;
    tile.m_tile.m_key = content->segment();
    tile.m_tile.m_isValid = content->id();
    tile.m_tile.m_content = content;
    tile.m_tile.m_36[0] = content->firstLevel();
    tile.m_tile.m_36[1] = content->lastLevel();
    tile.m_tile.m_area = reinterpret_cast<const CGDrawTileArea &>(content->m_area);
    tile.m_tile.m_36[2] = content->isDetailed();
    switch (layer) {
    case 0:
        trace.info(s_staticTile);
        tile.m_objects = m_owner->m_pool->begin(scale, 0.0f, position, box, 0, &tile.m_tile, content->lastLayer());
        if (tile.m_objects) {
            CGDrawTilePointer drawn(content);
            m_owner->m_pool->drawTile(drawn, m_owner->m_styles);
            if (isFrameShown)
                drawTileFrame(tile.m_objects, 0, 0);
            m_owner->m_pool->end();
        }
        break;
    case 1: {
        trace.info(s_poiTile);
        tile.m_objects = m_owner->m_pool->begin(scale, 0.0f, position, box, 0, &tile.m_tile, 3);
        CGDrawTilePointer drawn(content);
        m_owner->m_pool->drawTile(drawn, 0);
        if (isFrameShown)
            drawTileFrame(tile.m_objects, 1, 0);
        m_owner->m_pool->end();
        break;
    }
    case 2:
    case 3:
        trace.info(s_routeTile);
        tile.m_objects = m_owner->m_pool->begin(scale, 0.0f, position, box, 0, &tile.m_tile, 3);
        m_owner->m_pool->end();
        break;
    }
}
