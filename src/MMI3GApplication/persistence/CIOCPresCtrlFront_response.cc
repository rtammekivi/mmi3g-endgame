/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataC1Ei=0x08386b84 _ZN16CPersistenceDataD1Ev=0x0835cd58 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CDiagBusDataC1ERKS_=0x0807d454 _ZN12CDiagBusDataD1Ev=0x0807d524 */
#include "CIOCPresCtrlDevices.h"
#include "CIOCPresCtrlVersions.h"

extern const CHBTraceInfo traceResponse __asm__("d_09d036c4");
extern const char textError[] __asm__("s_096bf000");
extern const char textInvalidKey[] __asm__("s_096bf008");
extern const char textUnknownType[] __asm__("s_096bf014");
extern const char textOk[] __asm__("s_096bf04c");
extern const char textByte[] __asm__("s_096bf058");
extern const char textTooLong[] __asm__("s_096bf068");
extern const char textWriteInt[] __asm__("s_096bf0ac");
extern const char textSetEjectLockState[] __asm__("s_096bf0c8");
extern const char textStoreEjectLockState[] __asm__("s_096bf0e4");
extern const char textNotInSwitch[] __asm__("s_096bf104");
extern const char textReadInt[] __asm__("s_096bf14c");
extern const char textGetEjectLockState[] __asm__("s_096bf168");
extern const char textIsFrontAvailable[] __asm__("s_096bf190");
extern const char textRemoteFrequencyRange[] __asm__("s_096bf1bc");
extern const char textWakeupReason[] __asm__("s_096bf1ec");
extern const char textReadBuffer[] __asm__("s_096bf210");
extern const char textRemoteControlData[] __asm__("s_096bf22c");
extern const char textKeypanelData[] __asm__("s_096bf248");
extern const char textRemoteControl[] __asm__("s_096bf260");
extern const char textRemoteId2[] __asm__("s_096bf27c");
extern const char textSerialNumber[] __asm__("s_096bf294");
extern const char textReadString[] __asm__("s_096bf2ac");
extern const char textNotInTheSwitch[] __asm__("s_096bf2c8");
extern const char textSoftwareVersion[] __asm__("s_096bf2dc");
extern const char textCharData[] __asm__("s_096bf308");
extern const char textIdData[] __asm__("s_096bf320");
extern const char textTooLongStream[] __asm__("s_096bf33c");
extern const char textTooLongText[] __asm__("s_096bf37c");
extern const char textUnknownResponse[] __asm__("s_096bf388");

class CFrontResponse : public CFrontAccess {
public:
    const CWordAttribute &id() const { return m_id; }
    const CDataAttribute &data() const { return m_data; }

private:
    int m_4[105];
    CWordAttribute m_id;
    CDataAttribute m_data;
};

void CIOCPresCtrlFront::processResponse(const CHBLogDevInfoEvent *, int error)
{
    CHBTrace trace(&traceResponse);
    if (error != 0) {
        trace.info(textError);
        switch (m_operation) {
        case WRITE_VALUE:
            m_stub->responseWriteInt(3, m_key, error);
            break;
        case READ_INT:
            m_stub->responseReadInt(3, m_key, -1, error);
            break;
        case READ_BUFFER: {
            CPersistenceData data;
            m_stub->responseReadBuffer(3, m_key, data, error);
            break;
        }
        case READ_STRING: {
            CHBString text(textInvalidKey);
            m_stub->responseReadString(3, m_key, text, error);
            break;
        }
        default:
            trace.error(textUnknownType);
            break;
        }
    } else {
        trace.info(textOk);
        unsigned short id = static_cast<CFrontResponse *>(m_device->access())->id().value();
        CDiagBusData stream(static_cast<CFrontResponse *>(m_device->access())->data().value());
        unsigned char length = stream.size();
        unsigned char bytes[128];
        if (length <= 128) {
            stream.source().read(bytes, length);
            for (unsigned char i = 0; i < length; ++i)
                trace.info(textByte, i, bytes[i]);
        } else {
            trace.warning(textTooLong);
            m_key = -1;
            m_operation = 0;
            return;
        }
        switch (m_operation) {
        case WRITE_VALUE:
            trace.info(textWriteInt);
            switch (id) {
            case 13:
                trace.info(textSetEjectLockState);
                m_stub->responseWriteInt(3, m_key, 0);
                break;
            case 14:
                trace.info(textStoreEjectLockState);
                m_stub->responseWriteInt(3, m_key, 0);
                break;
            default:
                trace.warning(textNotInSwitch, id);
                m_stub->responseWriteInt(3, m_key, 5);
                break;
            }
            break;
        case READ_INT: {
            trace.info(textReadInt);
            int known = 1;
            int value = -1;
            switch (id) {
            case 12:
                trace.info(textGetEjectLockState, bytes[0]);
                value = bytes[0];
                break;
            case 1:
                trace.info(textIsFrontAvailable, bytes[0]);
                value = bytes[0];
                break;
            case 62:
                trace.info(textRemoteFrequencyRange, bytes[0]);
                value = bytes[0];
                break;
            case 2:
                trace.info(textWakeupReason, bytes[0]);
                value = bytes[0];
                break;
            default:
                known = 0;
                break;
            }
            if (known == 1) {
                m_stub->responseReadInt(3, m_key, value, 0);
            } else {
                trace.warning(textNotInSwitch, id);
                m_stub->responseReadInt(3, m_key, value, 5);
            }
            break;
        }
        case READ_BUFFER: {
            trace.info(textReadBuffer);
            int known = 1;
            CPersistenceData data(length);
            switch (id) {
            case 7:
                trace.info(textRemoteControlData);
                break;
            case 8:
                trace.info(textKeypanelData);
                break;
            case 63:
                trace.info(textRemoteControl);
                break;
            case 69:
                trace.info(textRemoteId2);
                break;
            case 15:
                trace.info(textSerialNumber);
                break;
            default:
                known = 0;
                break;
            }
            if (known == 1) {
                data.insert(0, length, (const char *)bytes);
                m_stub->responseReadBuffer(3, m_key, data, 0);
            } else {
                trace.warning(textNotInSwitch, id);
                CPersistenceData empty;
                m_stub->responseReadBuffer(3, m_key, empty, 5);
            }
            break;
        }
        case READ_STRING: {
            trace.info(textReadString);
            int known = 1;
            switch (id) {
            case 6:
                trace.info(textSoftwareVersion);
                break;
            default:
                known = 0;
                break;
            }
            if (known == 1) {
                if ((signed char)length >= 0) {
                    bytes[length] = 0;
                    trace.info(textCharData, length, bytes);
                    CHBString text((const char *)bytes);
                    if (trace.isEnabled(64))
                        trace.debug(textIdData, m_key, text.text());
                    m_stub->responseReadString(3, m_key, text, 0);
                } else {
                    trace.error(textTooLongStream);
                    m_stub->responseReadString(3, m_key, textTooLongText, 7);
                }
            } else {
                trace.warning(textNotInSwitch, id);
                m_stub->responseReadString(3, m_key, textNotInTheSwitch, 5);
            }
            break;
        }
        default:
            trace.warning(textUnknownResponse);
            break;
        }
    }
    resetRequest();
}
