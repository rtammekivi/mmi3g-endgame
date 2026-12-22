/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN12CMostPayloadD1Ev=0x0807d524 */
#include "CInfotainmentRecorderDevImpl.h"

extern const char msgConnected[] __asm__("s_09540c54");
extern const char msgEmpty[] __asm__("s_09540c74");
extern const char msgNotNotification[] __asm__("s_09540cb8");
extern const char msgTooShort[] __asm__("s_09540d0c");
extern const char msgDiscarding[] __asm__("s_09540d60");
extern const char msgUnknownDtc[] __asm__("s_09540d70");
extern const char msgStatusIgnored[] __asm__("s_09540db0");
extern const char msgFreezeFrameShort[] __asm__("s_09540e10");
extern const char msgFreezeFrameSize[] __asm__("s_09540e84");
extern const char msgFreezeFrameLong[] __asm__("s_09540ee8");
extern const char msgValid[] __asm__("s_09540f40");
extern const char msgDtc[] __asm__("s_09540f90");
extern const char msgUnhandledStatus[] __asm__("s_09540fcc");
extern const char msgDisconnected[] __asm__("s_09540ff4");
extern const char msgUnhandledReason[] __asm__("s_09541008");

extern const CHBTraceInfo sessionTraceInfo __asm__("d_09cdeb14");
extern const char *const dtcNames[] __asm__("d_095410c4");
unsigned stringLength(const char *text) __asm__("FUN_0804cc08");
const CMostPayload &sessionStatus(void *status) __asm__("FUN_0809baa4");

inline unsigned short swapBytes(unsigned short value)
{
    return value << 8 | value >> 8;
}

void CInfotainmentRecorderDevImpl::processSessionEvent(const CRecorderEvent &event)
{
    CHBTrace trace(&sessionTraceInfo);
    switch (event.m_reason) {
    case 11:
        trace.info(msgConnected);
        m_session->service()->connect();
        break;
    case 1:
        if (event.m_functionId == 3339) {
            CMostPayload status(sessionStatus((char *)m_session->service() + 472));
            CMostPayload entry;
            unsigned char read;
            unsigned char notification;
            read = status.copyTo(&notification, 1);
            if (read != 1) {
                trace.error(msgEmpty);
                return;
            }
            if (notification != 2) {
                trace.info(msgNotNotification);
                return;
            }
            unsigned char available = status.available();
            if (available <= 5) {
                trace.error(msgTooShort);
                trace.info(msgDiscarding);
                return;
            }
            unsigned short externalId;
            unsigned short internalId;
            unsigned char dtcStatus;
            unsigned char location;
            status.copyTo(&internalId, 2);
            internalId = swapBytes(internalId);
            status.copyTo(&externalId, 2);
            externalId = swapBytes(externalId);
            status.copyTo(&location, 1);
            status.copyTo(&dtcStatus, 1);
            if (internalId > 278) {
                trace.error(msgUnknownDtc);
                return;
            }
            if (dtcStatus != 96) {
                trace.info(msgStatusIgnored);
                return;
            }
            unsigned char freezeFrame[40];
            read = status.copyTo(freezeFrame, 36);
            if (read <= 14) {
                trace.error(msgFreezeFrameShort);
                trace.info(msgDiscarding);
                return;
            }
            if ((read - 15) % 3 != 0) {
                trace.error(msgFreezeFrameSize);
                trace.info(msgDiscarding);
                return;
            }
            if (status.available() != 0) {
                trace.error(msgFreezeFrameLong);
                trace.info(msgDiscarding);
                return;
            }
            trace.info(msgValid);
            trace.info(msgDtc, internalId, externalId, location, dtcStatus);
            append(entry, dtcNames[internalId], stringLength(dtcNames[internalId]) + 1);
            append(entry, &dtcStatus, 1);
            append(entry, freezeFrame + 3, 12);
            read -= 15;
            append(entry, &read, 1);
            append(entry, freezeFrame + 15, read);
            CMostPayload message(entry);
            sendEntry(1054, &message);
        } else {
            trace.info(msgUnhandledStatus);
        }
        break;
    case 12:
        trace.info(msgDisconnected);
        m_session->service()->disconnect();
        break;
    default:
        trace.info(msgUnhandledReason, event.m_functionId);
        break;
    }
}
