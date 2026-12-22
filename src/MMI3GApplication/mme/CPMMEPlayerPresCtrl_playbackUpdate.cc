/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CPlayPositionC1Ev=0x09182524 _ZN13CPlayPositionD1Ev=0x09182574 _ZN13CPlayerStatusC1ERKS_=0x0845fba0 _ZN13CPlayerStatusD1Ev=0x0845fbb4 */
#include "CHBTrace.h"
#include "CPMMEPlayerPresCtrl.h"

extern const CHBTraceInfo tracePlaybackUpdate __asm__("d_09cf8660");
extern const char sInformationError[] __asm__("s_095ed14c");
extern const char sPlayEvent[] __asm__("s_095ed180");
extern const char sFatalError[] __asm__("s_095ed1a4");
extern const char sFinishedWithError[] __asm__("s_095ed1c8");
extern const char sZonePlayStateInvalid[] __asm__("s_095ed228");
extern const char sPlayState[] __asm__("s_095ed260");
extern const char sReadyToShutdown[] __asm__("s_095ed270");
extern const char sInvalidPlayState[] __asm__("s_095ed298");

const char *errorTypeName(int type) __asm__("FUN_08f73d40");
const char *errorReasonName(int reason) __asm__("FUN_08f73db0");
const char *playEventName(int event) __asm__("FUN_08f75694");
const char *playStateName(int state) __asm__("FUN_08f75518");
void mediaSyncReportError(void *sync, int mediaStore, int retry) __asm__("FUN_0918d818");
void modelClearFlag(CPMMEPlayerPresCtrl *model, unsigned flag) __asm__("FUN_091832a8");
void modelSetPlayMode(CPMMEPlayerPresCtrl *model, int mode) __asm__("FUN_091847bc");

enum { VALUE_VALID = 2 };

void CPMMEPlayerPresCtrl::onPlaybackUpdate(const CMmePlaybackUpdate &update)
{
    CHBTrace trace(&tracePlaybackUpdate);
    switch (update.id()) {
    case 0x80000000: {
        int state = m_player->m_168;
        const int &type = m_player->m_errorType;
        const int &reason = m_player->m_errorReason;
        long long fid = m_player->errorFid();
        if (state == VALUE_VALID) {
            trace.warning(sInformationError, errorTypeName(type), errorReasonName(reason));
            if (type == 1) {
                m_2e90 = reason;
                switch (reason) {
                case 13:
                case 21:
                case 23:
                    m_errorFid = fid;
                    break;
                case 12:
                    s88((unsigned)m_7c.m_8, 1);
                    break;
                }
            }
        }
        break;
    }
    case 0x80000001: {
        unsigned reasonSpan = 1;
        const int &event = m_player->m_playEvent;
        const int &status = m_player->m_70;
        if (event == 3 || event == 4) {
            trace.info(sPlayEvent, playEventName(event), errorReasonName(m_2e90));
            if ((unsigned)(m_2e90 - 29) > reasonSpan) {
                const long long &tracksession = m_player->m_fatalTracksession;
                int mediaStore = m_7e0.mediaStoreOf(tracksession);
                trace.info(sFatalError, tracksession, mediaStore);
                mediaSyncReportError(m_29c, mediaStore, 0);
            }
        }
        if (m_player->m_13c == VALUE_VALID) {
            if (m_errorFid != 0 && event == 4 && status == 2) {
                trace.warning(sFinishedWithError, m_errorFid);
                CPlayPosition position;
                position.m_id = m_errorFid;
                position.m_time = 0;
                s14(position);
                int mode = m_19c;
                modelClearFlag(this, 0xc0000005);
                modelSetPlayMode(this, mode);
                s118();
                s7(11);
            }
        } else {
            trace.warning(sZonePlayStateInvalid);
        }
        break;
    }
    case 0xc0000003:
        if (m_shutdownPending) {
            if (m_player->m_124 == VALUE_VALID) {
                CPlayerStatus status(m_player->m_status);
                trace.info(sPlayState, playStateName(status.m_state));
                if (status.m_state == 1 || status.m_state == 2) {
                    trace.info(sReadyToShutdown);
                    shutdownObserver().readyToShutdown(m_shutdownReady);
                }
            } else {
                trace.warning(sInvalidPlayState);
                shutdownObserver().readyToShutdown(m_shutdownReady);
            }
        }
        break;
    }
}
