/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZN24CGSurfaceTextureIteratorD1Ev=0x09348b02 _ZN8CHBMutexD1Ev=0x080847ec _ZN16CGSurfaceAreaMapD1Ev=0x093603b8 _ZTV19CGSurfaceTexManager=0x09a172f4 _ZN19CGSurfaceTexManagerD1Ev=0x093604b4 _ZN19CGSurfaceTexManagerD0Ev=0x093603d0 */
#include "CGSurfaceTexManager.h"
#include "CHBTrace.h"

enum {
    GL_TEXTURE_2D = 0xde1,
    GL_UNSIGNED_BYTE = 0x1401,
    GL_RGB = 0x1907,
    GL_LINEAR = 0x2601,
    GL_TEXTURE_MAG_FILTER = 0x2800,
    GL_TEXTURE_MIN_FILTER,
    GL_TEXTURE_WRAP_S,
    GL_TEXTURE_WRAP_T,
    GL_CLAMP_TO_EDGE = 0x812f
};

enum { PixelFormatRgb = 98 };

void glGenTextures(int count, unsigned *textures) __asm__("FUN_0804922c");
void glDeleteTextures(int count, const unsigned *textures) __asm__("FUN_0804cbd0");
void glBindTexture(int target, unsigned texture) __asm__("FUN_0804c1a4");
void glTexImage2D(int target, int level, int internalFormat, int width, int height, int border, int format, int type, const void *pixels) __asm__("FUN_080490f8");
void setTextureParameter(int target, int name, int value) __asm__("FUN_08cf9290");

extern CGGMemTracker memTracker __asm__("d_09d0b444");
extern const CHBString surfaceRenderer __asm__("d_09d8be34");
extern const CHBTraceInfo traceCreateTexture __asm__("d_09d8be68");
extern const CHBTraceInfo traceFreeTexture __asm__("d_09d8be5c");
extern const CHBTraceInfo traceUpdateTextures __asm__("d_09d8be50");
extern const CHBTraceInfo traceFreeLeastRecentlyUsedTex __asm__("d_09d8be38");
extern const char textFreeing[] __asm__("s_09a17304");
extern const char textDeleting[] __asm__("s_09a17318");
extern const char textNoTexture[] __asm__("s_09a17340");
extern const char textureManagerFile[] __asm__("s_09a17350");
extern const char textUnsupported[] __asm__("s_09a17368");
extern const char textAllocated[] __asm__("s_09a17384");

class CGGMemConsumer {
public:
    CGGMemConsumer(const CHBString &consumer) { memTracker.pushConsumer(consumer); }
    ~CGGMemConsumer() { memTracker.popConsumer(); }
};

void CGSurfaceTexManager::freeTexture(CGSurfaceTexture *surface)
{
    CHBTrace trace(&traceFreeTexture);
    unsigned texture = surface->texture();
    memTracker.freeMglDeleteTextures(1, reinterpret_cast<int *>(&texture));
    glDeleteTextures(1, &texture);
    trace.info(textFreeing, texture);
}

int CGSurfaceTexManager::freeLeastRecentlyUsedTex()
{
    CHBTrace trace(&traceFreeLeastRecentlyUsedTex);
    CGSurfaceTexture *surface = m_textures->leastRecentlyUsed();
    if (surface) {
        trace.info(textDeleting, surface->request().m_layer, surface->request().m_container, surface->m_isVisible);
        freeTexture(surface);
        if (!surface->accessor())
            m_textures->deleteElement(surface);
        else
            surface->setTexture(0);
    } else {
        trace.error(textNoTexture);
        hbAssertFailed(295, textureManagerFile);
    }
    return surface != 0;
}

void CGSurfaceTexManager::createTexture(CGSurfaceTexture *surface)
{
    CHBTrace trace(&traceCreateTexture);
    if (surface->hasTexture())
        hbAssertFailed(189, textureManagerFile);
    CGSurfaceAccessor *accessor = surface->accessor();
    if (!accessor) {
        hbAssertFailed(197, textureManagerFile);
    } else {
        if (accessor->pixelFormat() != PixelFormatRgb)
            trace.warning(textUnsupported, accessor->pixelFormat());
        const void *pixels = accessor->pixels();
        CGSurfaceImageSize size;
        accessor->getSize(size);
        if (!pixels) {
            hbAssertFailed(210, textureManagerFile);
        } else {
            unsigned texture = 0;
            glGenTextures(1, &texture);
            memTracker.setTexture(texture);
            memTracker.allocMglTexImage2D(0, GL_RGB, size.m_width, size.m_height, 0, GL_UNSIGNED_BYTE);
            unsigned memory = memTracker.getTextureMemory(surfaceRenderer, 0);
            trace.info(textAllocated, memory, m_memoryLimit);
            if (m_memoryLimit > memory || freeLeastRecentlyUsedTex()) {
                surface->setTexture(texture);
                glBindTexture(GL_TEXTURE_2D, texture);
                glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, size.m_width, size.m_height, 0, GL_RGB, GL_UNSIGNED_BYTE, pixels);
                setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
                setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
                setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
                setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
            } else {
                glDeleteTextures(1, &texture);
                memTracker.freeMglDeleteTextures(1, reinterpret_cast<int *>(&texture));
            }
        }
    }
}

void CGSurfaceTexManager::updateTextures()
{
    CHBTrace trace(&traceUpdateTextures);
    CGMutexLock lock(&m_mutex);
    CGSurfaceTextureIterator textures = m_textures->textures(WithAccessor | WithoutTexture | Visible);
    while (textures.next())
        createTexture(textures.current());
}

CGSurfaceTexManager::~CGSurfaceTexManager()
{
    CGGMemConsumer consumer(surfaceRenderer);
    CGSurfaceTextureIterator textures = m_textures->textures(WithTexture);
    while (textures.next()) {
        freeTexture(textures.current());
        if (textures.current()->accessor())
            textures.current()->setTexture(0);
        else
            m_textures->deleteElement(textures.current());
    }
}
