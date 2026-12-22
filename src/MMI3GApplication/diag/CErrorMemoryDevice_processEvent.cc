/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN10CDtcBufferC1Ev=0x08c7aa10 _ZN10CDtcBufferD1Ev=0x08c7aa60 _ZN18CErrorMemoryDevice12processEventERK17CErrorMemoryEvent=0x089bae0c */
#include "CErrorMemoryDevice.h"

extern const CHBTraceInfo processEventTrace __asm__("d_09d08a04");
extern const char s_connected[] __asm__("s_0971a5a8");
extern const char s_corrupted[] __asm__("s_0971a5c8");
extern const char s_discarding[] __asm__("s_0971a624");
extern const char s_dataNotified[] __asm__("s_0971a634");
extern const char s_statusChange[] __asm__("s_0971a668");
extern const char s_noFreezeFrame[] __asm__("s_0971a6c4");
extern const char s_frameTooSmall[] __asm__("s_0971a6e4");
extern const char s_extNotMultiple[] __asm__("s_0971a758");
extern const char s_frameTooLong[] __asm__("s_0971a7bc");
extern const char s_separator[] __asm__("s_0971a814");
extern const char s_hexByte[] __asm__("s_0971a81c");
extern const char s_cleared[] __asm__("s_0971a824");
extern const char s_qualified[] __asm__("s_0971a838");
extern const char s_unknownDtc[] __asm__("s_0971a854");
extern const char s_notInforming[] __asm__("s_0971a894");
extern const char s_noClient[] __asm__("s_0971a8cc");
extern const char s_checkClient[] __asm__("s_0971a920");
extern const char s_responseToGet[] __asm__("s_0971a980");
extern const char s_unknownEvent[] __asm__("s_0971a9a4");
extern const char s_statusNotified[] __asm__("s_0971a9c4");
extern const char s_configMatches[] __asm__("s_0971a9f8");
extern const char s_configDiffers[] __asm__("s_0971aa38");
extern const char s_statusCleared[] __asm__("s_0971aa80");
extern const char s_ackPassed[] __asm__("s_0971aab4");
extern const char s_ackFailed[] __asm__("s_0971aae0");
extern const char s_ackUnknown[] __asm__("s_0971ab30");
extern const char s_statusLocked[] __asm__("s_0971ab64");
extern const char s_statusUnlocked[] __asm__("s_0971ab98");
extern const char s_statusUnknown[] __asm__("s_0971abcc");
extern const char s_unhandledId[] __asm__("s_0971ac00");
extern const char s_disconnected[] __asm__("s_0971ac28");
extern const char s_resultNotHandled[] __asm__("s_0971ac3c");
extern const char s_errorInfo[] __asm__("s_0971ac58");
extern const char s_dataError[] __asm__("s_0971ac78");
extern const char s_statusError[] __asm__("s_0971ac9c");
extern const char s_errorNotHandled[] __asm__("s_0971acc4");
extern const char s_reasonNotHandled[] __asm__("s_0971acf0");

static inline unsigned short swapBytes(unsigned short value)
{
    return value << 8 | value >> 8;
}

void CErrorMemoryDevice::processEvent(const CErrorMemoryEvent &event)
{
    CHBTrace trace(&processEventTrace);
    switch (event.m_reason) {
    case 11:
        trace.info(s_connected);
        m_fblock->errorMemory()->notify();
        m_fblock->dtcStatus()->notify();
        serviceStateChanged(1);
        processRequests();
        break;
    case 1:
        switch (event.m_functionId) {
        case 0xd0b: {
            CMostPayload payload(m_fblock->errorMemory()->data().value());
            unsigned char size = payload.remaining();
            if (size < 7) {
                trace.error(s_corrupted);
                trace.info(s_discarding);
                return;
            }
            unsigned char eventType;
            unsigned short externalId;
            unsigned short internalId;
            unsigned char status;
            unsigned char location;
            payload.copyTo(&eventType, 1);
            payload.copyTo(&internalId, 2);
            internalId = swapBytes(internalId);
            payload.copyTo(&externalId, 2);
            externalId = swapBytes(externalId);
            payload.copyTo(&location, 1);
            payload.copyTo(&status, 1);
            int type = eventType;
            switch (type) {
            case 0:
                trace.info(s_dataNotified);
                break;
            case 2: {
                trace.info(s_statusChange, internalId, externalId, location, status);
                unsigned char frame[40];
                int length = (unsigned char)payload.copyTo(frame, 36);
                if (length == 0) {
                    trace.info(s_noFreezeFrame);
                } else {
                    if (length < 15u)
                        trace.error(s_frameTooSmall);
                    if ((length - 15) % 3 != 0)
                        trace.error(s_extNotMultiple);
                    if (payload.remaining() != 0)
                        trace.error(s_frameTooLong);
                    for (int i = 0; i < length; i++) {
                        int complete = i % 3 == 0;
                        int extended = i >= 15;
                        if (complete & extended)
                            trace.info(s_separator);
                        trace.info(s_hexByte, frame[i]);
                    }
                }
                switch (status) {
                case 0x10:
                    trace.info(s_cleared);
                    break;
                case 0x60:
                    trace.info(s_qualified);
                    break;
                }
                if (internalId >= DTC_COUNT) {
                    trace.error(s_unknownDtc);
                    trace.info(s_notInforming);
                } else {
                    for (int j = 0; j < m_statusClients[internalId].count(); j++) {
                        CErrorMemoryCtrlClient *client = CErrorMemoryCtrlClient::create(m_statusClients[internalId].at(j).c_str(), this);
                        if (!client) {
                            trace.error(s_noClient, m_testClients[m_codes.indexOf(internalId)].at(j).c_str());
                            trace.error(s_checkClient);
                        } else {
                            CDtcBuffer data;
                            unsigned char byte = 1;
                            data.write(&byte, 1, 0);
                            data.write(payload.data() + 1, payload.size() - 1, 1);
                            client->notifyStatus(internalId, data, 1, 0);
                            CErrorMemoryCtrlClient::release(client, this);
                        }
                    }
                }
                break;
            }
            case 1: {
                trace.info(s_responseToGet);
                CDtcBuffer data;
                unsigned char byte = 0;
                data.write(&byte, 1, 0);
                data.write(payload.data() + 1, payload.size() - 1, 1);
                notifyResponse(type, data);
                break;
            }
            default:
                trace.info(s_unknownEvent);
                break;
            }
            break;
        }
        case 0xd0c:
            switch (m_fblock->dtcStatus()->state()) {
            case 0: {
                unsigned short dtc = m_fblock->dtcStatus()->dtc();
                trace.info(s_statusNotified);
                if (dtc == 2)
                    trace.info(s_configMatches);
                else
                    trace.error(s_configDiffers);
                break;
            }
            case 1:
                trace.info(s_statusCleared);
                notifyApplication(ALL_DTCS, 3);
                break;
            case 2: {
                unsigned short dtc = m_fblock->dtcStatus()->dtc();
                int passed = m_fblock->dtcStatus()->passed();
                unsigned char size = m_fblock->dtcStatus()->environmentSize();
                switch (passed) {
                case 1:
                    if (trace.isEnabled(64))
                        trace.debug(s_ackPassed, dtc);
                    break;
                case 0:
                    if (trace.isEnabled(64))
                        trace.debug(s_ackFailed, dtc, size);
                    break;
                default:
                    trace.info(s_ackUnknown);
                    break;
                }
                break;
            }
            case 3:
                trace.info(s_statusLocked);
                serviceStateChanged(0);
                break;
            case 4:
                trace.info(s_statusUnlocked);
                serviceStateChanged(1);
                processRequests();
                break;
            default:
                trace.info(s_statusUnknown);
                break;
            }
            break;
        default:
            trace.info(s_unhandledId);
            break;
        }
        break;
    case 12:
        trace.info(s_disconnected);
        m_fblock->dtcStatus()->abort();
        serviceStateChanged(0);
        break;
    case 7:
        trace.info(s_resultNotHandled);
        break;
    case 4: {
        CMostPayload payload;
        if (event.m_functionId == 0xd0b) {
            CDtcDataProperty *property = m_fblock->errorMemory();
            int code = property->errorCode();
            payload = property->errorInfo();
            trace.info(s_errorInfo, code, payload.data()[0], payload.data()[1]);
        }
        break;
    }
    case 14:
        switch (event.m_functionId) {
        case 0xd0b:
            trace.error(s_dataError, m_fblock->errorMemory()->errorCode());
            break;
        case 0xd0c:
            trace.error(s_statusError, m_fblock->dtcStatus()->errorCode());
            break;
        default:
            trace.error(s_errorNotHandled, event.m_functionId);
            break;
        }
        break;
    default:
        if (trace.isEnabled(64))
            trace.debug(s_reasonNotHandled, event.m_functionId);
        break;
    }
}
