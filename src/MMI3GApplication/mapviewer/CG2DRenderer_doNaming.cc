/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZdlPv=0x0807e414 pthread_mutex_unlock=0x0804bd28 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 _ZN12SGGRTileRectC1ERKS_=0x08121ba0 _ZN12CGGRTileDataC1ERKS_=0x0925a604 _ZN12CGGlobeSignsC1Ev=0x092e4938 _ZN12CGGlobeSignsD1Ev=0x092e4958 _ZN13CGGlobeBufferC1Ej=0x093c2cf4 _ZN13CG3DRectangleC1ERK11CScreenRect=0x08d0b6cc _ZN13CG3DRectangle7includeERK7CGPixel=0x08d0ba20 _ZNK13CG3DRectangle4sizeEv=0x08d0bab8 */
#include "CG2DRenderer.h"
#include "CGGR2DRenderJob.h"
#include "CGGRTile.h"
#include "CG3DRectangleSet.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceDoNaming __asm__("d_09d8a4a4");
extern const char textBuffer[] __asm__("s_09a0cf30");
extern const char textSigns[] __asm__("s_09a0cf6c");
extern const char textBoundary[] __asm__("s_09a0cf8c");
extern const char textNamingData[] __asm__("s_09a0cfbc");
extern const char textFindNames[] __asm__("s_09a0d000");
extern const char textCancelled[] __asm__("s_09a0d010");

class CGGlobeSigns {
public:
    CGGlobeSigns();
    ~CGGlobeSigns();
    int count() const { return m_count; }
    const CGPixel &operator[](int index) const __asm__("FUN_09313a40");

private:
    int m_count;
    int m_4[2];
    int m_12[9];
};

class CGGRTileList {
public:
    int count() const { return m_count; }
    CGGRTile *const &operator[](int index) const __asm__("FUN_0807193c");

private:
    int m_count;
    int m_4[3];
};

class CGGRQuad {
public:
    void set(const SGGRPoint *corners, const CGGRTransform &transform) __asm__("FUN_092d17dc");
    CGGRQuad() {}
    int isVisible(const SGGRLimits &limits, unsigned char &edges) const __asm__("FUN_092d1510");

private:
    int m_0[24];
};

struct SG2DCorner : SGGRPoint {
    SG2DCorner() : SGGRPoint(0, 0) {}
    ~SG2DCorner() {}
};

enum { CornerCount = 4, AllEdges = 15 };

void destroyNamingTiles(SGGRTileInfo *tiles, int count) __asm__("FUN_09313a78");

inline void *operator new(unsigned, void *data) { return data; }

static inline CScreenRect boundsOf(const SGGRPoint *corners)
{
    int left = (int)corners[0].m_x;
    int right = left;
    int top = (int)corners[0].m_y;
    int bottom = top;
    for (int i = 1; i < CornerCount; i++) {
        int x = (int)corners[i].m_x;
        int y = (int)corners[i].m_y;
        if (x < left)
            left = x;
        if (x > right)
            right = x;
        if (y < top)
            top = y;
        if (y > bottom)
            bottom = y;
    }
    return CScreenRect(CScreenPoint(left, top), CScreenSize(right - left, bottom - top));
}

static inline void setArea(CScreenRect &area, const CG3DRectangle &rectangle)
{
    CGPixel size = rectangle.size();
    area = CScreenRect(CScreenPoint(rectangle.left(), rectangle.top()), CScreenSize(size.x(), size.y()));
}

inline void CG2DRenderer::prepareNamingTiles(const CGGRTileList &tiles, const CScreenRect &area, int &visibleCount)
{
    SG2DCorner corners[CornerCount];
    transformCorners(corners, area, m_inverse);
    int count = tiles.count();
    if (m_namingTiles.size() < count * sizeof(SGGRTileInfo)) {
        CGGlobeBuffer larger(count * 3 / 2 * sizeof(SGGRTileInfo));
        m_namingTiles.swap(larger);
    }
    visibleCount = 0;
    SGGRTileInfo *infos = (SGGRTileInfo *)m_namingTiles.data();
    for (int i = 0; i < count; i++) {
        CGGRTile *tile = tiles[i];
        if (tile) {
            CGGRQuad quad;
            CGGRTransform inverse = tile->m_transform.inverse();
            quad.set(corners, inverse);
            unsigned char edges = AllEdges;
            new (&infos[visibleCount]) SGGRTileInfo(tile->info());
            infos[visibleCount].m_isVisible = quad.isVisible(tile->m_limits, edges);
            visibleCount++;
        }
    }
}

void CG2DRenderer::doNaming(const CGGRTileList &tiles, SGGRRenderOptions &options, const CScreenRect &area)
{
    CHBTrace trace(&traceDoNaming);
    trace.info(textBuffer, area.x(), area.y(), area.size().width(), area.size().height());
    if (m_context.m_nameView && m_cancelFlag) {
        SG2DCorner mapCorners[CornerCount];
        transformCorners(mapCorners, area, m_inverse);
        CScreenRect bounds = boundsOf(mapCorners);
        if (bounds.size().width() && bounds.size().height()) {
            int visibleCount;
            prepareNamingTiles(tiles, area, visibleCount);
            CGGlobeSigns signs;
            int hasNewSigns = takeSigns(signs);
            if (hasNewSigns) {
                CG3DRectangle signArea(bounds);
                for (int i = 0; i < signs.count(); i++)
                    signArea.include(CGPixel(signs[i].x(), signs[i].y()));
                setArea(bounds, signArea);
            }
            trace.info(textSigns, hasNewSigns, signs.count());
            m_bufferedRect = reinterpret_cast<const SGGlobePixelRect &>(bounds);
            SGGRTileInfo *infos = (SGGRTileInfo *)m_namingTiles.data();
            CScreenPoint position((int)m_view.x(), (int)m_view.y());
            CScreenPoint offset = position - m_scroll;
            m_scroll = position;
            trace.info(textBoundary, bounds.x(), bounds.y(), bounds.right(), bounds.bottom());
            trace.info(textNamingData, options.m_flags, options.m_kind, offset.x(), offset.y(), options.m_layers);
            const SGGlobePoint &scrolled = reinterpret_cast<const SGGlobePoint &>(offset);
            if (options.m_layers)
                trace.info(textFindNames);
            else if (!options.m_layers)
                ;
            m_context.m_nameView->startNaming(this, m_styles->m_camera, infos, visibleCount, 1, signs, hasNewSigns, options.m_flags, options.m_kind, scrolled, options.m_layers, m_view.m_values[0]);
            while (m_context.m_nameView->doNamingStep() && !m_cancelFlag->isSet())
                ;
            if (m_cancelFlag->isSet())
                trace.info(textCancelled);
            m_context.m_nameView->finishNaming();
            destroyNamingTiles(infos, visibleCount);
        }
    }
}
