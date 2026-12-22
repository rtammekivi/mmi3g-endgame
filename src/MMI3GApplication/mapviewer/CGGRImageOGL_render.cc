/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Iout/var/01 -Iout/var/00 -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: __fpscr_values=0x09a61230 glBindTexture=0x0804c1a4 glFinish=0x080498d8 glTexSubImage2D=0x0804bb84 _ZdaPv=0x0807e79c _ZN12CGGRImageOGL4loadEP8CGAGLQnx=0x08d0b06c _ZN12CGGRImageOGL6renderEP8CGAGLQnxP12CGSurfaceQnxRK11CScreenRectRK12CScreenPointS9_RK14CGSurfaceColorif=0x08d0b254 _ZN18CGTextureAllocator8allocateEP15CGTextureRegionP8CGAGLQnxRK11CScreenSize=0x08d0d36c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZNK15CGTextureRegion11coordinatesERK12CScreenPointRK11CScreenSizePfS6_S6_S6_=0x08d0b470 _ZNK7CGImage6rotateERK11CScreenRectRK12CScreenPointP8CGVectorf=0x08d0f324 _ZN15CGBatchRenderer3addEPK8CGVectorRK20CGTextureCoordinatesji=0x08d11070 _ZN7CGImageC2EiiP13CGImageSourcei=0x08d0f154 _ZTV12CGGRImageOGL=0x0982fc1c _ZN12CGGRImageOGLC1EiiP13CGImageSourcei=0x08d0afb0 _ZN15CGTextureRegionC1Ev=0x08d0b5ec */
#include "CGGRTextureAllocator.h"

enum { GL_TEXTURE_2D = 0xde1, GL_UNSIGNED_BYTE = 0x1401, GL_RGBA = 0x1908 };
enum { AlphaFormat = 7 };

extern "C" {
void glBindTexture(int target, unsigned texture);
void glFinish();
void glTexSubImage2D(int target, int level, int x, int y, int width, int height, int format, int type,
                     const void *pixels);
}

extern const char s_0982fc3c[] __asm__("s_0982fc3c");
extern const char s_0982fc50[] __asm__("s_0982fc50");
extern const CHBTraceInfo traceLoad __asm__("d_09d0ca6c");

CGGRImageOGL::CGGRImageOGL(int width, int height, CGImageSource *source, int id)
    : CGImage(width, height, source, id), m_isMask(0)
{
}

void CGGRImageOGL::load(CGAGLQnx *graphics)
{
    CHBTrace trace(&traceLoad);
    if (isLoaded())
        hbAssertFailed(51, s_0982fc3c);
    if (m_region.isAllocated() != 1 && m_source) {
        unsigned char *pixels = 0;
        unsigned char *alpha = 0;
        int isOwned;
        m_source->data(m_id, m_width, m_height, 8, pixels, alpha, isOwned);
        m_isMask = m_source->type(m_id) == AlphaFormat;
        CGMemTrackerScope scope(s_0982fc50);
        if (pixels) {
            if (!m_region.isAllocated()) {
                textureAllocator.allocate(&m_region, graphics, CScreenSize(m_width, m_height));
                if (!m_region.isAllocated())
                    hbAssertFailed(72, s_0982fc3c);
                CScreenPoint position = m_region.position();
                glBindTexture(GL_TEXTURE_2D, m_region.texture()->name());
                if (graphics->clientVersion() == 2)
                    glFinish();
                glTexSubImage2D(GL_TEXTURE_2D, 0, position.x(), position.y(), m_width, m_height, GL_RGBA,
                                GL_UNSIGNED_BYTE, pixels);
            }
            if (isOwned) {
                delete[] pixels;
                delete[] alpha;
            }
        }
    }
}

void CGGRImageOGL::render(CGAGLQnx *graphics, CGSurfaceQnx *surface, const CScreenRect &area,
                          const CScreenPoint &origin, const CScreenPoint &centre, const CGSurfaceColor &color,
                          int isBlended, float rotation)
{
    CGTexture *texture = m_region.texture();
    if (!texture) {
        hbAssertFailed(115, s_0982fc3c);
    } else {
    CGVector corners[4];
    CGTextureCoordinates coordinates;
    rotate(area, centre, corners, rotation);
    m_region.coordinates(origin, area.size(), &coordinates.m_left, &coordinates.m_right, &coordinates.m_top,
                         &coordinates.m_bottom);
    coordinates.m_texture = texture->name();
    unsigned value = 0xffffffff;
    if (m_isMask)
        value = ((color.value() & 0xff0000) >> 16) | (color.value() & 0xff00) | (color.value() & 255) << 16 | 0xff000000;
    batchRenderer.add(corners, coordinates, value, rotation != 0);
    }
}

void CGTextureRegion::coordinates(const CScreenPoint &origin, const CScreenSize &size, float *left, float *right,
                                  float *top, float *bottom) const
{
    if (!m_texture)
        return;
    float textureSize = m_texture->size();
    *left = (m_position.x() + origin.x()) / textureSize;
    *top = (m_position.y() + origin.y()) / textureSize;
    *right = (m_position.x() + origin.x() + size.width()) / textureSize;
    *bottom = (m_position.y() + origin.y() + size.height()) / textureSize;
}
