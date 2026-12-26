/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _FSin=0x0804a10c __fpscr_values=0x09a61230 _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN12SGGRTileInfoC1Ev=0x092a30a4 _ZN12CGGRTileDataD1Ev=0x0925a654 _ZNK7CHBListIiEixEi=0x080d3950 _ZN14CGRenderTarget4lockEv=0x08d0f5f0 _ZN8CGAGLQnx11makeCurrentEP12CGSurfaceQnx=0x08d08be4 pthread_mutex_unlock=0x0804bd28 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16SGGlobePixelRectC1ERKS_=0x08121ba0 _ZN12CGGlobeSignsC1Ev=0x092e4938 _ZN12CGGlobeSignsD1Ev=0x092e4958 */
#include "CG25DRenderer.h"
#include "CGAGLQnx.h"
#include "CGGRTile.h"
#include "CGFaceRenderer.h"
#include "CHBTrace.h"

extern "C" double sqrt(double value) __asm__("FUN_08048dcc");
extern "C" float _FSin(float angle, unsigned quadrant);
extern "C" float ceilf(float value) __asm__("FUN_0804c594");

extern const CHBTraceInfo traceDoNaming __asm__("d_09d8a334");
extern const char textTile[] __asm__("s_09a0c680");
extern const char textDoNaming[] __asm__("s_09a0c6dc");

class CGGlobeSigns {
public:
    CGGlobeSigns();
    ~CGGlobeSigns();

private:
    int m_0[3];
    int m_12[9];
};

template <> const int &CHBList<int>::operator[](int i) const;

static inline int intersects(const SGGlobePixelRect &first, const SGGlobePixelRect &second)
{
    return first.m_position.x() < second.right() && first.right() > second.m_position.x()
        && first.m_position.y() < second.bottom() && first.bottom() > second.m_position.y();
}

static inline int hasNames(SGGlobeNameView *view, CGGRTile *const *tiles) { return view && tiles; }

void CG25DRenderer::doNaming(CGGRTile *const *tiles, int count, const CScreenPoint &offset)
{
    CHBTrace trace(&traceDoNaming);
    if (hasNames(m_context.m_nameView, tiles)) {
        SGFacePosition eye = m_projection.eye();
        SGFacePosition direction = m_projection.direction();
        const double *matrix = m_projection.matrix();
        float factor = sqrt(matrix[0] * matrix[0] + matrix[3] * matrix[3]);
        float distance = (SGFacePosition(m_projection.pose().position().x(), m_projection.pose().position().y(), 0) - eye) * direction;
        float density = _FSin(m_projection.distance() / 180.0f * 3.1415927f, 1) * 256.0f / (m_context.m_device->m_size.m_x * m_context.m_device->m_size.m_y);
        SGGRTileInfo *infos = new SGGRTileInfo[count];
        for (int i = 0; i < count; i++) {
            if (tiles[i]) {
                infos[i] = tiles[i]->info();
                const SGGlobePixelRect &area = reinterpret_cast<const SGGlobePixelRect &>(tiles[i]->info().m_area);
                infos[i].m_isVisible = intersects(m_naming.m_bufferedRect, area);
                SGFacePosition center(area.m_position.x() * 0.5f + (area.right()) * 0.5f, area.m_position.y() * 0.5f + (area.bottom()) * 0.5f, 0);
                float depth = (center - eye) * direction;
                if (distance > depth)
                    depth = distance;
                float scale = distance / depth * factor;
                infos[i].m_pixels.m_count = (int)ceilf(area.m_size.x() * scale * area.m_size.y() * scale * density);
                trace.info(textTile, i, infos[i].m_level, infos[i].m_tile, infos[i].m_isEmpty, area.m_position.x(), area.m_position.y(), area.right(), area.bottom(), depth, scale, infos[i].m_pixels.m_count);
            }
        }
        CGGlobeSigns signs;
        int hasNewSigns = takeSigns(signs);
        int isOutdated = 0;
        if (!m_fade && (m_naming.m_changes >> 4 & 1 || m_naming.m_4 || m_naming.m_isRedrawNeeded))
            isOutdated = 1;
        const SGGlobePixelRect &bounds = m_naming.m_bufferedRect;
        trace.info(textDoNaming, m_naming.m_changes, m_naming.m_hasMissingTiles, SGGlobePixelRect(bounds).m_position.x(), SGGlobePixelRect(bounds).m_position.y(), SGGlobePixelRect(bounds).right(), SGGlobePixelRect(bounds).bottom(), isOutdated);
        if (!m_fade) {
            m_context.m_nameView->startNaming(this, reinterpret_cast<const CGGlobeCamera &>(m_projection), infos, count, m_naming.m_hasMissingTiles, signs, hasNewSigns, m_naming.m_changes, (unsigned)m_projection.pose().zoom(), reinterpret_cast<const SGGlobePoint &>(offset), isOutdated ? -1 : 0, m_projection.matrix());
            m_naming.m_changes = 0;
            m_naming.m_hasMissingTiles = 0;
            m_naming.m_4 = 0;
            m_naming.m_isRedrawNeeded = 0;
        } else {
            m_context.m_nameView->startNaming(this, reinterpret_cast<const CGGlobeCamera &>(m_projection), infos, count, 0, signs, hasNewSigns, m_naming.m_changes, (unsigned)m_projection.pose().zoom(), reinterpret_cast<const SGGlobePoint &>(offset), 0, m_projection.matrix());
        }
        m_context.surface()->m_target.lock();
        m_context.graphics()->makeCurrent(m_context.surface());
        int configuration = (*m_configurations)[0];
        m_context.graphics()->setConfiguration(configuration);
        while (m_context.m_nameView->doNamingStep())
            ;
        m_context.graphics()->activate();
        m_context.graphics()->makeUncurrent();
        m_context.surface()->m_target.unlock();
        delete[] infos;
        m_context.m_nameView->finishNaming();
    }
}
