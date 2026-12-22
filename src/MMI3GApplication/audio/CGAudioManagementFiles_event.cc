/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGAudioManagementFiles.h"

extern const CHBTraceInfo traceProcessEvent __asm__("d_09ce1a98");
extern const char sConnected[] __asm__("s_0958fcac");
extern const char sSourceNumber[] __asm__("s_0958fce4");
extern const char sSourceName[] __asm__("s_0958fd00");
extern const char sDisconnected[] __asm__("s_0958fd24");
extern const char sClearSlot[] __asm__("s_0958fd5c");
extern const char sError[] __asm__("s_0958fda0");
extern const char sProcessing[] __asm__("s_0958ff88");
extern const char sNotHandled[] __asm__("s_0958ffc8");
extern const char sInterface[] __asm__("s_0958fde0");
extern const char sMethodTimeout[] __asm__("s_0958fe1c");
extern const char sNotificationTimeout[] __asm__("s_0958fe58");
extern const char sStatusTimeout[] __asm__("s_0958fe98");
extern const char sInstanceChange[] __asm__("s_0958fed4");
extern const char sInternalError[] __asm__("s_0958ff10");
extern const char sUndefined[] __asm__("s_0958ff4c");

enum {
    REASON_UPDATE = 1,
    REASON_INTERFACE = 3,
    REASON_ERROR = 4,
    REASON_PROCESSING = 5,
    REASON_PROCESSING_ACK = 6,
    REASON_UPDATE_ALL = 7,
    REASON_METHOD_TIMEOUT = 8,
    REASON_NOTIFICATION_TIMEOUT = 9,
    REASON_STATUS_TIMEOUT = 10,
    REASON_CONNECTED = 11,
    REASON_DISCONNECTED = 12,
    REASON_INSTANCE_CHANGE = 13,
    REASON_INTERNAL_ERROR = 14,
    REASON_UNDEFINED = 26
};

void CGAudioManagementDevCtrl::processEvent(const CMediaPlayerEvent &event)
{
    CHBTrace trace(&traceProcessEvent);
    switch (event.m_reason) {
    case REASON_CONNECTED:
        trace.info(sConnected);
        m_isConnected = 1;
        requestAll();
        if (m_player != 0) {
            if (!m_player->sourceInfo()->setSourceNumber(1))
                trace.error(sSourceNumber);
            if (!m_player->sourceInfo()->requestName(1))
                trace.error(sSourceName);
        }
        break;
    case REASON_DISCONNECTED:
        trace.info(sDisconnected);
        m_isDisconnected = 1;
        m_wasDisconnected = 1;
        m_error = 3;
        disconnected();
        trace.info(sClearSlot);
        m_countFiles = -1;
        m_countReceivedFiles = 0;
        m_playedId = 0;
        m_timePosition = 0;
        m_files.removeAll();
        m_folders.removeAll();
        m_media.removeAll();
        break;
    case REASON_UPDATE:
    case REASON_UPDATE_ALL:
        handleUpdate(event);
        break;
    case REASON_ERROR:
        trace.error(sError, event.m_functionId);
        handleError(event);
        break;
    case REASON_INTERFACE:
        trace.error(sInterface, event.m_functionId);
        break;
    case REASON_METHOD_TIMEOUT:
        trace.error(sMethodTimeout, event.m_functionId);
        break;
    case REASON_NOTIFICATION_TIMEOUT:
        trace.error(sNotificationTimeout, event.m_functionId);
        break;
    case REASON_STATUS_TIMEOUT:
        trace.error(sStatusTimeout, event.m_functionId);
        break;
    case REASON_INSTANCE_CHANGE:
        trace.error(sInstanceChange, event.m_functionId);
        break;
    case REASON_INTERNAL_ERROR:
        trace.error(sInternalError, event.m_functionId);
        break;
    case REASON_UNDEFINED:
        trace.error(sUndefined, event.m_functionId);
        break;
    case REASON_PROCESSING:
    case REASON_PROCESSING_ACK:
        if (trace.isEnabled(64))
            trace.debug(sProcessing, event.m_functionId);
        break;
    default:
        trace.error(sNotHandled, event.m_reason);
        break;
    }
}
