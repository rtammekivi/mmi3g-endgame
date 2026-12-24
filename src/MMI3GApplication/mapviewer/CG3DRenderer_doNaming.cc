/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _FSin=0x0804a10c __fpscr_values=0x09a61230 _ZdlPv=0x0807e414 pthread_mutex_unlock=0x0804bd28 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CScreenRectC1ERKS_=0x08121ba0 _ZN12SGGRTileRectC1ERKS_=0x08121ba0 _ZN12CGGlobeSignsC1Ev=0x092e4938 _ZN12CGGlobeSignsD1Ev=0x092e4958 */
#include "CG3DRenderer.h"
#include "CGFaceRenderer.h"
#include "CGGRTile.h"

extern "C" double sqrt(double value) __asm__("FUN_08048dcc");
extern "C" float _FSin(float angle, unsigned quadrant);
extern "C" float ceilf(float value) __asm__("FUN_0804c594");

extern const CHBTraceInfo traceDoNaming __asm__("d_09d8a154");
extern const char textTile[] __asm__("s_09a0b170");
extern const char textDoNaming[] __asm__("s_09a0b1b0");

class CGGlobeSigns {
public:
    CGGlobeSigns();
    ~CGGlobeSigns();

private:
    int m_0[3];
    int m_12[7];
};

void destroyTiles(SGGRTileInfo *tiles, int count) __asm__("FUN_092e49b4");

struct SG3DNamingRequest {
    CScreenRect area() const { return m_area; }

    unsigned m_flags;
    int m_isChanged;
    int m_state;
    int m_12;
    CScreenRect m_area;
};

class CGGRBuildNotification {
public:
    void create(int listener) __asm__("FUN_092d9afe");
    void send() __asm__("FUN_092d9df0");

private:
    int m_listener;
};

static inline int intersects(const CScreenRect &first, const SGGRTileRect &second)
{
    return first.x() < second.x() + second.width() && first.x() + first.size().width() > second.x()
        && first.y() < second.y() + second.height() && first.y() + first.size().height() > second.y();
}

static inline int hasNames(SGGlobeNameView *view, CGGlobeBuffer *list) { return view && list; }

void CG3DRenderer::doNaming(CGGlobeBuffer *list, int count, const SGGlobePoint &offset, unsigned zoom, int isQuickDraw, const SG3DNamingRequest &request,
    const CGGlobeCamera &camera, int textureSize, int listener, int isShared)
{
    CHBTrace trace(&traceDoNaming);
    if (hasNames(m_context.m_nameView, list) && m_styles) {
        SGGRTileInfo *tiles = (SGGRTileInfo *)list->data();
        SGFacePosition eye = camera.eye();
        SGFacePosition direction = camera.direction();
        const double *matrix = camera.viewMatrix();
        float factor = sqrt(matrix[0] * matrix[0] + matrix[3] * matrix[3]);
        float distance = (SGFacePosition(camera.pose().position().x(), camera.pose().position().y(), 0) - eye) * direction;
        float density = _FSin(camera.distance() / 57.295780f, 1) * 256.0f / textureSize;
        for (int i = 0; i < count; i++) {
            if (!tiles) {
                hbAssertFailed(6630, fileCG3DRenderer);
            } else {
                SGGRTileRect area = tiles[i].m_area;
                tiles[i].m_isVisible = intersects(request.m_area, area);
                SGFacePosition center((area.x() + (area.x() + area.width())) * 0.5f, (area.y() + (area.y() + area.height())) * 0.5f, 0);
                float depth = (center - eye) * direction;
                if (distance > depth)
                    depth = distance;
                float scale = distance / depth * factor;
                tiles[i].m_pixels.m_count = (int)ceilf(area.width() * scale * area.height() * scale * density);
                trace.info(textTile, i, area.x(), area.y(), area.x() + area.width(), area.y() + area.height(), depth, scale, tiles[i].m_pixels.m_count);
            }
        }
        CGGlobeSigns signs;
        int hasNewSigns = takeSigns(signs);
        int isOutdated = 0;
        if (!isQuickDraw && (request.m_state || request.m_flags >> 4 & 1 || request.m_isChanged))
            isOutdated = 1;
        const CScreenRect &bounds = request.m_area;
        trace.info(textDoNaming, isQuickDraw, request.m_flags, request.m_state, CScreenRect(bounds).x(), CScreenRect(bounds).y(), CScreenRect(bounds).size().width(), CScreenRect(bounds).size().height(), isOutdated);
        m_context.m_nameView->startNaming(this, camera, tiles, count, request.m_state, signs, hasNewSigns, request.m_flags, zoom, offset, isOutdated ? -1 : 0, camera.viewMatrix());
        while (m_context.m_nameView->doNamingStep())
            ;
        m_context.m_nameView->finishNaming();
        destroyTiles(tiles, count);
        if (!isShared)
            delete list;
    }
    m_4524 = 0;
    if (listener && m_isImageListChanged) {
        CGGRBuildNotification notification;
        notification.create(listener);
        notification.send();
    }
}
