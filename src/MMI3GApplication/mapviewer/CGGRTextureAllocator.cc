/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZdaPv=0x0807e79c _ZN13CG3DRectangleC1Eiiii=0x08d0b664 _ZN13CG3DRectangleC1ERK11CScreenRect=0x08d0b6cc _ZN13CG3DRectangleC1Ev=0x08d0b728 _ZN16CG3DRectangleSet3addERK13CG3DRectangle=0x08d0cb90 _ZN16CG3DRectangleSet8allocateERK7CGPixelRS0_=0x08d0d1f4 _ZN16CG3DRectangleSetC1Ev=0x08d0b770 _ZN18CGTextureAllocator11findTextureEv=0x08d0b8ec _ZN18CGTextureAllocator8allocateEP15CGTextureRegionP8CGAGLQnxRK11CScreenSize=0x08d0d36c _ZN7CHBListI13CG3DRectangleE5clearEv=0x08d0c2a0 _ZN7CHBListI13CG3DRectangleE6resizeEiRKS0_=0x08d0c218 _ZN7CHBListI13CG3DRectangleE7reserveEi=0x08d0c174 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CGTexture11tryAllocateEP15CGTextureRegionRK11CScreenSize=0x08d0d258 _ZN9CGTexture4freeEP15CGTextureRegion=0x08d0ccf4 _ZN9CGTexture5resetEv=0x08d0cc48 _ZN9CGTexture8allocateEP15CGTextureRegionRK11CScreenSize=0x08d0d2e8 _ZN9CGTextureC1Ei=0x08d0ce28 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znaj=0x0807e760 _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 _ZN11CScreenRectC1Ev=0x080bbd60 _ZN7CHBListIP15CGTextureRegionEC1Ev=0x08d0b504 _Znwj=0x0807e738 glPixelStorei=0x08048e58 glGenTextures=0x0804922c glBindTexture=0x0804c1a4 glTexImage2D=0x080490f8 */
#include "CGGRTextureAllocator.h"

enum {
    GL_TEXTURE_2D = 0xde1,
    GL_UNPACK_ALIGNMENT = 0xcf5,
    GL_UNSIGNED_BYTE = 0x1401,
    GL_RGBA = 0x1908,
    GL_LINEAR = 0x2601,
    GL_TEXTURE_MAG_FILTER = 0x2800,
    GL_TEXTURE_MIN_FILTER = 0x2801,
    GL_TEXTURE_WRAP_S = 0x2802,
    GL_TEXTURE_WRAP_T = 0x2803,
    GL_REPEAT = 0x2901
};

extern "C" {
void glPixelStorei(int name, int value);
void glGenTextures(int count, unsigned *textures);
void glBindTexture(int target, unsigned texture);
void glTexImage2D(int target, int level, int internalFormat, int width, int height, int border, int format, int type,
                  const void *pixels);
}

void setTextureParameter(int target, int name, int value) __asm__("FUN_08cf9290");

extern const char s_0982fc94[] __asm__("s_0982fc94");
extern const CHBTraceInfo traceAllocate __asm__("d_09d0ca78");

CGTexture::CGTexture(int size) : m_size(size), m_name(0)
{
    CGTextureLock lock;
    unsigned *pixels = new unsigned[m_size * m_size];
    if (pixels) {
        for (int i = 0; i < m_size * m_size; i++)
            pixels[i] = 0;
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glGenTextures(1, &m_name);
        glBindTexture(GL_TEXTURE_2D, m_name);
        setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        memTracker.begin(CHBString(s_0982fc94));
        memTracker.addTexture(m_name);
        memTracker.addTextureImage(0, GL_RGBA, m_size, m_size, 0, GL_UNSIGNED_BYTE);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, m_size, m_size, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
        delete[] pixels;
        m_freeAreas.add(CG3DRectangle(0, 0, m_size, m_size));
        memTracker.end();
    }
}

void CGTexture::reset()
{
    imageBatches.flush(1);
    for (int i = 0; i < m_regions.m_count; i++)
        m_regions[i]->set(0, CScreenRect());
    m_regions.resize(0, 0);
    m_freeAreas.clear();
    m_freeAreas.add(CG3DRectangle(0, 0, m_size, m_size));
}

void CGTexture::free(CGTextureRegion *const region)
{
    if (region->isAllocated()) {
        CGTextureRegionList &regions = m_regions;
        imageBatches.flush(1);
        int index = find(region);
        if (index < 0)
            hbAssertFailed(181, s_0982fca0);
        regions.remove(index, index);
        m_freeAreas.add(region->area());
        region->set(0, CScreenRect());
    }
}

void CGTexture::tryAllocate(CGTextureRegion *region, const CScreenSize &size)
{
    CScreenPoint position;
    if (m_freeAreas.allocate((const CGPixel &)size, (CGPixel &)position)) {
        region->set(this, CScreenRect(position, size));
        append(region);
    } else {
        region->set(0, CScreenRect());
    }
}

void CGTexture::allocate(CGTextureRegion *region, const CScreenSize &size)
{
    if (region->isAllocated())
        hbAssertFailed(150, s_0982fca0);
    tryAllocate(region, size);
    if (!region->isAllocated()) {
        reset();
        tryAllocate(region, size);
    }
}

CGTexture *CGTextureAllocator::findTexture()
{
    for (int i = 0; i < m_textures.m_count; i++) {
        CGTexture *texture = m_textures[i];
        if (texture->hasSpace())
            return texture;
    }
    return 0;
}

void CGTextureAllocator::allocate(CGTextureRegion *region, CGAGLQnx *graphics, const CScreenSize &size)
{
    CHBTrace trace(&traceAllocate);
    CGTexture *texture = findTexture();
    if (!texture) {
        graphics->setConfiguration(m_configuration);
        texture = new CGTexture(m_textureSize);
        graphics->activate();
        m_textures.insert(m_textures.m_count, 1, &texture);
    }
    texture->allocate(region, size);
}
