/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/browser */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZdlPv=0x0807e414 _Znwj=0x0807e738 _Znaj=0x0807e760 _ZdaPv=0x0807e79c printf=0x08048fc4 fprintf=0x0804a7f0 _ZN16CGMapLayerWindowC1EiiiRK12CSGMapExtent=0x08d5d1d4 _ZN16CGMapLayerWindowD1Ev=0x08d5d0c8 _ZN12CSGMapWindowC1EiijRK12CSGMapExtentS2_=0x080d2cf4 _ZN22CGMapWindowManagerStubC2Ev=0x08d5a744 _ZN22CGMapWindowManagerStubD2Ev=0x08d5a770 _ZN9CHBObjectC2Ev=0x08075388 _ZN9CHBObjectD2Ev=0x080753b4 _ZN19CGMapLayerWindowMapC1Ei=0x08d5c0cc _ZN19CGMapLayerWindowMapD1Ev=0x08d5be68 _ZTV21CGMapLayerManagerImpl=0x0983add8 _ZN21CGMapLayerManagerImplC1EP8CHBProxyi=0x08d5c0e4 _ZN21CGMapLayerManagerImplD0Ev=0x08d5be8c _ZN21CGMapLayerManagerImplD1Ev=0x08d5bf40 _ZN21CGMapLayerManagerImplD2Ev=0x08d5bfe4 */
#include "CGMapLayerManagerImpl.h"
#include "CGMapLayerManagerReport.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceCtor __asm__("d_09d0f450");
extern const CHBTraceInfo traceNewWindow __asm__("d_09d0f444");
extern const CHBTraceInfo traceDeleteWindow __asm__("d_09d0f438");
extern const CHBTraceInfo traceSetViewport __asm__("d_09d0f42c");
extern const CHBTraceInfo traceUpdate __asm__("d_09d0f420");
extern const CHBTraceInfo traceCommitUpdate __asm__("d_09d0f414");
extern const CHBTraceInfo traceSetVisible __asm__("d_09d0f408");
extern const char s_ctor[] __asm__("s_0983b3e8");
extern const char s_getWindow[] __asm__("s_0983b418");
extern const char s_newWindow[] __asm__("s_0983b640");
extern const char s_newWindowDone[] __asm__("s_0983b688");
extern const char s_deleteWindow[] __asm__("s_0983b6b8");
extern const char s_deleteWindowDone[] __asm__("s_0983b6e8");
extern const char s_setViewport[] __asm__("s_0983b55c");
extern const char s_noWindow[] __asm__("s_0983b58c");
extern const char s_resizeWhileUpdating[] __asm__("s_0983b5cc");
extern const char s_setDestinationViewportFailed[] __asm__("s_0983b3c4");
extern const char s_setViewportDone[] __asm__("s_0983b610");
extern const char s_update[] __asm__("s_0983b504");
extern const char s_getVfbFailed[] __asm__("s_0983aea8");
extern const char s_updateDone[] __asm__("s_0983b530");
extern const char s_commitUpdate[] __asm__("s_0983b4a4");
extern const char s_updateVfbFailed[] __asm__("s_0983afe0");
extern const char s_commitUpdateDone[] __asm__("s_0983b4d4");
extern const char s_setVisible[] __asm__("s_0983b444");
extern const char s_setVisibleDone[] __asm__("s_0983b474");

struct tLmgrSurfaceData {
    int sid;
    int display;
    int priority;
};

int lmgrGetVfb(int displayable, tLmgrSurfaceData *data) __asm__("FUN_08513578");
int lmgrUpdateVfb(int displayable) __asm__("FUN_085135f0");
int lmgrSetDestinationViewport(int displayable, int x, int y, int width, int height, int display) __asm__("FUN_08513750");

CGMapLayerManagerImpl::CGMapLayerManagerImpl(CHBProxy *, int isLayerManagerUsed)
    : m_windows(0), m_nextWindow(1), m_isLayerManagerUsed(isLayerManagerUsed), m_isUnregisteredWhenHidden(0),
      m_displaySize(0, 0)
{
    CHBTrace trace(&traceCtor);
    trace.info(s_ctor);
    initialize();
}

CGMapLayerManagerImpl::~CGMapLayerManagerImpl()
{
    const int count = m_windows.count();
    for (int i = 0; i < count; i++)
        delete m_windows.at(i);
    disconnect();
}

void CGMapLayerManagerImpl::requestNewWindow(const int &displayable, const int &isTransparent, const CSGMapExtent &fixedSize)
{
    CHBTrace trace(&traceNewWindow);
    int id = m_nextWindow++;
    trace.info(s_newWindow, id, displayable, isTransparent);
    CGMapLayerWindow *window = new CGMapLayerWindow(id, displayable, isTransparent, fixedSize);
    m_windows.insert(id, window);
    responseNewWindow(window->id());
    trace.info(s_newWindowDone);
}

void CGMapLayerManagerImpl::requestDeleteWindow(const CSGMapWindowId &id)
{
    CHBTrace trace(&traceDeleteWindow);
    trace.info(s_deleteWindow, id.value());
    CGMapLayerWindow *window = getWindow(id);
    if (window) {
        if (window->isVisible())
            unregisterDisplayable(window);
        int index = m_windows.find(id.value());
        m_windows.remove(index, index);
        delete window;
    }
    trace.info(s_deleteWindowDone);
}

CGMapLayerWindow *CGMapLayerManagerImpl::getWindow(const CSGMapWindowId &id)
{
    int index = m_windows.find(id.value());
    if (index < 0) {
        printf(s_getWindow, id.value());
        hbAssertFailed(194, s_file);
    }
    CGMapLayerWindow *window = m_windows.at(index);
    HB_ASSERT(window->id() == id, 196);
    return window;
}

void CGMapLayerManagerImpl::requestSetViewport(const CSGMapWindowId &id, const CGMapLayerArea &area)
{
    CHBTrace trace(&traceSetViewport);
    trace.info(s_setViewport, id.value());
    if (!id.value())
        printf(s_noWindow);
    CGMapLayerWindow *window = getWindow(id);
    if (!window) {
        hbAssertFailed(174, s_file);
    } else if (window->displayable() >= 0) {
        int isResized = !(area.m_size == window->area().m_size);
        window->setArea(area);
        if (window->isUpdating()) {
            CHBString message;
            message.format(s_resizeWhileUpdating, window->displayable());
            trace.error(message.c_str());
            hbAssertFailed(186, s_file);
        }
        if (isResized) {
            if (window->isRegistered())
                changeSize(window);
            else if (!m_isUnregisteredWhenHidden)
                registerDisplayable(window);
        }
        if (m_isLayerManagerUsed) {
            const CSGMapExtent &position = window->area().m_position;
            if ((area.m_position.getWidth() != position.getWidth() || area.m_position.getHeight() != position.getHeight())
                && lmgrSetDestinationViewport(window->displayable(), area.m_position.getWidth(), area.m_position.getHeight(),
                                           area.m_size.getWidth(), area.m_size.getHeight(), 0))
                REPORT_FAILURE(212, s_setDestinationViewportFailed)
        }
    }
    trace.info(s_setViewportDone);
}

void CGMapLayerManagerImpl::requestUpdate(const CSGMapWindowId &id)
{
    CHBTrace trace(&traceUpdate);
    trace.info(s_update, id.value());
    CGMapLayerWindow *window = getWindow(id);
    if (!window) {
        hbAssertFailed(229, s_file);
    } else if (window->displayable() >= 0) {
        HB_ASSERT(!window->isUpdating(), 233);
        if (!window->isRegistered())
            registerDisplayable(window);
        window->setUpdating(1);
        tLmgrSurfaceData data;
        if (lmgrGetVfb(window->displayable(), &data)) {
            REPORT_FAILURE(247, s_getVfbFailed)
            data.sid = -1;
            data.priority = 0;
        }
        const CSGMapExtent &areaSize = window->area().m_size;
        const CSGMapExtent &size = window->size();
        CSGMapWindow mapWindow(data.sid, data.display, 1, areaSize, size);
        mapWindow.setPriority(data.priority);
        responseUpdate(window->id(), mapWindow);
    } else {
        createToken();
    }
    trace.info(s_updateDone);
}

void CGMapLayerManagerImpl::requestCommitUpdate(const CSGMapWindowId &id)
{
    CHBTrace trace(&traceCommitUpdate);
    trace.info(s_commitUpdate, id.value());
    CGMapLayerWindow *window = getWindow(id);
    if (!window) {
        hbAssertFailed(272, s_file);
    } else {
        int isUpdated = lmgrUpdateVfb(window->displayable()) == 0;
        HB_ASSERT(window->isUpdating(), 278);
        window->setUpdating(0);
        if (!isUpdated)
            REPORT_FAILURE(282, s_updateVfbFailed)
    }
    trace.info(s_commitUpdateDone);
}

void CGMapLayerManagerImpl::requestSetVisible(const CSGMapWindowId &id, const int &isVisible)
{
    CHBTrace trace(&traceSetVisible);
    trace.info(s_setVisible, id.value());
    CGMapLayerWindow *window = getWindow(id);
    if (!window) {
        hbAssertFailed(296, s_file);
    } else {
        HB_ASSERT(!window->isUpdating(), 298);
        if (window->isVisible() != isVisible) {
            window->setVisible(isVisible);
            if (!isVisible) {
                if (m_isUnregisteredWhenHidden)
                    unregisterDisplayable(window);
                else if (m_isClearedWhenHidden)
                    clear(window);
            }
            if (m_isLayerManagerUsed)
                showDisplayables();
        }
        responseSetVisible(window->id());
    }
    trace.info(s_setVisibleDone);
}
