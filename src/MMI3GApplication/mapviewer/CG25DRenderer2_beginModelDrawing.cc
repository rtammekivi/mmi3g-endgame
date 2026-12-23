/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 memcpy=0x08049910 memset=0x0804b7cc _ZN8CGAGLQnx11makeCurrentEP12CGSurfaceQnx=0x08d08be4 _ZN14CGRenderTarget4lockEv=0x08d0f5f0 .rodata=0x09a0c084 */
#include "CG25DRenderer2.h"

extern "C" double sqrt(double value) __asm__("FUN_08048dcc");
double _Sin(double angle, unsigned quadrant) __asm__("FUN_080490c0");
float squareRoot(float value) __asm__("FUN_08049788");
void toMatrix(const double *affine, float *matrix) __asm__("FUN_09259994");

extern "C" void glMatrixMode(unsigned mode) __asm__("FUN_0804a0d4");
extern "C" void glPushMatrix() __asm__("FUN_0804c0a8");
extern "C" void glLoadIdentity() __asm__("FUN_0804b3f8");
extern "C" void glMultMatrixf(const float *matrix) __asm__("FUN_08049ea4");
extern "C" void glViewport(int x, int y, int width, int height) __asm__("FUN_0804a3ac");
extern "C" void glScalef(float x, float y, float z) __asm__("FUN_0804c968");
extern "C" void glTranslatef(float x, float y, float z) __asm__("FUN_0804cd58");
extern "C" void glEnable(unsigned capability) __asm__("FUN_0804c1f8");
extern "C" void glDisable(unsigned capability) __asm__("FUN_08049ff4");
extern "C" void glLightfv(unsigned light, unsigned name, const float *values) __asm__("FUN_0804b254");
extern "C" void glLightModelfv(unsigned name, const float *values) __asm__("FUN_0804cc94");
extern "C" void glClear(unsigned buffers) __asm__("FUN_0804c47c");
extern "C" void glBlendFunc(unsigned source, unsigned destination) __asm__("FUN_0804d084");
extern "C" void glEnableClientState(unsigned array) __asm__("FUN_080499d4");
extern "C" void glDepthMask(unsigned char isEnabled) __asm__("FUN_0804a064");
extern "C" void glShadeModel(unsigned mode) __asm__("FUN_0804c930");

enum {
    GL_DEPTH_BUFFER_BIT = 0x100,
    GL_SRC_ALPHA = 0x302,
    GL_ONE_MINUS_SRC_ALPHA = 0x303,
    GL_CULL_FACE = 0xb44,
    GL_LIGHTING = 0xb50,
    GL_LIGHT_MODEL_AMBIENT = 0xb53,
    GL_DEPTH_TEST = 0xb71,
    GL_BLEND = 0xbe2,
    GL_AMBIENT = 0x1200,
    GL_DIFFUSE = 0x1201,
    GL_POSITION = 0x1203,
    GL_MODELVIEW = 0x1700,
    GL_PROJECTION = 0x1701,
    GL_TEXTURE = 0x1702,
    GL_FLAT = 0x1d00,
    GL_LIGHT0 = 0x4000,
    GL_VERTEX_ARRAY = 0x8074
};

void CG25DRenderer2::beginModelDrawing(const SGGlobeStyle *style)
{
    CGSurfaceQnx *surface = modelSurface();
    surface->m_target.lock();
    m_context.graphics()->makeCurrent(surface);
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glMatrixMode(GL_TEXTURE);
    glLoadIdentity();
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    if (m_target.m_kind == Offscreen) {
        glViewport(0, surface->visibleSize().height() - surface->size().height(), surface->size().width(), surface->size().height());
        glScalef((float)m_context.surface()->size().width() / surface->size().width(), (float)m_context.surface()->size().height() / surface->size().height(), 1.0f);
        glTranslatef(1.0f - m_viewCenter.x() * 2.0f / m_context.surface()->size().width(), m_viewCenter.y() * 2.0f / m_context.surface()->size().height() - 1.0f, 0);
    } else {
        glViewport(0, m_context.surface()->visibleSize().height() - m_context.surface()->size().height(), m_context.surface()->size().width(), m_context.surface()->size().height());
    }
    if (!m_styles) {
        hbAssertFailed(1026, fileCG25DRenderer2);
        return;
    }
    glMultMatrixf(m_perspectiveMatrix);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    float diffuse[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    float position[4] = {-1.0f, -2.0f, 2.0f, 0};
    SGLightVector none;
    none.m_values[3] = 1.0f;
    double angle = (float)style->m_lightAngle * 3.14159265358979323846 / 180;
    position[0] = _Sin(angle, 0);
    position[1] = _Sin(angle, 1);
    float slope = 1.0f / style->m_lightRatio;
    if (slope >= 1.0f) {
        position[0] = 0;
        position[1] = 0;
        position[2] = 1.0f;
    } else {
        position[2] = slope / squareRoot(1.0f - slope * slope);
    }
    float brightness = style->m_lightRatio - 1.0f;
    SGLightVector ambient;
    ambient.m_values[3] = 1.0f;
    ambient.m_values[0] = brightness;
    ambient.m_values[1] = brightness;
    ambient.m_values[2] = brightness;
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glLightfv(GL_LIGHT0, GL_POSITION, position);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient.m_values);
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, none.m_values);
    glClear(GL_DEPTH_BUFFER_BIT);
    glDisable(GL_CULL_FACE);
    glDisable(GL_BLEND);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnableClientState(GL_VERTEX_ARRAY);
    glEnable(GL_DEPTH_TEST);
    glDepthMask(1);
    glShadeModel(GL_FLAT);
    float view[16];
    toMatrix(m_camera.viewMatrix(), view);
    const double *matrix = m_camera.viewMatrix();
    view[10] = sqrt(matrix[0] * matrix[0] + matrix[3] * matrix[3]);
    glMultMatrixf(view);
}
