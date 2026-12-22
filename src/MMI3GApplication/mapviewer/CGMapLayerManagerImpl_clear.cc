/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/browser */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 gf_context_create=0x0804a6a0 gf_surface_attach_by_sid=0x0804ae48 gf_context_set_surface=0x0804c818 gf_context_set_fgcolor=0x08048f54 gf_draw_begin=0x08049dc4 gf_draw_rect=0x08049a98 gf_draw_end=0x0804ca10 gf_surface_free=0x0804a390 gf_context_free=0x0804c7fc __get_errno_ptr=0x0804acc0 printf=0x08048fc4 */
#include "CGMapLayerManagerImpl.h"
#include "CGMapLayerManagerReport.h"
#include "CHBTrace.h"

#define REPORT_GF_FAILURE(line, result, text) \
    { \
        int error = result; \
        if (error) { \
            const char *errorText = gfErrorText(error); \
            CHBString message; \
            message.format(s_returnedByCall, s_file, line, errorText, text, *__get_errno_ptr()); \
            trace.error(message.c_str()); \
            hbSyslog(0, 1, message.c_str()); \
            printf(s_line, message.c_str()); \
        } \
    }

struct tLmgrSurfaceData {
    int sid;
    int display;
    int priority;
};

extern "C" int *__get_errno_ptr();
const char *gfErrorText(int error) __asm__("FUN_09259818");
int lmgrGetVfb(int displayable, tLmgrSurfaceData *data) __asm__("FUN_08513578");
int lmgrUpdateVfb(int displayable) __asm__("FUN_085135f0");

extern const CHBTraceInfo traceClear __asm__("d_09d0f3f0");
extern const char s_getVfbFailed[] __asm__("s_0983aea8");
extern const char s_contextCreate[] __asm__("s_0983aebc");
extern const char s_returnedByCall[] __asm__("s_0983aedc");
extern const char s_surfaceAttach[] __asm__("s_0983af18");
extern const char s_setSurface[] __asm__("s_0983af54");
extern const char s_drawBegin[] __asm__("s_0983af80");
extern const char s_drawRect[] __asm__("s_0983af9c");
extern const char s_updateVfbFailed[] __asm__("s_0983afe0");

enum { COLOR_BLACK = 0xff000000 };

void CGMapLayerManagerImpl::clear(CGMapLayerWindow *window)
{
    CHBTrace trace(&traceClear);
    if (window) {
        tLmgrSurfaceData surfaceData;
        if (lmgrGetVfb(window->displayable(), &surfaceData)) {
            REPORT_FAILURE(342, s_getVfbFailed)
            return;
        }
        gf_context_t gfContext;
        gf_surface_t gfSurface;
        REPORT_GF_FAILURE(348, gf_context_create(&gfContext), s_contextCreate)
        REPORT_GF_FAILURE(349, gf_surface_attach_by_sid(&gfSurface, m_gfDevice, surfaceData.sid), s_surfaceAttach)
        REPORT_GF_FAILURE(350, gf_context_set_surface(gfContext, gfSurface), s_setSurface)
        gf_context_set_fgcolor(gfContext, COLOR_BLACK);
        REPORT_GF_FAILURE(352, gf_draw_begin(gfContext), s_drawBegin)
        const CSGMapExtent &size = window->area().m_size;
        REPORT_GF_FAILURE(354, gf_draw_rect(gfContext, 0, 0, size.getWidth() - 1, size.getHeight() - 1), s_drawRect)
        gf_draw_end(gfContext);
        gf_surface_free(gfSurface);
        gf_context_free(gfContext);
        if (lmgrUpdateVfb(window->displayable()))
            REPORT_FAILURE(362, s_updateVfbFailed)
    }
}
