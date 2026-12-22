/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CHBEZPlusWaveC1EPiiiiR21CBrowserEventHandlers=0x083c1178 _ZN16CBrowserGfErrorsC1Ev=0x083c7200 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZTV13CHBEZPlusWave=0x094f27a8 gf_context_create=0x0804a6a0 gf_context_free=0x0804c7fc gf_context_set_surface=0x0804c818 gf_dev_attach=0x08049cc8 gf_dev_detach=0x08049de0 gf_display_query=0x0804c9f4 gf_surface_attach_by_sid=0x0804ae48 gf_surface_free=0x0804a390 */
#define CHBSTRING_SIZED_CTOR
#include "CHBEZWorkerThread.h"
#include "CHBFontManager.h"

extern const char s_file[] __asm__("s_094f2d90");
extern const char s_unregisterError[] __asm__("s_094f284c");
extern const char s_disconnectError[] __asm__("s_094f2870");
extern const char s_queryError[] __asm__("s_094f2af4");
extern const char s_initialized[] __asm__("s_094f2b18");
extern const char s_setSurfaceError[] __asm__("s_094f2b70");
extern const char s_attachSurfaceError[] __asm__("s_094f2bac");
extern const char s_createContextError[] __asm__("s_094f2be8");
extern const char s_getVfbError[] __asm__("s_094f2c20");
extern const char s_registerError[] __asm__("s_094f2c50");
extern const char s_connectError[] __asm__("s_094f2c8c");
extern const char s_attachDeviceError[] __asm__("s_094f2cc4");
extern const char s_noFontManager[] __asm__("s_094f2cf8");
extern const char s_oldSurface[] __asm__("s_094f3034");
extern const char s_displayNotReady[] __asm__("s_094f3058");
extern const char s_newSurface[] __asm__("s_094f3084");
extern const char s_displaySetError[] __asm__("s_094f309c");
extern const char s_displayAttachError[] __asm__("s_094f30e0");
extern const char s_displayGetError[] __asm__("s_094f312c");
extern const char s_displayUpdateError[] __asm__("s_094f3168");
extern const char s_displayError[] __asm__("s_094f31a8");

extern const CHBTraceInfo traceInit __asm__("d_09cd9b94");
extern const CHBTraceInfo traceDisplay __asm__("d_09cd9b10");

CHBEZPlusWave::CHBEZPlusWave(int *redraw, int width, int height, int ownsSurface, CBrowserEventHandlers &handlers)
    : m_fontManager(0), m_displayable(0), m_width(width), m_height(height), m_ok(0), m_device(0), m_context(0),
      m_surface(0), m_72(0), m_ownsSurface(ownsSurface), m_barWidth(0), m_barHeight(0), m_redraw(redraw), m_ready(1),
      m_window(0), m_handlers(&handlers), m_preferredWidth(0), m_preferredHeight(0)
{
    m_ownsSurface = 1;
    clearMemory(&m_deviceInfo, 0, sizeof(m_deviceInfo));
    clearMemory(&m_vfb, 0, sizeof(m_vfb));
}

void CHBEZPlusWave::shutdown()
{
    CHBTrace trace(&traceInit);
    if (m_context) {
        gf_context_free(m_context);
        m_context = 0;
    }
    if (m_ownsSurface > 0 && m_surface) {
        gf_surface_free(m_surface);
        m_surface = 0;
    }
    if (m_device) {
        gf_dev_detach(m_device);
        m_device = 0;
    }
    int error = lmgrUnregisterDisplayable(m_displayable);
    if (error)
        trace.warning(s_unregisterError, error);
    error = lmgrComponentDisconnect();
    if (error)
        trace.warning(s_disconnectError, error);
}

int CHBEZPlusWave::initialize()
{
    CHBTrace trace(&traceInit);
    clearMemory(&m_device, 0, sizeof(m_device));
    clearMemory(&m_deviceInfo, 0, sizeof(m_deviceInfo));
    clearMemory(&m_context, 0, sizeof(m_context));
    clearMemory(&m_surface, 0, sizeof(m_surface));
    clearMemory(&m_72, 0, sizeof(m_72));
    clearMemory(&m_vfb, 0, sizeof(m_vfb));
    if (gf_dev_attach(&m_device, 0, &m_deviceInfo) == 0) {
        if (lmgrComponentConnect() == 0) {
            int width = m_width;
            int height = m_height;
            if (m_preferredWidth > 0 && m_preferredHeight > 0) {
                width = m_preferredWidth;
                height = m_preferredHeight;
            }
            if (lmgrRegisterDisplayable(m_displayable, width, height, 8) == 0) {
                if (lmgrGetVfb(m_displayable, &m_vfb) == 0) {
                    if (gf_context_create(&m_context) == 0) {
                        if (gf_surface_attach_by_sid(&m_surface, m_device, m_vfb.sid) == 0) {
                            if (gf_context_set_surface(m_context, m_surface) == 0) {
                                m_ok = 1;
                                gf_display_info_t info;
                                int error = gf_display_query(m_device, 0, &info);
                                if (error)
                                    trace.warning(s_queryError, error);
                                trace.info(s_initialized, info.nlayers, info.main_layer_index, info.xres, info.yres,
                                           formatName(info.format), info.refresh);
                            } else {
                                trace.error(s_setSurfaceError);
                            }
                        } else {
                            trace.error(s_attachSurfaceError);
                        }
                    } else {
                        trace.error(s_createContextError);
                    }
                } else {
                    trace.error(s_getVfbError);
                }
            } else {
                trace.error(s_registerError);
            }
        } else {
            trace.error(s_connectError);
        }
    } else {
        trace.error(s_attachDeviceError);
    }
    if (m_fontManager) {
        m_fontManager->setConfig(1, (int)m_device);
        m_fontManager->setConfig(2, (int)m_context);
        m_fontManager->setConfig(3, (int)m_surface);
        m_fontManager->setConfig(0, 0);
    } else {
        trace.error(s_noFontManager);
    }
    redraw();
    return 1;
}

void CHBEZPlusWave::redraw()
{
    CHBTrace trace(&traceDisplay);
    trace.info(s_oldSurface, m_surface);
    if (!m_ok) {
        trace.warning(s_displayNotReady);
        return;
    }
    int displayed = 0;
    int error = lmgrUpdateVfb(m_displayable);
    if (error == 0) {
        int error = lmgrGetVfb(m_displayable, &m_vfb);
        if (error == 0) {
            if (m_ownsSurface > 0) {
                gf_surface_free(m_surface);
                m_surface = 0;
            }
            int error = gf_surface_attach_by_sid(&m_surface, m_device, m_vfb.sid);
            if (error == 0) {
                trace.info(s_newSurface, m_surface);
                if (gf_context_set_surface(m_context, m_surface) == 0)
                    displayed = 1;
                else
                    trace.warning(s_displaySetError);
            } else {
                trace.warning(s_displayAttachError, error);
            }
        } else {
            trace.warning(s_displayGetError, error);
        }
    } else {
        trace.warning(s_displayUpdateError, error);
    }
    if (!displayed)
        trace.warning(s_displayError);
}

void CHBEZPlusWave::notifyDraw()
{
    if (!m_ready) {
        if (!(*m_handlers)[m_window])
            hbAssertFailed(1882, s_file);
        else
            (*m_handlers)[m_window]->update(m_window);
    }
}
