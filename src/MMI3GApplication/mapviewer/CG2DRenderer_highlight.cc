/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CGRenderTarget4lockEv=0x08d0f5f0 _ZN8CGAGLQnx11makeCurrentEP12CGSurfaceQnx=0x08d08be4 _ZNK8CGAGLQnx10colorDepthEPK12CGSurfaceQnx=0x08d08540 */
#include "CG2DRenderer.h"
#include "CGAGLQnx.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceRenderHighlight __asm__("d_09d8a390");
extern const char textSize[] __asm__("s_09a0cd10");
extern const char textPosition[] __asm__("s_09a0cd24");
extern const char textSizes[] __asm__("s_09a0cd54");
extern const char textDestination[] __asm__("s_09a0cd7c");
extern const char textSegments[] __asm__("s_09a0cdb0");

extern "C" double sqrt(double value) __asm__("FUN_08048dcc");
double _Sin(double angle, unsigned quadrant) __asm__("FUN_080490c0");
float squareRoot(float value) __asm__("FUN_08049788");
void setOrthogonalProjection(float left, float right, float bottom, float top, float near, float far) __asm__("FUN_08cf927c");

extern "C" void glShadeModel(unsigned mode) __asm__("FUN_0804c930");
extern "C" void glEnable(unsigned capability) __asm__("FUN_0804c1f8");
extern "C" void glDisable(unsigned capability) __asm__("FUN_08049ff4");
extern "C" void glBlendFunc(unsigned source, unsigned destination) __asm__("FUN_0804d084");
extern "C" void glEnableClientState(unsigned array) __asm__("FUN_080499d4");
extern "C" void glVertexPointer(int size, unsigned type, int stride, const void *pointer) __asm__("FUN_0804b5b8");
extern "C" void glColorPointer(int size, unsigned type, int stride, const void *pointer) __asm__("FUN_0804c8c0");
extern "C" void glColor4f(float red, float green, float blue, float alpha) __asm__("FUN_0804cf18");
extern "C" void glDrawArrays(unsigned mode, int first, int count) __asm__("FUN_08049e50");
extern "C" void glFinish() __asm__("FUN_080498d8");

enum {
    GL_TRIANGLE_STRIP = 5,
    GL_SRC_ALPHA = 0x302,
    GL_ONE_MINUS_SRC_ALPHA = 0x303,
    GL_CULL_FACE = 0xb44,
    GL_DEPTH_TEST = 0xb71,
    GL_BLEND = 0xbe2,
    GL_FLOAT = 0x1406,
    GL_MODELVIEW = 0x1700,
    GL_PROJECTION = 0x1701,
    GL_SMOOTH = 0x1d01,
    GL_VERTEX_ARRAY = 0x8074,
    GL_COLOR_ARRAY = 0x8076
};

static inline double sine(double angle) { return _Sin(angle, 0); }
static inline double cosine(double angle) { return _Sin(angle, 1); }

static inline double segmentAngle(int segment, int count) { return segment * 2 * 3.14159265358979323846 / count; }

static inline void append(float *&values, float value)
{
    *values = value;
    values++;
}

int CG2DRenderer::renderHighlight()
{
    CHBTrace trace(&traceRenderHighlight);
    trace.info(textSize, m_hasTint);
    if (m_styles) {
        if (m_hasTint > 0) {
            CScreenPoint position(m_highlightX, m_highlightY);
            convertToScreen(position);
            trace.info(textPosition, m_highlightX, m_highlightY);
            trace.info(textSizes, m_highlightInnerSize, m_highlightOuterSize);
            trace.info(textDestination, m_highlightTargetX, m_highlightTargetY);
            int segments = 16;
            float *vertices = new float[(segments + 1) * 4];
            float *colors = new float[(segments + 1) * 8];
            float *vertex = vertices;
            float *color = colors;
            for (int i = 0; i <= segments; i++) {
                append(vertex, position.x() - m_highlightInnerSize * sine(segmentAngle(i, segments)));
                append(vertex, position.y() + m_highlightInnerSize * cosine(segmentAngle(i, segments)));
                append(vertex, position.x() - m_highlightOuterSize * sine(segmentAngle(i, segments)));
                append(vertex, position.y() + m_highlightOuterSize * cosine(segmentAngle(i, segments)));
                append(color, 0);
                append(color, 0);
                append(color, 0);
                append(color, 0);
                append(color, m_tintRed);
                append(color, m_tintGreen);
                append(color, m_tintBlue);
                append(color, m_tintStrength);
            }
            m_context.surface()->m_target.lock();
            m_context.graphics()->makeCurrent(m_context.surface());
            if (m_painter->m_hasTextures)
                m_painter->setViewport(0, m_context.surface()->visibleSize().height() - m_context.surface()->size().height(), m_context.surface()->size().width(), m_context.surface()->size().height());
            m_painter->setMatrixMode(GL_PROJECTION);
            m_painter->loadIdentity();
            setOrthogonalProjection(0, m_context.surface()->size().width(), m_context.surface()->size().height(), 0, -1.0f, 1.0f);
            m_painter->setMatrixMode(GL_MODELVIEW);
            m_painter->loadIdentity();
            m_context.surface()->m_target.unlock();
            m_context.surface()->m_target.lock();
            CGSurfaceQnx *surface = m_context.surface();
            EGLContext context = surface->m_eglContext;
            memTracker.addContext(context, m_context.graphics()->colorDepth(surface));
            glShadeModel(GL_SMOOTH);
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            glEnableClientState(GL_VERTEX_ARRAY);
            glEnableClientState(GL_COLOR_ARRAY);
            glVertexPointer(2, GL_FLOAT, 0, vertices);
            glColorPointer(4, GL_FLOAT, 0, colors);
            glColor4f(1.0f, 0, 0, 0);
            glDisable(GL_CULL_FACE);
            glDisable(GL_DEPTH_TEST);
            trace.info(textSegments, segments);
            glDrawArrays(GL_TRIANGLE_STRIP, 0, (segments + 1) * 2);
            color = colors;
            vertex = vertices;
            for (int i = 0; i <= segments; i++) {
                append(vertex, position.x() - m_highlightOuterSize * sine(segmentAngle(i, segments)));
                append(vertex, position.y() + m_highlightOuterSize * cosine(segmentAngle(i, segments)));
                append(vertex, position.x() - 1200.0 * sine(segmentAngle(i, segments)));
                append(vertex, position.y() + 1200.0 * cosine(segmentAngle(i, segments)));
                append(color, m_tintRed);
                append(color, m_tintGreen);
                append(color, m_tintBlue);
                append(color, m_tintStrength);
                append(color, m_tintRed);
                append(color, m_tintGreen);
                append(color, m_tintBlue);
                append(color, m_tintStrength);
            }
            glVertexPointer(2, GL_FLOAT, 0, vertices);
            glColorPointer(4, GL_FLOAT, 0, colors);
            glDrawArrays(GL_TRIANGLE_STRIP, 0, (segments + 1) * 2);
            if (m_context.graphics()->clientVersion() == 3 || m_context.graphics()->clientVersion() == 0)
                glFinish();
            m_context.graphics()->makeUncurrent();
            m_context.surface()->m_target.unlock();
            delete[] vertices;
            delete[] colors;
        }
        if (m_highlightX != m_highlightTargetX || m_highlightY != m_highlightTargetY) {
            float x = m_highlightTargetX - m_highlightX;
            float y = m_highlightTargetY - m_highlightY;
            float scale = 1.0f / squareRoot(x * x + y * y);
            x *= scale;
            y *= scale;
            float speed = m_styles->m_style->m_highlightSpeed;
            float distance = speed / sqrt(m_view.m_values[0][0] * m_view.m_values[0][0] + m_view.m_values[1][0] * m_view.m_values[1][0]);
            if (scale * distance > 1.0f) {
                m_highlightX = m_highlightTargetX;
                m_highlightY = m_highlightTargetY;
            } else {
                m_highlightX += (int)(x * distance);
                m_highlightY += (int)(y * distance);
            }
            return 0;
        }
    }
    return 1;
}
