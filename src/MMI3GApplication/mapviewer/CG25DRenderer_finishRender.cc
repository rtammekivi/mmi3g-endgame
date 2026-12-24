/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CGRenderTarget4lockEv=0x08d0f5f0 _ZN8CGAGLQnx11makeCurrentEP12CGSurfaceQnx=0x08d08be4 _ZN9CGAGLBase5clearEv=0x08d0e050 _ZN11CScreenRectC1ERKS_=0x08121ba0 _ZN7CHBListIiEixEi=0x0805f3e4 _ZNK7CHBListI12CScreenPointEixEi=0x08d133ec _ZN18CGGlobeScaleLevelsC1ERKS_=0x09311994 _ZN18CGGlobeScaleLevelsD1Ev=0x09274624 */
#include "CG25DRenderer.h"
#include "CGGRTile.h"
#include "CGAGLQnx.h"
#include "CHBTrace.h"

extern "C" double sqrt(double value) __asm__("FUN_08048dcc");
extern "C" void glMatrixMode(unsigned mode) __asm__("FUN_0804a0d4");
extern "C" void glPushMatrix() __asm__("FUN_0804c0a8");
extern "C" void glPopMatrix() __asm__("FUN_0804b564");
extern "C" void glLoadMatrixf(const float *matrix) __asm__("FUN_0804ada0");
extern "C" void glMultMatrixf(const float *matrix) __asm__("FUN_08049ea4");
extern "C" void glScalef(float x, float y, float z) __asm__("FUN_0804c968");
extern "C" void glEnable(unsigned capability) __asm__("FUN_0804c1f8");
extern "C" void glDisable(unsigned capability) __asm__("FUN_08049ff4");
extern "C" void glDepthMask(unsigned char isEnabled) __asm__("FUN_0804a064");
extern "C" void glDepthFunc(unsigned function) __asm__("FUN_0804bdd0");
extern "C" void glClearStencil(int value) __asm__("FUN_08049edc");
extern "C" void glClear(unsigned buffers) __asm__("FUN_0804c47c");
extern "C" void glTexEnvf(unsigned target, unsigned name, float value) __asm__("FUN_0804c054");
extern "C" void glColor4f(float red, float green, float blue, float alpha) __asm__("FUN_0804cf18");
extern "C" void glVertexPointer(int size, unsigned type, int stride, const void *pointer) __asm__("FUN_0804b5b8");
extern "C" void glDrawArrays(unsigned mode, int first, int count) __asm__("FUN_08049e50");
extern "C" int glGetError() __asm__("FUN_0804b28c");
extern "C" void glFinish() __asm__("FUN_080498d8");
void setClearDepth(float depth) __asm__("FUN_08cf92b8");
void toMatrix(const double *affine, float *matrix) __asm__("FUN_09259994");
const char *glErrorName(int error) __asm__("FUN_0925a0ac");

extern const CHBTraceInfo traceFinishRender __asm__("d_09d8a34c");
extern const char textCrosshairError[] __asm__("s_09a0c7b4");
extern const char textRenderError[] __asm__("s_09a0c7dc");
extern int rendererFlags __asm__("d_09a5f68c");
extern const int vertexType __asm__("d_09a0a360");

template <> int &CHBList<int>::operator[](int index);
template <> const CScreenPoint &CHBList<CScreenPoint>::operator[](int index) const;

enum {
    GL_LINE_LOOP = 2,
    GL_LEQUAL = 0x203,
    GL_LIGHTING = 0xb50,
    GL_FOG = 0xb60,
    GL_DEPTH_TEST = 0xb71,
    GL_FLOAT = 0x1406,
    GL_MODELVIEW = 0x1700,
    GL_REPLACE = 0x1e01,
    GL_TEXTURE_ENV_MODE = 0x2200,
    GL_TEXTURE_ENV = 0x2300,
    GL_LIGHT0 = 0x4000,
    GL_ALL_BUFFERS = 0x4500
};

enum { ShowAreas = 0x40, NoDepthTest = 0x10000, NoCarsor = 0x20000, NoLight = 0x40000 };
enum { FadeDelay = 30, RedrawDelay = 100 };

struct SG25DVertex {
    float m_x;
    float m_y;
};

static inline SGGRPoint pointOf(const SGGRPosition &position)
{
    return SGGRPoint(position.x(), position.y());
}

static inline const SG25DVertex &vertexOf(const CScreenPoint &corner)
{
    return reinterpret_cast<const SG25DVertex &>(corner);
}

void CG25DRenderer::finishRender()
{
    CHBTrace trace(&traceFinishRender);
    if (!m_isRendering) {
        m_context.surface()->m_target.lock();
        m_context.graphics()->makeCurrent(m_context.surface());
        glMatrixMode(GL_MODELVIEW);
        glPushMatrix();
        beginDrawing();
        m_context.graphics()->clear();
        setClearDepth(1.0f);
        glClearStencil(0);
        glDepthMask(1);
        glClear(GL_ALL_BUFFERS);
        glDepthMask(0);
        glDisable(GL_DEPTH_TEST);
        float matrix[16];
        toMatrix(m_projection.matrix(), matrix);
        const double *view = m_projection.matrix();
        matrix[10] = sqrt(view[0] * view[0] + view[3] * view[3]);
        glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);
        glDepthMask(1);
        glPushMatrix();
        glMultMatrixf(matrix);
        drawTextures();
        glPopMatrix();
        glDepthMask(1);
        if (m_fogLevel > 1.0f)
            drawSky();
        glPushMatrix();
        glScalef(1.0f, -1.0f, 1.0f);
        setLights();
        glPopMatrix();
        glPushMatrix();
        glMultMatrixf(matrix);
        glEnable(GL_DEPTH_TEST);
        glDepthMask(1);
        if ((rendererFlags & ShowAreas) > 0) {
            CScreenRect area(reinterpret_cast<const CScreenRect &>(m_bufferedRect));
            CGGRValue buffered[] = {area.x(), area.y(), area.x() + area.size().width(), area.y(), area.x() + area.size().width(), area.y() + area.size().height(), area.x(), area.y() + area.size().height()};
            glVertexPointer(2, vertexType, 0, buffered);
            glColor4f(1.0f, 1.0f, 0.0f, 1.0f);
            glDrawArrays(GL_LINE_LOOP, 0, 4);
            CGGRValue visible[] = {vertexOf(m_corners[0]).m_x, vertexOf(m_corners[0]).m_y, vertexOf(m_corners[1]).m_x, vertexOf(m_corners[1]).m_y, vertexOf(m_corners[2]).m_x, vertexOf(m_corners[2]).m_y, vertexOf(m_corners[3]).m_x, vertexOf(m_corners[3]).m_y,
                vertexOf(m_textureCorners[0]).m_x, vertexOf(m_textureCorners[0]).m_y, vertexOf(m_textureCorners[1]).m_x, vertexOf(m_textureCorners[1]).m_y, vertexOf(m_textureCorners[2]).m_x, vertexOf(m_textureCorners[2]).m_y, vertexOf(m_textureCorners[3]).m_x, vertexOf(m_textureCorners[3]).m_y};
            glVertexPointer(2, vertexType, 0, visible);
            glColor4f(1.0f, 0.0f, 0.0f, 1.0f);
            glDrawArrays(GL_LINE_LOOP, 0, 4);
            glColor4f(0.0f, 1.0f, 0.0f, 1.0f);
            glDrawArrays(GL_LINE_LOOP, 4, 4);
            for (int i = 0; i < m_visibleTiles.count(); i++) {
                const CGGRTile *tile = (const CGGRTile *)m_visibleTiles[i];
                if (tile && !tile->m_info.m_isEmpty) {
                    const CGGRTransform &transform = tile->m_transform;
                    SGGRPoint low = transform * pointOf(tile->m_limits.m_from);
                    SGGRPoint high = transform * pointOf(tile->m_limits.m_to);
                    CGGRValue points[] = {(float)low.x(), (float)low.y(), (float)high.x(), (float)low.y(), (float)high.x(), (float)high.y(), (float)low.x(), (float)high.y()};
                    glVertexPointer(2, vertexType, 0, points);
                    glColor4f(0.0f, 0.0f, 0.0f, 1.0f);
                    glDrawArrays(GL_LINE_LOOP, 0, 4);
                }
            }
            if (m_styles && m_styles->m_scenery) {
                CGGlobeScaleLevels levels(m_styles->m_style->m_modelScales);
                for (int i = 0; i < levels.count(); i++) {
                    unsigned layer = levels.at(i).m_level;
                    const CHBList<CScreenPoint> &corners = m_styles->m_scenery->layerArea(layer);
                    if (corners.count()) {
                        float *points = new float[corners.count() * 2];
                        for (int j = 0; j < corners.count(); j++) {
                            points[j * 2] = corners[j].x() * 0.0072f;
                            points[j * 2 + 1] = corners[j].y() / 90.0f;
                        }
                        glColor4f((layer >> 4 & 3) / 3.0f, (layer >> 2 & 3) / 3.0f, (layer & 3) / 3.0f, 1.0f);
                        glVertexPointer(2, GL_FLOAT, 0, points);
                        glDrawArrays(GL_LINE_LOOP, 0, corners.count());
                        delete[] points;
                    }
                }
            }
        }
        if (!m_fade) {
            glPushMatrix();
            glLoadMatrixf(m_viewMatrix);
            drawInstances();
            glPopMatrix();
        }
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LEQUAL);
        beginFog();
        renderCityModel();
        glDisable(GL_FOG);
        if (!((rendererFlags & NoDepthTest) > 0))
            glDisable(GL_DEPTH_TEST);
        if (!m_fade)
            drawTexturedFaces();
        if (!((rendererFlags & NoCarsor) > 0) && m_styles) {
            SGGRPoint position = *reinterpret_cast<const CGGRTransform *>(m_projection.matrix()) * reinterpret_cast<const SGGRPoint &>(m_styles->m_position);
            if (position.y() > m_area.m_position.m_y) {
                beginFog();
                glEnable(GL_LIGHT0);
                draw3DCarsor(m_styles, 0, 0, 0);
                glDisable(GL_LIGHTING);
                glDisable(GL_FOG);
            }
        }
        glMatrixMode(GL_MODELVIEW);
        glPopMatrix();
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LEQUAL);
        if (!((rendererFlags & NoLight) > 0))
            drawLight();
        int error = glGetError();
        if (error)
            trace.error(textCrosshairError, glErrorName(error));
        glMatrixMode(GL_MODELVIEW);
        glPopMatrix();
        glDisable(GL_DEPTH_TEST);
        if (m_context.m_surface->kind() == 3)
            glFinish();
        error = glGetError();
        if (error)
            trace.error(textRenderError, error);
        m_context.graphics()->makeUncurrent();
        m_context.surface()->m_target.unlock();
        m_isRendering = 1;
    }
    m_redrawDelay = 0;
    if (m_fade) {
        m_redrawDelay = FadeDelay;
        cycleFade(m_isTextureUpdated ^ 1);
    }
    if (m_skyScale != m_projection.distance())
        m_redrawDelay = RedrawDelay;
    if (!m_isTextureUpdated)
        m_redrawDelay = RedrawDelay;
}
