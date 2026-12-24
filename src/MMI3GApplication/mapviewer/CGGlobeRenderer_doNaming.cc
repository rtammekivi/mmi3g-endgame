/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _FSin=0x0804a10c __fpscr_values=0x09a61230 _ZdlPv=0x0807e414 pthread_mutex_unlock=0x0804bd28 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12SGGRTileRectC1ERKS_=0x08121ba0 _ZN16SGGlobePixelRectC1ERKS_=0x08121ba0 _ZN12CGGRTileDataC1ERKS_=0x0925a604 _ZN12CGGlobeSignsC1Ev=0x092e4938 _ZN12CGGlobeSignsD1Ev=0x092e4958 _ZN13CGGlobeBufferC1Ej=0x093c2cf4 */
#include "CGGlobeRenderer.h"
#include "CGGRTile.h"
#include "CGFaceRenderer.h"
#include "CHBTrace.h"

extern "C" double sqrt(double value) __asm__("FUN_08048dcc");
extern "C" float _FSin(float angle, unsigned quadrant);
extern "C" float ceilf(float value) __asm__("FUN_0804c594");

extern const char fileCGGlobeRenderer[] __asm__("s_09a094c0");
extern const CHBTraceInfo traceDoNaming __asm__("d_09d89cdc");
extern const char textTile[] __asm__("s_09a096a8");
extern const char textDoNaming[] __asm__("s_09a096e8");

class CGGlobeSigns {
public:
    CGGlobeSigns();
    ~CGGlobeSigns();

private:
    int m_0[3];
    int m_12[7];
};

void destroyTiles(SGGRTileInfo *tiles, int count) __asm__("FUN_092e49b4");

inline void *operator new(unsigned, void *data) { return data; }

static inline int intersects(const SGGlobePixelRect &first, const SGGRTileRect &second)
{
    return first.m_position.x() < second.x() + second.width() && first.m_position.x() + first.m_size.x() > second.x()
        && first.m_position.y() < second.y() + second.height() && first.m_position.y() + first.m_size.y() > second.y();
}

static inline int hasNames(SGGlobeNameView *view, CGGRTile *const *tiles) { return view && tiles; }

void CGGlobeRenderer::doNaming(CGGRTile *const *tiles, int count, const SGGlobePoint &offset)
{
    CHBTrace trace(&traceDoNaming);
    if (hasNames(m_context.m_nameView, tiles) && m_projection) {
        SGFacePosition eye = m_projection->eye();
        SGFacePosition direction = m_projection->direction();
        const double *matrix = m_projection->viewMatrix();
        float factor = sqrt(matrix[0] * matrix[0] + matrix[3] * matrix[3]);
        float distance = (SGFacePosition(m_projection->pose().position().x(), m_projection->pose().position().y(), 0) - eye) * direction;
        float density = _FSin(m_projection->distance() / 180.0f * 3.1415927f, 1) * 256.0f / (m_context.m_device->m_size.m_x * m_context.m_device->m_size.m_y);
        if (m_namingTiles.size() < count * sizeof(SGGRTileInfo)) {
            CGGlobeBuffer larger(count * 3u / 2 * sizeof(SGGRTileInfo));
            m_namingTiles.swap(larger);
        }
        m_tileCount = count;
        SGGRTileInfo *infos = (SGGRTileInfo *)m_namingTiles.data();
        for (int i = 0; i < count; i++) {
            if (tiles[i]) {
                new (&infos[i]) SGGRTileInfo(tiles[i]->info());
                SGGRTileRect area = tiles[i]->info().m_area;
                infos[i].m_isVisible = intersects(m_rectState.m_rect, area);
                SGFacePosition center(area.x() * 0.5f + (area.x() + area.width()) * 0.5f, area.y() * 0.5f + (area.y() + area.height()) * 0.5f, 0);
                float depth = (center - eye) * direction;
                if (distance > depth)
                    depth = distance;
                float scale = distance / depth * factor;
                infos[i].m_pixels.m_count = (int)ceilf(area.width() * scale * area.height() * scale * density);
                trace.info(textTile, i, area.x(), area.y(), area.x() + area.width(), area.y() + area.height(), depth, scale, infos[i].m_pixels.m_count);
            } else {
                hbAssertFailed(4226, fileCGGlobeRenderer);
            }
        }
        CGGlobeSigns signs;
        int hasNewSigns = takeSigns(signs);
        int isOutdated = 0;
        if (!m_isQuickDraw && (m_rectState.m_changes >> 4 & 1 || m_rectState.m_isChanged))
            isOutdated = 1;
        const SGGlobePixelRect &bounds = m_rectState.m_rect;
        trace.info(textDoNaming, m_isQuickDraw, m_rectState.m_changes, m_rectState.m_isTileChanged, SGGlobePixelRect(bounds).m_position.x(), SGGlobePixelRect(bounds).m_position.y(), SGGlobePixelRect(bounds).m_size.x(), SGGlobePixelRect(bounds).m_size.y(), isOutdated);
        if (!m_isQuickDraw) {
            m_context.m_nameView->startNaming(this, *m_projection, infos, count, m_rectState.m_isTileChanged, signs, hasNewSigns, m_rectState.m_changes, m_camera.pose().zoom(), offset, isOutdated ? -1 : 0, m_projection->viewMatrix());
            m_rectState.m_changes = 0;
            m_rectState.m_isTileChanged = 0;
            m_rectState.m_isChanged = 0;
        } else {
            m_context.m_nameView->startNaming(this, *m_projection, infos, count, m_rectState.m_isTileChanged, signs, hasNewSigns, m_rectState.m_changes, m_camera.pose().zoom(), offset, 0, m_projection->viewMatrix());
        }
        while (m_context.m_nameView->doNamingStep())
            ;
        m_context.m_nameView->finishNaming();
        destroyTiles(infos, count);
    }
}
