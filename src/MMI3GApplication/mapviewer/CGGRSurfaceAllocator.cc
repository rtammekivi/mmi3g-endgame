/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 __get_errno_ptr=0x0804acc0 gf_context_create=0x0804a6a0 gf_context_set_fgcolor=0x08048f54 gf_context_set_surface=0x0804c818 gf_draw_begin=0x08049dc4 gf_draw_end=0x0804ca10 gf_draw_rect=0x08049a98 printf=0x08048fc4 _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 _ZN11CScreenRectC1Ev=0x080bbd60 _ZN13CG3DRectangleC1Eiiii=0x08d0b664 _ZN13CG3DRectangleC1ERK11CScreenRect=0x08d0b6cc _ZN13CG3DRectangleC1Ev=0x08d0b728 _ZN15CGSharedSurface11tryAllocateEP15CGSurfaceRegionRK11CScreenSize=0x08d11e1c _ZN15CGSharedSurface4freeEP15CGSurfaceRegion=0x08d11960 _ZN15CGSharedSurface5resetEv=0x08d118c8 _ZN15CGSharedSurfaceC1EP7_gf_deviii=0x08d11a84 _ZN16CG3DRectangleSet3addERK13CG3DRectangle=0x08d0cb90 _ZN16CG3DRectangleSet8allocateERK7CGPixelRS0_=0x08d0d1f4 _ZN16CG3DRectangleSetC1Ev=0x08d0b770 _ZN18CGSurfaceAllocator11findSurfaceEii=0x08d114b8 _ZN18CGSurfaceAllocator8allocateEP15CGSurfaceRegionP8CGAGLQnxRK11CScreenSizeii=0x08d11f30 _ZN7CHBListI13CG3DRectangleE5clearEv=0x08d0c2a0 _ZN7CHBListI13CG3DRectangleE6resizeEiRKS0_=0x08d0c218 _ZN7CHBListIP15CGSurfaceRegionEC1Ev=0x08d1133c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 */
#include "CGGRSurfaceAllocator.h"

namespace NG3D {
int gf_surface_create(gf_surface_t *surface, gf_dev_t device, int width, int height, int format, void *buffer,
                      int flags) __asm__("FUN_09259ad8");
}

extern const char s_098307a8[] __asm__("s_098307a8");
extern const char s_09830810[] __asm__("d_09830810");
extern const char s_09830814[] __asm__("s_09830814");
extern const char s_0983085c[] __asm__("s_0983085c");
extern const char s_09830898[] __asm__("s_09830898");
extern const char s_098308a4[] __asm__("s_098308a4");
extern const char s_098308bc[] __asm__("s_098308bc");
extern const char s_098308e4[] __asm__("s_098308e4");
extern const char s_098308f8[] __asm__("s_098308f8");
extern const char s_09830920[] __asm__("s_09830920");
extern const CHBTraceInfo traceSharedSurface __asm__("d_09d0cbb4");

#define CHECK_SURFACE_GF(line, call, text)                                                               \
    if (int error = call) {                                                                              \
        const char *name = gfErrorName(error);                                                           \
        CHBString message;                                                                               \
        message.format(s_0983085c, s_098307a8, line, name, text, *__get_errno_ptr());                    \
        trace.error(message.c_str());                                                                    \
        hbErrorLog(0, 1, message.c_str());                                                               \
        printf(s_09830810, message.c_str());                                                             \
    }

CGSharedSurface::CGSharedSurface(gf_dev_t device, int format, int flags, int size)
    : m_size(size), m_format(format), m_flags(flags), m_device(device)
{
    CHBTrace trace(&traceSharedSurface);
    CHECK_SURFACE_GF(103, NG3D::gf_surface_create(&m_surface, device, m_size, m_size, m_format, 0, m_flags),
                     s_09830814)
    CGMemTrackerScope scope(s_09830898);
    memTracker.addContext(0, format & 63);
    memTracker.addSurface(m_surface, m_size, m_size);
    gf_context_t context;
    CHECK_SURFACE_GF(112, gf_context_create(&context), s_098308a4)
    CHECK_SURFACE_GF(113, gf_context_set_surface(context, m_surface), s_098308bc)
    CHECK_SURFACE_GF(114, gf_draw_begin(context), s_098308e4)
    CHECK_SURFACE_GF(115, gf_context_set_fgcolor(context, 0xffff0000), s_098308f8)
    CHECK_SURFACE_GF(116, gf_draw_rect(context, 0, 0, size - 1, size - 1), s_09830920)
    gf_draw_end(context);
    m_freeAreas.add(CG3DRectangle(0, 0, size, size));
}

void CGSharedSurface::reset()
{
    for (int i = 0; i < m_regions.m_count; i++)
        m_regions[i]->set(0, CScreenRect());
    m_regions.resize(0, 0);
    m_freeAreas.clear();
    m_freeAreas.add(CG3DRectangle(0, 0, m_size, m_size));
}

void CGSharedSurface::free(CGSurfaceRegion *const region)
{
    if (region->isAllocated()) {
        CGSurfaceRegionList &regions = m_regions;
        int index = find(region);
        if (index < 0)
            hbAssertFailed(163, s_098307a8);
        regions.remove(index, index);
        m_freeAreas.add(region->area());
        region->set(0, CScreenRect());
    }
}

void CGSharedSurface::tryAllocate(CGSurfaceRegion *region, const CScreenSize &size)
{
    CScreenPoint position;
    if (m_freeAreas.allocate((const CGPixel &)size, (CGPixel &)position)) {
        region->set(this, CScreenRect(position, size));
        append(region);
    } else {
        region->set(0, CScreenRect());
    }
}

CGSharedSurface *CGSurfaceAllocator::findSurface(int format, int flags)
{
    for (int i = 0; i < m_surfaces.m_count; i++) {
        CGSharedSurface *surface = m_surfaces[i];
        if (surface->accepts(format, flags))
            return surface;
    }
    return 0;
}

void CGSurfaceAllocator::allocate(CGSurfaceRegion *region, CGAGLQnx *graphics, const CScreenSize &size, int format,
                                  int flags)
{
    CGSharedSurface *surface = findSurface(format, flags);
    if (!surface) {
        graphics->setConfiguration(m_configuration);
        surface = new CGSharedSurface(graphics->device(), format, flags, m_surfaceSize);
        graphics->activate();
        m_surfaces.insert(m_surfaces.m_count, 1, &surface);
    }
    surface->allocate(region, size);
}
