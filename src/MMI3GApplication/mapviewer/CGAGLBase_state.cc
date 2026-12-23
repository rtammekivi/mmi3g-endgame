/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: printf=0x08048fc4 __get_errno_ptr=0x0804acc0 eglGetError=0x0804b644 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 pthread_mutex_lock=0x0804c770 pthread_mutex_unlock=0x0804bd28 __fpscr_values=0x09a61230 _ZTV9CGAGLBase=0x0982fdb4 glGetString=0x0804be24 glClearColor=0x0804b970 glViewport=0x0804a3ac glMatrixMode=0x0804a0d4 glLoadIdentity=0x0804b3f8 strstr=0x0804ae2c _ZN12CGClearColorC1Effff=0x08cf9324 _ZN13CGGRImageList7releaseEP7CGImage=0x08d0eeb4 _ZN14CGRenderTargetC1Ev=0x08d0f59c _ZN16CGShadowImageMapC1Ev=0x08d0e4b0 _ZN9CGAGLBase10detectModeEv=0x08d0dfa4 _ZN9CGAGLBase11deleteImageEP7CGImage=0x08d0e0a0 _ZN9CGAGLBase11setViewportEP9CGSurfaceRK11CScreenRect=0x08d0e1b4 _ZN9CGAGLBase14loadExtensionsEv=0x08d0de30 _ZN9CGAGLBase5clearEv=0x08d0e050 _ZN9CGAGLBase9setOpenGLEi=0x08d0e118 _ZN9CGAGLBaseC1EPv=0x08d0e4c8 _ZN9CGSurfaceC1Ev=0x08d0ddf4 */
#include "CGAGLQnx.h"

enum { GL_MODELVIEW = 0x1700, GL_PROJECTION = 0x1701, GL_RENDERER = 0x1f01 };

extern "C" {
char *strstr(const char *text, const char *part);
const char *glGetString(unsigned name);
void glClearColor(float red, float green, float blue, float alpha);
void glViewport(int x, int y, int width, int height);
void glMatrixMode(unsigned mode);
void glLoadIdentity();
}

void setOrthogonalProjection(float left, float right, float bottom, float top, float zNear, float zFar)
    __asm__("FUN_08cf927c");

extern const char s_0982ff58[] __asm__("s_0982ff58");
extern const char s_0982ff60[] __asm__("s_0982ff60");
extern const char s_0982ff68[] __asm__("d_0982ff68");
extern const char s_0982ff6c[] __asm__("s_0982ff6c");
extern const char s_0982ff74[] __asm__("s_0982ff74");
extern const char s_0982ff7c[] __asm__("s_0982ff7c");
extern CHBMutex openGLMutex __asm__("d_09d0caac");
extern int isOpenGLSelected __asm__("d_09a5af7c");
extern int selectedOpenGL __asm__("d_09a5af80");

CGSurface::CGSurface()
    : m_size(0, 0), m_colorDepth(0), m_visibleSize(0, 0), m_bufferWidth(0), m_bufferHeight(0), m_hasAlphaChannel(0),
      m_hasAlphaSurface(0)
{
}

CGAGLBase::CGAGLBase(void *buffer) : m_clearColor(1, 1, 0, 1), m_buffer(buffer), m_mode(0), m_isOpenGL(0)
{
}

void CGAGLBase::detectMode()
{
    const char *renderer = glGetString(GL_RENDERER);
    if (renderer) {
        if (strstr(renderer, s_0982ff58))
            m_mode = CarmineMode;
        else if (strstr(renderer, s_0982ff60))
            m_mode = CoralMode;
        else if (strstr(renderer, s_0982ff68) || strstr(renderer, s_0982ff6c))
            m_mode = PbufferMode;
        else if (strstr(renderer, s_0982ff74))
            m_mode = FpgaMode;
    }
    loadExtensions();
}

void CGAGLBase::clear()
{
    float blue = m_clearColor.m_channels[0];
    float green = m_clearColor.m_channels[1];
    float red = m_clearColor.m_channels[2];
    glClearColor(red / 255.0f, green / 255.0f, blue / 255.0f, 0);
}

void CGAGLBase::deleteImage(CGImage *image)
{
    if (image) {
        imageList.release(image);
        if (image->shadow()) {
            imageList.release(image->shadow());
            delete image->shadow();
        }
        delete image;
    }
}

void CGAGLBase::setOpenGL(int isOpenGL)
{
    m_isOpenGL = isOpenGL;
    CGMutexLock lock(&openGLMutex);
    if (isOpenGLSelected) {
        if (selectedOpenGL != m_isOpenGL)
            hbAssertFailed(364, s_0982ff7c);
    } else {
        selectedOpenGL = m_isOpenGL;
        isOpenGLSelected = 1;
    }
}

void CGAGLBase::setViewport(CGSurface *surface, const CScreenRect &area)
{
    glViewport(area.x(), surface->m_visibleSize.height() - area.bottom(), area.size().width(), area.size().height());
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    setOrthogonalProjection(area.x(), area.right(), area.bottom(), area.y(), -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}
