/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 printf=0x08048fc4 __get_errno_ptr=0x0804acc0 gf_draw_begin=0x08049dc4 gf_draw_finish=0x0804cf88 gf_draw_end=0x0804ca10 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZNK8CGAGLQnx10colorDepthEPK12CGSurfaceQnx=0x08d08540 _ZN8CGAGLQnx12clearSurfaceEP12CGSurfaceQnxRK11CScreenRect=0x08d09874 _ZN8CGAGLQnx11setClippingEP12CGSurfaceQnxRK11CScreenRect=0x08d09500 _ZN8CGAGLQnx15disableClippingEP12CGSurfaceQnx=0x08d09680 _ZN15CGBatchRenderer5startEv=0x08d10964 _ZN15CGBatchRenderer4stopEv=0x08d10e2c _ZN7CHBListIP22CGGRImageInstanceGroupEixEi=0x093080cc */
#include "CG2DRenderer.h"
#include "CGGR2DRenderJob.h"
#include "CGAGLQnx.h"
#include "CGBatchRenderer.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceRender __asm__("d_09d8a3f0");
extern const CHBTraceInfo traceRenderGroups __asm__("d_09d8a3e4");
extern const char textArea[] __asm__("s_09a0cf00");
extern const char textDrawBegin[] __asm__("s_09a0ce68");
extern const char textDrawFinish[] __asm__("s_09a0ced4");
extern const char textError[] __asm__("s_09a0ce94");
extern const char textLine[] __asm__("d_09a0ced0");

extern "C" int gf_draw_finish(gf_context_t context);
extern "C" void glMatrixMode(unsigned mode) __asm__("FUN_0804a0d4");
extern "C" void glLoadIdentity() __asm__("FUN_0804b3f8");
extern "C" void glEnable(unsigned capability) __asm__("FUN_0804c1f8");
extern "C" void glDisable(unsigned capability) __asm__("FUN_08049ff4");
extern "C" void glScissor(int x, int y, int width, int height) __asm__("FUN_0804a518");
void setOrthogonalProjection(float left, float right, float bottom, float top, float near, float far) __asm__("FUN_08cf927c");

enum { GL_SCISSOR_TEST = 0xc11, GL_MODELVIEW = 0x1700, GL_PROJECTION = 0x1701, GL_TEXTURE = 0x1702 };
enum { TiltFeature = 32, HiddenFeatures = 6, AllLayers = 31 };

struct SG2DFactory {
    int m_0[6];
    int m_hasLevels;
    int m_28[283];
    int m_mapKind;
    int m_isTilted;
    int m_1168[51];
    int m_level;
    unsigned m_features;
    int m_1380[3];
    float m_longestLine;

    int level() const { return m_hasLevels ? m_level : 0; }
};

struct CG2DCorner : SGGRPoint {
    CG2DCorner() : SGGRPoint(0, 0) {}
    ~CG2DCorner() {}
};

class CG2DTileDrawer {
public:
    void draw(const CGGRTransform &view, const SGGRPoint *corners, CGSurfaceQnx *surface, float zoom, float longest,
        const CGGRCancelFlag *cancelFlag, CGMapPainter *painter, int flags, int kind, int level, int width, int markedStyle,
        unsigned char layers, unsigned features) __asm__("FUN_092b33a4");
};

#define CHECK_GRAPHICS(line, call, text)                                                                 \
    if (int error = call) {                                                                              \
        const char *name = gfErrorName(error);                                                           \
        CHBString message;                                                                               \
        message.format(textError, fileCG2DRenderer, line, name, text, *__get_errno_ptr());               \
        trace.error(message.c_str());                                                                    \
        hbErrorLog(0, 1, message.c_str());                                                               \
        printf(textLine, message.c_str());                                                               \
    }

static inline int isEmpty(const CScreenSize &size)
{
    return size.width() == 0 || size.height() == 0;
}

__attribute__((always_inline)) inline void CG2DRenderer::renderGroups(const CScreenRect &area, const CGGRCancelFlag &cancelFlag)
{
    CHBTrace trace(&traceRenderGroups);
    if (isEmpty(area.m_size))
        return;
    int kindCount = m_groups.count();
    m_context.graphics()->setClipping(&m_surface, area);
    if (m_context.graphics()->pixelFormat())
        batchRenderer.start();
    int i;
    for (i = 0; i < kindCount; i++) {
        CG2DGroupList &groups = m_groups[i].m_value;
        int count = groups.count();
        for (int j = 0; j < count; j++) {
            if (cancelFlag.isSet()) {
                if (m_context.graphics()->pixelFormat())
                    batchRenderer.cancel();
                m_context.graphics()->disableClipping(&m_surface);
                return;
            }
            CGGRImageInstanceGroup *group = groups[j];
            if (group)
                renderGroupShadows(group, area);
        }
    }
    for (i = 0; i < kindCount; i++) {
        CG2DGroupList &groups = m_groups[i].m_value;
        int count = groups.count();
        for (int j = 0; j < count; j++) {
            if (cancelFlag.isSet()) {
                if (m_context.graphics()->pixelFormat())
                    batchRenderer.cancel();
                m_context.graphics()->disableClipping(&m_surface);
                return;
            }
            CGGRImageInstanceGroup *group = groups[j];
            renderGroup(group, area);
        }
    }
    if (m_context.graphics()->pixelFormat())
        batchRenderer.stop();
    m_context.graphics()->disableClipping(&m_surface);
}

void CG2DRenderer::render(const CScreenRect &area)
{
    CHBTrace trace(&traceRender);
    trace.info(textArea, area.x(), area.y(), area.m_size.width(), area.m_size.height());
    if (m_cancelFlag) {
        if (area.m_size.width() != 0 && area.m_size.height() != 0) {
            CG2DCorner corners[4];
            transformCorners(corners, area, m_inverse);
            EGLContext context = m_surface.m_eglContext;
            memTracker.addContext(context, m_context.graphics()->colorDepth(&m_surface));
            m_context.graphics()->clearSurface(&m_surface, area);
            if (m_context.m_surface->kind() == 3) {
                CHECK_GRAPHICS(1383, gf_draw_begin(m_surface.m_gfContext), textDrawBegin)
                CHECK_GRAPHICS(1384, gf_draw_finish(m_surface.m_gfContext), textDrawFinish)
                gf_draw_end(m_surface.m_gfContext);
            }
            m_buffer.beginDrawing(&m_surface);
            m_painter->begin(&m_surface);
            m_painter->setViewport(area.x(), m_surface.m_visibleSize.height() - (area.y() + area.m_size.height()), area.m_size.width(), area.m_size.height());
            glEnable(GL_SCISSOR_TEST);
            glScissor(area.x(), m_surface.m_visibleSize.height() - (area.y() + area.m_size.height()), area.m_size.width(), area.m_size.height());
            m_painter->setMatrixMode(GL_PROJECTION);
            m_painter->loadIdentity();
            setOrthogonalProjection(area.x(), area.x() + area.m_size.width(), area.y() + area.m_size.height(), area.y(), -1.0f, 1.0f);
            m_painter->setMatrixMode(GL_MODELVIEW);
            m_painter->loadIdentity();
            m_buffer.endDrawing(&m_surface);
            int flags = m_hasTiles;
            const SG2DFactory *factory = (const SG2DFactory *)m_context.m_factory;
            if (factory->m_isTilted)
                flags |= TiltFeature;
            int level = factory->level();
            unsigned features = ((const SG2DFactory *)m_context.m_factory)->m_features & ~HiddenFeatures;
            float zoom = m_styles ? m_styles->m_camera.pose().zoom() : 0.0f;
            if (m_styles && m_styles->m_396 && m_592) {
                const SG2DFactory *options = (const SG2DFactory *)m_context.m_factory;
                int kind = options->m_mapKind;
                float longest = options->m_longestLine;
                reinterpret_cast<CG2DTileDrawer &>(m_surfaces).draw(m_view, corners, &m_surface, zoom, longest, m_cancelFlag,
                    m_painter, flags, kind, level, 0, m_592, m_styles->m_viewKind, features);
            } else {
                float zoom = m_styles ? m_styles->m_camera.pose().zoom() : 0.0f;
                const SG2DFactory *options = (const SG2DFactory *)m_context.m_factory;
                int kind = options->m_mapKind;
                float longest = options->m_longestLine;
                reinterpret_cast<CG2DTileDrawer &>(m_surfaces).draw(m_view, corners, &m_surface, zoom, longest, m_cancelFlag,
                    m_painter, flags, kind, level, 0, 0, AllLayers, features);
            }
            if (m_context.m_surface->kind() == 3 || m_context.m_surface->kind() == 0) {
                m_buffer.beginDrawing(&m_surface);
                m_painter->unused11();
                m_buffer.endDrawing(&m_surface);
            }
        }
        m_buffer.beginDrawing(&m_surface);
        glMatrixMode(GL_TEXTURE);
        glLoadIdentity();
        glMatrixMode(GL_MODELVIEW);
        drawStyle(&m_surface, area);
        renderGroups(area, *m_cancelFlag);
        if (m_context.m_surface->kind() == 3 || m_context.m_surface->kind() == 0)
            m_painter->unused11();
        glDisable(GL_SCISSOR_TEST);
        m_buffer.endDrawing(&m_surface);
    }
}
