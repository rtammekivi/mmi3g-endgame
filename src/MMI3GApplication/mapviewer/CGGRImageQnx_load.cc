/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 memset=0x0804b7cc __get_errno_ptr=0x0804acc0 gf_context_create=0x0804a6a0 gf_context_disable_alpha=0x0804aa04 gf_context_disable_clipping=0x0804afec gf_context_free=0x0804c7fc gf_context_set_alpha=0x08049d8c gf_context_set_clipping=0x08049750 gf_context_set_fgcolor=0x08048f54 gf_context_set_rop=0x0804b804 gf_context_set_surface=0x0804c818 gf_dev_attach=0x08049cc8 gf_dev_detach=0x08049de0 gf_display_attach=0x0804ae80 gf_display_detach=0x0804adf4 gf_draw_begin=0x08049dc4 gf_draw_blit1=0x08049bb0 gf_draw_blit2=0x08048d94 gf_draw_end=0x0804ca10 gf_draw_polyline=0x0804b094 gf_draw_rect=0x08049a98 gf_surface_attach_by_sid=0x0804ae48 gf_surface_free=0x0804a390 gf_surface_get_info=0x08049d38 printf=0x08048fc4 pthread_mutex_lock=0x0804c770 pthread_mutex_unlock=0x0804bd28 _ZdaPv=0x0807e79c _ZN12CGGRImageOGL6renderEP8CGAGLQnxP12CGSurfaceQnxRK11CScreenRectRK12CScreenPointS9_RK14CGSurfaceColorif=0x08d0b254 _ZN18CGTextureAllocator8allocateEP15CGTextureRegionP8CGAGLQnxRK11CScreenSize=0x08d0d36c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZNK15CGTextureRegion11coordinatesERK12CScreenPointRK11CScreenSizePfS6_S6_S6_=0x08d0b470 _ZNK7CGImage6rotateERK11CScreenRectRK12CScreenPointP8CGVectorf=0x08d0f324 _ZN12CGGRImageQnx7releaseEv=0x08d100b8 _ZN12CGGRImageQnxC1EiiP13CGImageSourcei=0x08d0f7cc _ZNK12CGGRImageQnx8isLoadedEv=0x08d0f8ac _ZTV12CGGRImageQnx=0x09830108 _ZN7CGImageC2EiiP13CGImageSourcei=0x08d0f154 _ZN15CGSurfaceRegionC1Ev=0x08d113c8 _ZN12CGGRImageQnx11renderAlphaERK11CScreenRectRK12CScreenPointP8CGAGLQnxP12CGSurfaceQnxi=0x08d10110 _ZN12CGGRImageQnx4loadEP8CGAGLQnxP12CGSurfaceQnx=0x08d0f91c _ZN12CGGRImageQnx6renderEP8CGAGLQnxP12CGSurfaceQnxRK11CScreenRectRK12CScreenPointS9_RK14CGSurfaceColorif=0x08d1030c _ZN18CGSurfaceAllocator8allocateEP15CGSurfaceRegionP8CGAGLQnxRK11CScreenSizeii=0x08d11f30 gf_surface_attach=0x0804c71c gf_context_set_chroma=0x08048bf0 gf_context_disable_chroma=0x0804c5cc _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 */
#include "CGGRSurfaceAllocator.h"

extern "C" void *memset(void *data, int value, unsigned size);
extern "C" int gf_context_set_rop(gf_context_t context, int rop);
extern "C" void gf_context_set_chroma(gf_context_t context, const gf_chroma_t *chroma);
extern "C" void gf_context_disable_chroma(gf_context_t context);
int hasAlphaChannel(int type) __asm__("FUN_092592bc");

enum { GF_ROP_COPY = 0xcc, GF_ROP_OR = 0xee };
enum {
    GF_FORMAT_BYTE = 0x8,
    GF_FORMAT_BGR888 = 0x1018,
    GF_FORMAT_PKLE_RGB565 = 0x1110,
    GF_FORMAT_BGRA8888 = 0x1420,
    GF_FORMAT_PKLE_ARGB1555 = 0x1510
};
enum { AlphaFromMap = 0x80102, AlphaFromPixels = 0x10102 };
enum { Rgb565, Rgb565Alpha, Argb1555, Argb1555Alpha, Bgr888 = 5, AlphaOnly = 7, Bgra8888 = 12 };

extern const CHBTraceInfo traceRenderAlpha __asm__("d_09d0cb60");
extern const CHBTraceInfo traceRenderImage __asm__("d_09d0cb6c");
extern const CScreenPoint nullScreenPoint __asm__("d_09a6c514");
extern const CHBTraceInfo traceLoad __asm__("d_09d0cb78");
extern const char s_09830128[] __asm__("s_09830128");
extern const char s_09830170[] __asm__("d_09830170");
extern const char s_0983013c[] __asm__("s_0983013c");
extern const char s_0983014c[] __asm__("s_0983014c");
extern const char s_09830174[] __asm__("s_09830174");
extern const char s_09830180[] __asm__("s_09830180");
extern const char s_09830208[] __asm__("s_09830208");
extern const char s_09830244[] __asm__("s_09830244");
extern const char s_0983025c[] __asm__("s_0983025c");
extern const char s_098302d8[] __asm__("s_098302d8");
extern const char s_09830368[] __asm__("s_09830368");
extern const char s_098303e8[] __asm__("s_098303e8");
extern const char s_09830490[] __asm__("s_09830490");
extern const char s_0983055c[] __asm__("s_0983055c");

#define CHECK_IMAGE_GF(line, call, text)                                                                 \
    if (int error = call) {                                                                              \
        const char *name = gfErrorName(error);                                                           \
        CHBString message;                                                                               \
        message.format(s_09830208, s_09830128, line, name, text, *__get_errno_ptr());                    \
        trace.error(message.c_str());                                                                    \
        hbErrorLog(0, 1, message.c_str());                                                               \
        printf(s_09830170, message.c_str());                                                             \
    }

CGGRImageQnx::CGGRImageQnx(int width, int height, CGImageSource *source, int id) : CGImage(width, height, source, id)
{
    memset(&m_alpha, 0, sizeof(m_alpha));
    m_hasRegion = 1;
    m_hasAlphaRegion = 1;
    m_116 = 0;
}

int CGGRImageQnx::isLoaded() const
{
    CGMutexLock lock(&imageMutex);
    int isLoaded = 0;
    if ((!m_hasRegion || m_region.isAllocated()) && (!m_hasAlphaRegion || m_alphaRegion.isAllocated()))
        isLoaded = 1;
    return isLoaded;
}

void CGGRImageQnx::load(CGAGLQnx *graphics, CGSurfaceQnx *surface)
{
    CHBTrace trace(&traceLoad);
    CGMutexLock lock(&imageMutex);
    if (isLoaded())
        hbAssertFailed(67, s_09830128);
    if (((m_hasRegion && !m_region.isAllocated()) || (m_hasAlphaRegion && !m_alphaRegion.isAllocated())) && m_source) {
        int format = graphics->displayFormat();
        if (int isUnsupported = format != GF_FORMAT_PKLE_ARGB1555 && format != GF_FORMAT_BGRA8888
                && format != GF_FORMAT_PKLE_RGB565 && format != GF_FORMAT_BGR888)
            hbAssertFailed(78, s_09830128);
        int type = m_source->type(m_id);
        m_116 = hasAlphaChannel(type);
        int pixelBytes;
        int alphaBytes;
        int pixelType;
        if (type == AlphaOnly) {
            pixelType = AlphaOnly;
            pixelBytes = 0;
            alphaBytes = 1;
        } else {
            switch (format) {
            case GF_FORMAT_PKLE_ARGB1555:
                if (m_116) {
                    pixelType = Argb1555Alpha;
                    alphaBytes = 1;
                } else {
                    pixelType = Argb1555;
                    alphaBytes = 0;
                }
                pixelBytes = 2;
                break;
            case GF_FORMAT_BGRA8888:
                pixelType = Bgra8888;
                pixelBytes = 4;
                alphaBytes = 1;
                break;
            case GF_FORMAT_PKLE_RGB565:
                if (m_116) {
                    pixelType = Rgb565Alpha;
                    alphaBytes = 1;
                } else {
                    pixelType = Rgb565;
                    alphaBytes = 0;
                }
                pixelBytes = 2;
                break;
            default: {
                CHBString message;
                message.format(s_0983014c, s_09830128, 129, s_0983013c);
                hbErrorLog(0, 1, message.c_str());
                printf(s_09830170, message.c_str());
            }
                pixelType = Bgr888;
                alphaBytes = 0;
                pixelBytes = 4;
            }
        }
        unsigned char *pixels = 0;
        unsigned char *alpha = 0;
        int isOwned;
        m_source->data(m_id, m_width, m_height, pixelType, pixels, alpha, isOwned);
        if (alphaBytes != (alpha != 0))
            hbAssertFailed(142, s_09830128);
        int hasPixels = pixelBytes > 0;
        if (hasPixels != (pixelBytes != 0))
            hbAssertFailed(143, s_09830128);
        if (m_width && m_height) {
            CGMemTrackerScope scope(s_09830174);
            gf_surface_t source;
            m_hasRegion = pixels != 0;
            if (m_hasRegion && !m_region.isAllocated()) {
                CHECK_IMAGE_GF(158,
                               gf_surface_attach(&source, graphics->device(), m_width, m_height, m_width * pixelBytes,
                                                 format, 0, pixels, 0),
                               s_09830180)
                surfaceAllocator.allocate(&m_region, graphics, CScreenSize(m_width, m_height), format, 1);
                if (!m_region.isAllocated())
                    hbAssertFailed(162, s_09830128);
                gf_context_t context = surface->m_gfContext;
                CScreenPoint position = m_region.position();
                CHECK_IMAGE_GF(166, gf_draw_begin(context), s_09830244)
                CHECK_IMAGE_GF(167,
                               gf_draw_blit2(context, source, m_region.surface(), 0, 0, m_width - 1, m_height - 1,
                                             position.x(), position.y()),
                               s_0983025c)
                gf_draw_end(context);
                gf_surface_free(source);
            }
            m_hasAlphaRegion = alpha != 0;
            if (m_hasAlphaRegion && !m_alphaRegion.isAllocated()) {
                CHECK_IMAGE_GF(177,
                               gf_surface_attach(&source, graphics->device(), m_width, m_height, m_width * alphaBytes,
                                                 GF_FORMAT_BYTE, 0, alpha, 0),
                               s_098302d8)
                int flags = graphics->buffer() ? 8 : 64;
                surfaceAllocator.allocate(&m_alphaRegion, graphics, CScreenSize(m_width, m_height), GF_FORMAT_BYTE,
                                          flags);
                if (!m_alphaRegion.isAllocated())
                    hbAssertFailed(183, s_09830128);
                gf_context_t context = surface->m_gfContext;
                CScreenPoint position = m_alphaRegion.position();
                CHECK_IMAGE_GF(187, gf_draw_begin(context), s_09830244)
                CHECK_IMAGE_GF(188,
                               gf_draw_blit2(context, source, m_alphaRegion.surface(), 0, 0, m_width - 1,
                                             m_height - 1, position.x(), position.y()),
                               s_09830368)
                gf_draw_end(context);
                gf_surface_free(source);
            }
            if (m_116) {
                memset(&m_alpha, 0, sizeof(m_alpha));
                if (m_alphaRegion.surface()) {
                    m_alpha.mode = AlphaFromMap;
                    m_alpha.map = m_alphaRegion.surface();
                } else {
                    m_alpha.mode = AlphaFromPixels;
                }
            }
        }
        if (isOwned) {
            delete[] pixels;
            delete[] alpha;
        }
    }
}

void CGGRImageQnx::release()
{
    CGMutexLock lock(&imageMutex);
    surfaceAllocator.free(&m_region);
    surfaceAllocator.free(&m_alphaRegion);
}

void CGGRImageQnx::renderAlpha(const CScreenRect &area, const CScreenPoint &origin, CGAGLQnx *graphics,
                     CGSurfaceQnx *surface, int isCombined)
{
    CHBTrace trace(&traceRenderAlpha);
    CGMutexLock lock(&imageMutex);
    gf_context_t context = surface->m_gfAlphaContext;
    gf_surface_t target = surface->m_gfAlphaSurface;
    CHECK_IMAGE_GF(329, gf_draw_begin(context), s_09830244)
    if (isCombined)
        gf_context_set_rop(context, GF_ROP_OR);
    if (m_alphaRegion.surface()) {
        const CScreenPoint &offset = m_alphaRegion.position();
        CScreenPoint position(origin.x() + offset.x(), origin.y() + offset.y());
        CHECK_IMAGE_GF(337,
                       gf_draw_blit2(context, m_alphaRegion.surface(), target, position.x(), position.y(),
                                     position.x() + area.size().width() - 1,
                                     position.y() + area.size().height() - 1, area.x(), area.y()),
                       s_098303e8)
    }
    if (isCombined)
        gf_context_set_rop(context, GF_ROP_COPY);
    gf_draw_end(context);
}

void CGGRImageQnx::render(CGAGLQnx *graphics, CGSurfaceQnx *surface, const CScreenRect &area,
                          const CScreenPoint &origin, const CScreenPoint &centre, const CGSurfaceColor &color,
                          int isBlended, float rotation)
{
    CHBTrace trace(&traceRenderImage);
    CGMutexLock lock(&imageMutex);
    if (!m_region.isAllocated() && !m_alphaRegion.isAllocated())
        return;
    CScreenRect clipped = area.intersect(CScreenRect(nullScreenPoint, surface->size()));
    if (!clipped.size().width() || !clipped.size().height())
        return;
    CScreenPoint sourceOrigin = origin + clipped.origin() - area.origin();
    gf_context_t context = surface->m_gfContext;
    gf_surface_t target = surface->m_gfSurface;
    const gf_chroma_t &chroma = graphics->chroma();
    CHECK_IMAGE_GF(258, gf_draw_begin(context), s_09830244)
    int useAlpha = 0;
    if (m_116) {
        if (isBlended)
            useAlpha = 1;
    }
    if (m_alphaRegion.surface())
        setAlphaOrigin(sourceOrigin, m_alphaRegion.position());
    if (useAlpha)
        gf_context_set_alpha(context, &m_alpha);
    else if (chroma.mode)
        gf_context_set_chroma(context, &chroma);
    CScreenPoint offset;
    if (m_region.isAllocated()) {
        offset = sourceOrigin + m_region.position();
        CHECK_IMAGE_GF(285,
                       gf_draw_blit2(context, m_region.surface(), target, offset.x(), offset.y(),
                                     offset.x() + clipped.size().width() - 1,
                                     offset.y() + clipped.size().height() - 1, clipped.x(), clipped.y()),
                       s_09830490)
    } else {
        gf_context_set_fgcolor(context, color.value());
        CHECK_IMAGE_GF(291,
                       gf_draw_rect(context, clipped.x(), clipped.y(), clipped.right() - 1, clipped.bottom() - 1),
                       s_0983055c)
    }
    if (useAlpha)
        gf_context_disable_alpha(context);
    else if (chroma.mode)
        gf_context_disable_chroma(context);
    if (surface->m_hasAlphaChannel) {
        gf_context_set_rop(context, GF_ROP_OR);
        gf_context_set_fgcolor(context, 0xff000000);
        CHECK_IMAGE_GF(310,
                       gf_draw_rect(context, clipped.x(), clipped.y(), clipped.right() - 1, clipped.bottom() - 1),
                       s_0983055c)
        gf_context_set_rop(context, GF_ROP_COPY);
    }
    gf_draw_end(context);
    if (surface->m_gfAlphaSurface && m_116)
        renderAlpha(clipped, sourceOrigin, graphics, surface, isBlended);
}
