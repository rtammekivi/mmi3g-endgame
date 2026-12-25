/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 _ZTV15CGMapJVRenderer=0x093e0c8c _ZN15CGMapJVRendererD1Ev=0x080bc0a8 _ZN15CGMapJVRendererD0Ev=0x080bbf0c _ZN20CGLConfigurationListD1Ev=0x0804d504 _ZN8CHBTimerD1Ev=0x08094ab4 _ZN20CGManeuverAppearanceD1Ev=0x08052a70 _ZN9CHBStringD1Ev=0x08077774 _ZN10CGLContextD1Ev=0x08d0844c _ZN15CIconImageCacheD1Ev=0x080bbea8 _ZN8CIconKeyD1Ev=0x08d1c1fc _ZN11CIconFinderD1Ev=0x08d1c43c _ZN22CGMapSymbolicJVStyleDBD1Ev=0x080bef94 _ZN14CGMapIconTableD1Ev=0x080bbe80 _ZN16CHBTimerListenerD2Ev=0x080857fc _ZN24CGMapWindowManagerClientD2Ev=0x08d2157c _ZN20CGMapBasicInfoDrawerD2Ev=0x08d4fc48 _ZdlPv=0x0807e414 _ZThn232_N15CGMapJVRenderer11setWindowIdERK13CGMapWindowId=0x080be24c _ZThn232_N15CGMapJVRenderer14responseUpdateEiRK12CGMapSurface=0x080be188 _ZThn8_N15CGMapJVRendererD1Ev=0x080bc09c _ZThn8_N15CGMapJVRendererD0Ev=0x080bbf00 _ZThn232_N15CGMapJVRendererD1Ev=0x080bc08c _ZThn232_N15CGMapJVRendererD0Ev=0x080bbef0 _ZThn248_N15CGMapJVRendererD1Ev=0x080bc07c _ZThn248_N15CGMapJVRendererD0Ev=0x080bbee0 _ZThn272_N15CGMapJVRendererD1Ev=0x080bc06c _ZThn272_N15CGMapJVRendererD0Ev=0x080bbed0 */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CGMapJVRenderer.h"
#include "CHBTrace.h"

int compareText(const char *first, const char *second) __asm__("FUN_0804bcd4");

extern const CHBTraceInfo traceProcessEvent __asm__("d_09a6c528");
extern const CHBTraceInfo traceResponseUpdate __asm__("d_09a6c540");

inline int isSameText(const CHBString &first, const CHBString &second)
{
    return first.length() == second.length() && compareText(first.c_str(), second.c_str()) == 0;
}

inline int toFlag(int value)
{
    if (value)
        return 1;
    return 0;
}

CGMapJVRenderer::~CGMapJVRenderer()
{
    destroyWindow(m_window);
}

void CGMapJVRenderer::redraw(int finished)
{
    if (!m_isUpdating) {
        m_isUpdating = 1;
        updateViewport();
        requestUpdate(m_window);
        if (finished && m_windowListener)
            m_windowListener->notify(finished);
    } else {
        m_isUpdatePending = 1;
        if (finished && m_pendingListener)
            m_pendingListener->notify(finished);
    }
}

void CGMapJVRenderer::setConfiguration(unsigned char configuration)
{
    if (m_styles.setConfiguration(configuration))
        redrawIfVisible();
}

void CGMapJVRenderer::setAppearance(const CGManeuverAppearance &appearance)
{
    if (!(appearance == m_appearance)) {
        m_appearance = appearance;
        int hasIcon = m_iconContext.m_key.isValid();
        CGMapBasicInfoDrawer::setAppearance(appearance, hasIcon, hasIcon);
        redrawIfVisible();
    }
}

void CGMapJVRenderer::setTranslation(float x, float y, float z)
{
    m_transformation.m_x = x;
    m_transformation.m_y = y;
    m_transformation.m_angleZ = z;
    redrawIfVisible();
}

void CGMapJVRenderer::setScale(float scale)
{
    m_transformation.m_scale = scale;
    redrawIfVisible();
}

void CGMapJVRenderer::setRotation(int axis, float angle)
{
    if (axis == AxisX)
        m_transformation.m_angleX = angle;
    else if (axis == AxisZ)
        m_transformation.m_angleZ = angle;
    redrawIfVisible();
}

void CGMapJVRenderer::processEvent(CHBTimerEvent *event)
{
    CHBTrace trace(&traceProcessEvent);
    if (m_timer == *event->m_timer && m_isAnimated == 1 && m_isVisible && m_window.isValid()) {
        if (m_animation.animate(&m_transformation))
            m_timer.start(m_styles.animationInterval(), 1);
        redraw(0);
    }
}

void CGMapJVRenderer::setText(const CHBString &text)
{
    m_isTextSet = 1;
    if (!isSameText(text, m_text)) {
        m_text = text;
        redrawIfVisible();
    }
}

void CGMapJVRenderer::setVisible(int visible, int immediate)
{
    m_isVisible = visible;
    if (m_window.isValid()) {
        if (m_isVisible) {
            redraw(toFlag(immediate));
        } else if (immediate) {
            if (m_isUpdating) {
                if (m_windowListener)
                    m_windowListener->notify(1);
            } else {
                updateWindow(0);
                m_frameListener->frameFinished();
            }
        } else {
            updateWindow(0);
        }
    }
}

void CGMapJVRenderer::finishUpdate()
{
    CGMapWindowManagerClient::setVisible(m_window);
    updateWindow(m_isVisible);
    m_isUpdating = 0;
    if (m_isUpdatePending) {
        m_isUpdatePending = 0;
        redraw(0);
    }
}

void CGMapJVRenderer::responseUpdate(int, const CGMapSurface &surface)
{
    CHBTrace trace(&traceResponseUpdate);
    if (surface.isValid()) {
        if (!draw(surface))
            clear(surface);
    }
    finishUpdate();
}

void CGMapJVRenderer::setWindowId(const CGMapWindowId &window)
{
    m_window = window;
    if (m_x != CoordinateNotSet && m_y != CoordinateNotSet)
        m_viewport.setPosition(CScreenPoint(m_x, m_y));
    if (m_viewport.size().isEmpty())
        hbAssertFailed(350, s_rendererFile);
    setViewport(m_window, m_viewport);
    updateWindow(0);
    m_client->unblockRequest(1);
    if (m_window.isValid())
        redraw(0);
}

void CGMapJVRenderer::setStyleName(const CHBString &name)
{
    if (!isSameText(name, m_styleName)) {
        m_styleName = name;
        if (m_styles.titleOverlay())
            redrawIfVisible();
    }
}

void CGMapJVRenderer::setOverlayName(const CHBString &name)
{
    int isRedrawn = 0;
    if (!isSameText(name, m_overlayName)) {
        m_overlayName = name;
        if (m_styles.overlay()) {
            redrawIfVisible();
            isRedrawn = 1;
        }
    }
}

int CGMapJVRenderer::setDemo(unsigned flags, unsigned mask)
{
    int isChanged = 0;
    if (m_styles.setNight(flags, mask)) {
        m_iconContext.setNight(flags, mask);
        m_isBackgroundChanged = 1;
        m_isTunnelTextureChanged = 1;
        isChanged = 1;
    }
    return isChanged;
}
