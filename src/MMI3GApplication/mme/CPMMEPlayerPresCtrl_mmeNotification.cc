/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTraceMacros.h"
#include "CPMMEPlayerPresCtrlParts.h"

extern const CHBTraceInfo traceMmeNotification __asm__("d_09cf863c");
extern const char sMmeNotification[] __asm__("s_095eda10");
extern const char sReadyState[] __asm__("s_095eda44");
extern const char sMmeOff[] __asm__("s_095eda6c");
extern const char sRegisterListener[] __asm__("s_095edab0");
extern const char sResetFailed[] __asm__("s_095edaf0");
extern const char sRestartFailed[] __asm__("s_095edb2c");
extern const char sRestartPassed[] __asm__("s_095edb70");
extern const char sMmeOn[] __asm__("s_095edbc0");
extern const char sEnableMedia[] __asm__("s_095edc08");
extern const char sRegionCode[] __asm__("s_095edc3c");

enum { CONTROLLER_CDDA = 3 };
enum { STATE_VALID = 2 };
enum { EVENT_READY_STATE = 0xc0000001, EVENT_REGION_CODE = 0xc0000003 };
enum { READYSTATE_OPERATIONAL = 2, READYSTATE_BUSY = 3, READYSTATE_OFF = 5, READYSTATE_FAILED = 7 };
enum { LAUNCHER_RESTART = 0x80040504 };
enum { LAUNCHER_RETRIES = 10 };

void CPMMEPlayerPresCtrl::onMmeNotification(const SMmeNotification &event)
{
    CHBTrace trace(&traceMmeNotification);
    trace.info(sMmeNotification);
    onMediaStoreEvent(reinterpret_cast<const SMediaStoreEvent &>(event));
    switch (event.id) {
    case EVENT_READY_STATE:
        trace.info(sReadyState);
        if (m_mediaStore->readyStateValid == STATE_VALID) {
            switch (m_mediaStore->currentReadyState()) {
            case READYSTATE_OFF:
            case READYSTATE_FAILED:
                trace.info(sMmeOff);
                if (m_2272 == CONTROLLER_CDDA) {
                    m_lastModes.clear();
                    trace.info(sRegisterListener);
                    if (!resetFactorySettings()) {
                        trace.info(sResetFailed);
                        resetFactorySettingsDone(CONTROLLER_CDDA, 0);
                    }
                }
                if (m_launcher.isOpen() == 1 && m_launcherRetries == LAUNCHER_RETRIES) {
                    int restart = 1;
                    unsigned command = LAUNCHER_RESTART;
                    if (!m_launcher.control(command, &restart, sizeof(restart), 0, 0)) {
                        int ioError = m_launcher.error();
                        trace.info(sRestartFailed, command & 0x3fff, ioError);
                        return;
                    }
                    trace.info(sRestartPassed, command & 0x3fff);
                    m_busyTimer.start(1000, -1);
                }
                break;
            case READYSTATE_OPERATIONAL:
            case READYSTATE_BUSY:
                trace.info(sMmeOn);
                if (m_2272 == CONTROLLER_CDDA) {
                    trace.info(sEnableMedia);
                    m_mediaModel->setEnabled(1);
                    if (!m_isLocalePending) {
                        m_pendingLocale = m_locale;
                        m_isLocalePending = 1;
                    }
                }
                if (m_launcherRetries) {
                    setLauncherReady(1);
                    m_launcherRetries = 0;
                }
                if (m_isLocalePending == 1)
                    setLocale(m_pendingLocale);
                break;
            }
        }
        break;
    case EVENT_REGION_CODE:
        if (m_mediaStore->regionCodeState == STATE_VALID)
            trace.info(sRegionCode, m_mediaStore->currentRegionCode());
        break;
    }
}
