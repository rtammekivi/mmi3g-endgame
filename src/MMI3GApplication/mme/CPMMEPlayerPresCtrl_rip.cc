/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTraceMacros.h"
#include "CPMMEPlayerPresCtrlParts.h"

extern const CHBTraceInfo traceRipNotification __asm__("d_09cf83cc");
extern const char sRipNotification[] __asm__("s_095ecfa0");
extern const char sInformationError[] __asm__("s_095ecfd0");
extern const char sInformationEvent[] __asm__("s_095ed004");
extern const char sAllAborted[] __asm__("s_095ed038");
extern const char sOtherEvent[] __asm__("s_095ed084");
extern const char sBadEvent[] __asm__("s_095ed0bc");
extern const char sEventData[] __asm__("s_095ed0e0");
extern const char sUnknownEvent[] __asm__("s_095ed10c");

enum { CONTROLLER_CDDA = 3 };
enum { STATE_VALID = 2, PLAYBACKSTATE_BUFFERING = 2 };
enum { RIP_INFORMATION_EVENT = 0x80000000, RIP_INFORMATION_ERROR = 0x80000001 };

void CPMMEPlayerPresCtrl::onRipNotification(const SMmeNotification &event)
{
    CHBTrace trace(&traceRipNotification);
    trace.info(sRipNotification);
    if (m_2272 == CONTROLLER_CDDA) {
        switch (event.id) {
        case RIP_INFORMATION_ERROR:
            trace.info(sInformationError);
            break;
        case RIP_INFORMATION_EVENT: {
            trace.info(sInformationEvent);
            int state = m_rip->eventState();
            int ripEvent = m_rip->event();
            switch (ripEvent) {
            case 11:
                trace.info(sAllAborted);
                if (state == STATE_VALID) {
                    m_isMediaSet = 0;
                    updatePlaybackState(PLAYBACKSTATE_BUFFERING);
                    m_mediaModel->setEnabled(0);
                    m_pauseState.reset();
                    active().resetPlaybackMode(m_2272);
                    setMediaChangeAllowed(0);
                    notify(0xc0000009);
                    notify(0xc0000010);
                    notify(0xc0000011);
                    notify(0xc0000012);
                    notify(0xc0000005);
                    notify(0xc000000b);
                    notify(0xc0000013);
                    notify(0xc000000c);
                    notify(0xc0000014);
                    notify(0xc000000e);
                    notify(0xc0000016);
                    notify(0xc0000017);
                    notify(0xc0000006);
                    notify(0xc0000002);
                    notify(0xc0000001);
                    notify(0xc000000a);
                    notify(0xc0000009);
                    notify(0xc0000004);
                    m_mediaStore->restart(1);
                }
                break;
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 8:
            case 9:
            case 10:
            case 12:
            case 13:
            case 14:
            case 15:
            case 16:
                trace.info(sOtherEvent, ripEvent);
                break;
            default:
                trace.error(sBadEvent);
                break;
            }
            break;
        }
        case 0xc0000000:
        case 0xc0000001:
        case 0xc0000002:
        case 0xc0000003:
        case 0xc0000004:
        case 0xc0000005:
            if (trace.isEnabled(64))
                trace.debug(sEventData, event.data());
            break;
        default: {
            const unsigned &id = event.id;
            trace.warning(sUnknownEvent, id);
            break;
        }
        }
    }
}
