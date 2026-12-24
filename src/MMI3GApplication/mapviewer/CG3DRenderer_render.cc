/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12SGGRTileRectC1ERKS_=0x08121ba0 _ZN12CGGRTileDataC1ERKS_=0x0925a604 _ZN13CGGlobeBufferC1Ej=0x093c2cf4 */
#include "CG3DRenderer.h"
#include "CGGRTile.h"
#include "CHBTrace.h"

extern "C" double sqrt(double value) __asm__("FUN_08048dcc");

extern const CHBTraceInfo traceRender __asm__("d_09d89f80");
extern int terrainOptions __asm__("d_09a5f67c");

enum { NoMap = 1, TurnChange = 1, MoveChange = 8 };

struct SG3DStyleHandler {
    void updateCities(int isStyleChanged, int isForced) __asm__("FUN_0926ca80");

    int m_0[609];
    int m_isForced;
    int m_isStyleChanged;
};

class CG3DNamingJobs {
public:
    void clear() __asm__("FUN_09321094");
    void add(CG3DRenderer *renderer, CGGlobeBuffer *tiles, int count, const SGGlobePoint &offset, unsigned zoom, int isQuickDraw,
        const SGGlobeRectState &request, const CGGlobeCamera &camera, int textureSize, int listener) __asm__("FUN_09321634");
};

inline void *operator new(unsigned, void *data) { return data; }

static inline CScreenPoint operator-(const SGGlobePoint &a, const SGGlobePoint &b)
{
    return CScreenPoint(a.m_x - b.m_x, a.m_y - b.m_y);
}

#define COPY_TILES(line, infos)                                                                          \
    for (int i = 0; i < (int)count; i++) {                                                                    \
        if (!tiles[i]) {                                                                                 \
            hbAssertFailed(line, fileCG3DRenderer);                                                      \
        } else {                                                                                         \
            new (&infos[i]) SGGRTileInfo(tiles[i]->info());                                              \
        }                                                                                                \
    }

void CG3DRenderer::render(const SGGlobeHeightArea &area, unsigned count, CGGRTile *const *tiles, const CGGlobeCamera *camera, unsigned changes)
{
    CHBTrace trace(&traceRender);
    if (!((terrainOptions & NoMap) > 0)) {
        bool isChanged = m_3912 != count;
        if (tiles) {
            for (unsigned i = 0; i < count; i++) {
                if (tiles[i] && !tiles[i]->m_68)
                    isChanged = 1;
            }
        }
        m_rectState.m_isTileChanged = m_rectState.m_isTileChanged || isChanged;
        const double *matrix = camera->viewMatrix();
        float scale = sqrt(matrix[0] * matrix[0] + matrix[3] * matrix[3]);
        int isScaled = 0;
        if (m_5088 * scale < 0.9f || m_5088 * scale > 1.1f)
            isScaled = 1;
        if (tiles && m_projection && (!isNaming() || isScaled) && m_styles) {
            unsigned moves = 0;
            const SGGlobePose &pose = camera->pose();
            CScreenPoint offset = pose.pixel() - m_camera.pose().pixel();
            if (!((terrainOptions & NoMap) > 0)) {
                moves = changes;
                if (camera->distance() != m_camera.distance() || pose.heading() != m_camera.pose().heading())
                    moves |= TurnChange;
                CScreenPoint origin(0, 0);
                if (offset.m_x || offset.m_y)
                    moves |= MoveChange;
            }
            m_rectState.m_changes |= moves;
            m_camera = *camera;
            updateBufferedRect(area);
            SG3DStyleHandler *style = (SG3DStyleHandler *)m_styles->m_style;
            if (style->m_isStyleChanged == 1 || style->m_isForced == 1) {
                style->updateCities(style->m_isStyleChanged, style->m_isForced);
                style->m_isStyleChanged = 0;
                style->m_isForced = 0;
            }
            if (isScaled) {
                if (reinterpret_cast<CGGlobeBuffer &>(m_indices).size() < count * sizeof(SGGRTileInfo)) {
                    CGGlobeBuffer larger(count * 3u / 2 * sizeof(SGGRTileInfo));
                    reinterpret_cast<CGGlobeBuffer &>(m_indices).swap(larger);
                }
                SGGRTileInfo *infos = (SGGRTileInfo *)reinterpret_cast<CGGlobeBuffer &>(m_indices).data();
                COPY_TILES(1877, infos)
                reinterpret_cast<CG3DNamingJobs &>(m_modelView).clear();
                m_5088 = 1.0f / scale;
                int textureSize = m_context.m_device->m_size.m_x * m_context.m_device->m_size.m_y;
                doNaming(reinterpret_cast<CGGlobeBuffer *>(&m_indices), count, (const SGGlobePoint &)offset, m_viewScale, 1, reinterpret_cast<const SG3DNamingRequest &>(m_rectState), *camera,
                    textureSize, 0, 1);
            }
            if (m_rectState.m_changes || m_rectState.m_isTileChanged || m_rectState.m_isChanged) {
                m_4428 = new CGGlobeBuffer(count * sizeof(SGGRTileInfo));
                SGGRTileInfo *infos = (SGGRTileInfo *)m_4428->data();
                COPY_TILES(1909, infos)
                m_4524 = 1;
                m_isDrawing = 0;
                m_isImageListChanged = 0;
                int textureSize = m_context.m_device->m_size.m_x * m_context.m_device->m_size.m_y;
                reinterpret_cast<CG3DNamingJobs &>(m_modelView).add(this, m_4428, count, (const SGGlobePoint &)offset, m_viewScale, m_4432, m_rectState, *camera,
                    textureSize, (int)m_styles->m_viewState);
            }
            if (m_context.m_nameView) {
                m_3912 = count;
                if (!m_4432) {
                    m_rectState.m_changes = 0;
                    m_rectState.m_isTileChanged = 0;
                    m_rectState.m_isChanged = 0;
                }
            }
        }
    }
}
