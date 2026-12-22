/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/browser */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZdlPv=0x0807e414 _Znwj=0x0807e738 _Znaj=0x0807e760 _ZdaPv=0x0807e79c printf=0x08048fc4 fprintf=0x0804a7f0 _ZN13CGSurfacePairC1Ev=0x08d06758 */
#include "CGMapLayerManagerImpl.h"
#include "CGMapLayerManagerReport.h"
#include "CHBTrace.h"

struct FILE;
struct CGSurfacePair {
    CGSurfacePair();

    int m_first;
    int m_second;
};

extern "C" int fprintf(FILE *file, const char *format, ...);
extern FILE errorFile __asm__("d_09a61720");

int runCommand(const char *command) __asm__("FUN_08049bcc");
void hbSleep(int milliseconds) __asm__("FUN_08080784");
int lmgrComponentConnect() __asm__("FUN_08513330");
int lmgrHMIConnect() __asm__("FUN_08513358");
int lmgrRegisterDisplayable(int displayable, int width, int height, int format) __asm__("FUN_08513380");
int lmgrShowDisplayables(const int *displayables, int count, int display) __asm__("FUN_085133f8");
int lmgrUnregisterDisplayable(int displayable) __asm__("FUN_085134c4");
int lmgrResizeDisplayable(int displayable, int width, int height) __asm__("FUN_08513514");
int lmgrSetDestinationViewport(int displayable, int x, int y, int width, int height, int display) __asm__("FUN_08513750");
int lmgrSetSourceViewport(int displayable, int x, int y, int width, int height) __asm__("FUN_085137c4");
void attachGraphics(gf_dev_t *device, int *a, int *b, int *c, CGSurfacePair *surfaces, gf_display_info_t *info, int *display) __asm__("FUN_08d0a0b4");

extern const CHBTraceInfo traceConnect __asm__("d_09d0f3fc");
extern const CHBTraceInfo traceUnregister __asm__("d_09d0f3e4");
extern const CHBTraceInfo traceChangeSize __asm__("d_09d0f3d8");
extern const char s_unregisterFailed[] __asm__("s_0983ae40");
extern const char s_slay[] __asm__("s_0983b070");
extern const char s_start[] __asm__("s_0983b084");
extern const char s_waiting[] __asm__("s_0983b0b0");
extern const char s_waitfor[] __asm__("s_0983b0d8");
extern const char s_tryingAgain[] __asm__("s_0983b0f0");
extern const char s_text[] __asm__("s_0983b138");
extern const char s_help[] __asm__("s_0983b13c");
extern const char s_componentConnectFailed[] __asm__("s_0983b290");
extern const char s_hmiConnectFailed[] __asm__("s_0983b2c4");
extern const char s_resizing[] __asm__("s_0983b2f4");
extern const char s_resizeFailed[] __asm__("s_0983b32c");
extern const char s_changingViewport[] __asm__("s_0983b34c");
extern const char s_setSourceViewportFailed[] __asm__("s_0983b384");
extern const char s_registerFailed[] __asm__("s_0983b3a4");
extern const char s_setDestinationViewportFailed[] __asm__("s_0983b3c4");

enum { FORMAT_OPAQUE = 4, FORMAT_TRANSPARENT = 6, CONNECT_ATTEMPTS = 40 };

void CGMapLayerManagerImpl::unregisterDisplayable(CGMapLayerWindow *window)
{
    CHBTrace trace(&traceUnregister);
    if (window) {
        int displayable = window->displayable();
        if (displayable >= 0) {
            if (lmgrUnregisterDisplayable(displayable))
                REPORT_FAILURE(140, s_unregisterFailed)
            window->setRegistered(0);
        }
    }
}

static inline int waitForConnection()
{
    int attempt = 0;
    do {
        if (!lmgrComponentConnect())
            return 1;
        hbSleep(200);
        attempt++;
        printf(s_tryingAgain);
    } while (attempt < CONNECT_ATTEMPTS);
    return 0;
}

void CGMapLayerManagerImpl::connect()
{
    CHBTrace trace(&traceConnect);
    if (m_isLayerManagerUsed) {
        runCommand(s_slay);
        runCommand(s_start);
        printf(s_waiting);
        runCommand(s_waitfor);
    }
    if (!waitForConnection()) {
        fprintf(&errorFile, s_text, s_help);
        hbSleep(100);
        REPORT_FAILURE(460, s_componentConnectFailed)
    }
    if (lmgrHMIConnect())
        REPORT_FAILURE(466, s_hmiConnectFailed)
}

void CGMapLayerManagerImpl::initialize()
{
    int a;
    int b;
    int c;
    CGSurfacePair surfaces;
    gf_display_info_t info;
    attachGraphics(&m_gfDevice, &a, &b, &c, &surfaces, &info, &m_display);
    m_displaySize.setWidth(info.xres);
    m_displaySize.setHeight(info.yres);
    connect();
}

void CGMapLayerManagerImpl::changeSize(CGMapLayerWindow *window)
{
    CHBTrace trace(&traceChangeSize);
    if (!window) {
        hbAssertFailed(515, s_file);
    } else {
        const CSGMapExtent &size = window->area().m_size;
        if (window->fixedSize() == invalidExtent) {
            trace.info(s_resizing, size.getWidth(), size.getHeight());
            if (lmgrResizeDisplayable(window->displayable(), size.getWidth(), size.getHeight()))
                REPORT_FAILURE(527, s_resizeFailed)
        } else {
            HB_ASSERT(size.getWidth() <= window->fixedSize().getWidth() && size.getHeight() <= window->fixedSize().getHeight(), 533);
            trace.info(s_changingViewport, size.getWidth(), size.getHeight());
            if (lmgrSetSourceViewport(window->displayable(), 0, 0, size.getWidth(), size.getHeight()))
                REPORT_FAILURE(540, s_setSourceViewportFailed)
        }
    }
}

void CGMapLayerManagerImpl::registerDisplayable(CGMapLayerWindow *window)
{
    if (!window)
        return;
    int displayable = window->displayable();
    if (displayable < 0)
        return;
    int format = FORMAT_OPAQUE;
    if (window->isTransparent())
        format = FORMAT_TRANSPARENT;
    const CGMapLayerArea &area = window->area();
    HB_ASSERT(area.m_size.getWidth() && area.m_size.getHeight(), 107);
    const CSGMapExtent &size = window->size();
    if (lmgrRegisterDisplayable(displayable, size.getWidth(), size.getHeight(), format))
        REPORT_FAILURE(113, s_registerFailed)
    if (m_isLayerManagerUsed) {
        if (lmgrSetDestinationViewport(window->displayable(), area.m_position.getWidth(), area.m_position.getHeight(),
                                       area.m_size.getWidth(), area.m_size.getHeight(), 0))
            REPORT_FAILURE(121, s_setDestinationViewportFailed)
    }
    window->setRegistered(1);
}

void CGMapLayerManagerImpl::showDisplayables()
{
    int count = m_windows.count();
    int visible = 0;
    int *displayables = new int[count];
    for (int i = count - 1; i >= 0; i--) {
        CGMapLayerWindow *window = m_windows.entry(i).m_window;
        if (window->isVisible() && window->displayable() >= 0)
            displayables[visible++] = window->displayable();
    }
    lmgrShowDisplayables(displayables, visible, 0);
    delete[] displayables;
}
