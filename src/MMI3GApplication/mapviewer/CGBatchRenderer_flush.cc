/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 glEnable=0x0804c1f8 glTexEnvf=0x0804c054 glVertexPointer=0x0804b5b8 glEnableClientState=0x080499d4 glTexCoordPointer=0x08048c44 glColorPointer=0x0804c8c0 glDrawArrays=0x08049e50 glDisableClientState=0x0804c658 glDisable=0x08049ff4 glBindTexture=0x0804c1a4 pthread_mutex_lock=0x0804c770 pthread_mutex_unlock=0x0804bd28 _Z10hbListCopyI8CGVertexEvPT_PKS1_i=0x08d10ad8 _ZdaPv=0x0807e79c _ZN7CHBListI8CGVertexE6insertEiiPKS0_=0x08d10f10 _ZN7CHBListI8CGVertexE6resizeEiRKS0_=0x08d10bf0 _ZN7CHBListI8CGVertexE7reserveEi=0x08d10b54 _ZN7CHBListI8CGVertexEC1Ei=0x08d109c4 _Znaj=0x0807e760 _ZN15CGBatchRenderer3addEPK8CGVectorRK20CGTextureCoordinatesji=0x08d11070 _ZN15CGBatchRenderer4stopEv=0x08d10e94 _ZN15CGBatchRenderer5flushEi=0x08d10c88 _ZN15CGBatchRenderer5startEv=0x08d10964 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGBatchRenderer.h"
#include "CHBTrace.h"

enum {
    GL_TRIANGLE_STRIP = 5,
    GL_BLEND = 0xbe2,
    GL_TEXTURE_2D = 0xde1,
    GL_UNSIGNED_BYTE = 0x1401,
    GL_FLOAT = 0x1406,
    GL_MODULATE = 0x2100,
    GL_TEXTURE_ENV_MODE = 0x2200,
    GL_TEXTURE_ENV = 0x2300,
    GL_NEAREST = 0x2600,
    GL_LINEAR = 0x2601,
    GL_TEXTURE_MAG_FILTER = 0x2800,
    GL_TEXTURE_MIN_FILTER = 0x2801,
    GL_COLOR_ARRAY = 0x8076,
    GL_TEXTURE_COORD_ARRAY = 0x8078
};

extern "C" {
void glEnable(int capability);
void glDisable(int capability);
void glBindTexture(int target, unsigned texture);
void glTexEnvf(int target, int name, float value);
void glEnableClientState(int array);
void glDisableClientState(int array);
void glVertexPointer(int size, int type, int stride, const void *pointer);
void glTexCoordPointer(int size, int type, int stride, const void *pointer);
void glColorPointer(int size, int type, int stride, const void *pointer);
void glDrawArrays(int mode, int first, int count);
int pthread_mutex_lock(CHBMutex *mutex);
int pthread_mutex_unlock(CHBMutex *mutex);
}

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void setTextureParameter(int target, int name, int value) __asm__("FUN_08cf9290");

extern const char s_09830668[] __asm__("s_09830668");
extern const char s_0983067c[] __asm__("s_0983067c");
extern const char s_098306b0[] __asm__("s_098306b0");
extern const CHBTraceInfo traceStart __asm__("d_09d0cba8");
extern const CHBTraceInfo traceStop __asm__("d_09d0cb90");
extern const CHBTraceInfo traceFlush __asm__("d_09d0cb84");

template <> CGVertex &CGVertexList::operator[](int i) __asm__("FUN_08d10aa0");
template <> void CGVertexList::resize(int n, const CGVertex &fill) __asm__("FUN_08d10bf0");
template <> void CGVertexList::insert(int index, int n, const CGVertex *values) __asm__("FUN_08d10f10");

void CGBatchRenderer::start()
{
    CHBTrace trace(&traceStart);
    pthread_mutex_lock(&imageMutex);
    if (m_isStarted)
        hbAssertFailed(56, s_09830668);
    m_isStarted = 1;
}

void CGBatchRenderer::stop()
{
    CHBTrace trace(&traceStop);
    if (!m_isStarted)
        hbAssertFailed(75, s_09830668);
    resize(0, CGVertex());
    m_texture = 0;
    m_isStarted = 0;
    pthread_mutex_unlock(&imageMutex);
}

void CGBatchRenderer::add(const CGVector *corners, const CGTextureCoordinates &coordinates, unsigned color,
                          int isSmooth)
{
    if (!corners)
        hbAssertFailed(93, s_09830668);
    if (!coordinates.m_texture)
        hbAssertFailed(94, s_09830668);
    if (m_texture != coordinates.m_texture && m_texture)
        flush(1);
    m_texture = coordinates.m_texture;
    CGVertex vertex;
    vertex.m_position = corners[0];
    vertex.m_horizontal = coordinates.m_left;
    vertex.m_vertical = coordinates.m_top;
    vertex.m_color = color;
    insert(m_count, 1, &vertex);
    insert(m_count, 1, &vertex);
    vertex.m_position = corners[1];
    vertex.m_horizontal = coordinates.m_left;
    vertex.m_vertical = coordinates.m_bottom;
    vertex.m_color = color;
    insert(m_count, 1, &vertex);
    vertex.m_position = corners[3];
    vertex.m_horizontal = coordinates.m_right;
    vertex.m_vertical = coordinates.m_top;
    vertex.m_color = color;
    insert(m_count, 1, &vertex);
    vertex.m_position = corners[2];
    vertex.m_horizontal = coordinates.m_right;
    vertex.m_vertical = coordinates.m_bottom;
    vertex.m_color = color;
    insert(m_count, 1, &vertex);
    insert(m_count, 1, &vertex);
    if (!m_isStarted)
        flush(isSmooth);
}

void CGBatchRenderer::flush(int isSmooth)
{
    CHBTrace trace(&traceFlush);
    if (!m_count) {
        trace.info(s_0983067c);
        return;
    }
    trace.info(s_098306b0, m_count / 6, m_texture, m_isStarted);
    const char *vertices = (const char *)&(*this)[0];
    glEnable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glBindTexture(GL_TEXTURE_2D, m_texture);
    if (isSmooth != m_isSmooth) {
        int filter = isSmooth ? GL_LINEAR : GL_NEAREST;
        setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filter);
        setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filter);
        m_isSmooth = isSmooth;
    }
    glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glVertexPointer(2, GL_FLOAT, sizeof(CGVertex), vertices);
    glEnableClientState(GL_TEXTURE_COORD_ARRAY);
    glTexCoordPointer(2, GL_FLOAT, sizeof(CGVertex), vertices + 8);
    glEnableClientState(GL_COLOR_ARRAY);
    glColorPointer(4, GL_UNSIGNED_BYTE, sizeof(CGVertex), vertices + 16);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, m_count);
    glDisableClientState(GL_TEXTURE_COORD_ARRAY);
    glDisableClientState(GL_COLOR_ARRAY);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_BLEND);
    resize(0, CGVertex());
    m_texture = 0;
}
