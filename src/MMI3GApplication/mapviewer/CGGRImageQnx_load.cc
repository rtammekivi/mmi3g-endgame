/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 memset=0x0804b7cc __get_errno_ptr=0x0804acc0 gf_context_create=0x0804a6a0 gf_context_disable_alpha=0x0804aa04 gf_context_disable_clipping=0x0804afec gf_context_free=0x0804c7fc gf_context_set_alpha=0x08049d8c gf_context_set_clipping=0x08049750 gf_context_set_fgcolor=0x08048f54 gf_context_set_rop=0x0804b804 gf_context_set_surface=0x0804c818 gf_dev_attach=0x08049cc8 gf_dev_detach=0x08049de0 gf_display_attach=0x0804ae80 gf_display_detach=0x0804adf4 gf_draw_begin=0x08049dc4 gf_draw_blit1=0x08049bb0 gf_draw_blit2=0x08048d94 gf_draw_end=0x0804ca10 gf_draw_polyline=0x0804b094 gf_draw_rect=0x08049a98 gf_surface_attach_by_sid=0x0804ae48 gf_surface_free=0x0804a390 gf_surface_get_info=0x08049d38 printf=0x08048fc4 pthread_mutex_lock=0x0804c770 pthread_mutex_unlock=0x0804bd28 _ZdaPv=0x0807e79c _ZN12CGGRImageOGL4loadEP8CGAGLQnx=0x08d0b06c _ZN12CGGRImageOGL6renderEP8CGAGLQnxP12CGSurfaceQnxRK11CScreenRectRK12CScreenPointS9_RK14CGSurfaceColorif=0x08d0b254 _ZN18CGTextureAllocator8allocateEP15CGTextureRegionP8CGAGLQnxRK11CScreenSize=0x08d0d36c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZNK15CGTextureRegion11coordinatesERK12CScreenPointRK11CScreenSizePfS6_S6_S6_=0x08d0b470 _ZNK7CGImage6rotateERK11CScreenRectRK12CScreenPointP8CGVectorf=0x08d0f324 _ZN12CGGRImageQnx7releaseEv=0x08d100b8 _ZN12CGGRImageQnxC1EiiP13CGImageSourcei=0x08d0f7cc _ZNK12CGGRImageQnx8isLoadedEv=0x08d0f8ac _ZTV12CGGRImageQnx=0x09830108 _ZN7CGImageC2EiiP13CGImageSourcei=0x08d0f154 _ZN15CGSurfaceRegionC1Ev=0x08d113c8 _ZN12CGGRImageQnx11renderAlphaERK11CScreenRectRK12CScreenPointP8CGAGLQnxP12CGSurfaceQnxi=0x08d10110 */
#include "CGAGLQnx.h"

extern "C" void *memset(void *data, int value, unsigned size);
extern "C" int gf_context_set_rop(gf_context_t context, int rop);

enum { GF_ROP_COPY = 0xcc, GF_ROP_OR = 0xee };

class CGSurfaceAllocator {
public:
    void free(CGSurfaceRegion *region) __asm__("FUN_08d11a10");
};

extern CGSurfaceAllocator surfaceAllocator __asm__("d_09d0cb10");
extern const CHBTraceInfo traceRenderAlpha __asm__("d_09d0cb60");
extern const char s_09830128[] __asm__("s_09830128");
extern const char s_09830170[] __asm__("d_09830170");
extern const char s_09830208[] __asm__("s_09830208");
extern const char s_09830244[] __asm__("s_09830244");
extern const char s_098303e8[] __asm__("s_098303e8");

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
