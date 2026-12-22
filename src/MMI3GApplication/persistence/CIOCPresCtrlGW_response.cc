/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataC1Ei=0x08386b84 _ZN16CPersistenceDataD1Ev=0x0835cd58 _ZN12CDiagBusDataC1ERKS_=0x0807d454 _ZN12CDiagBusDataD1Ev=0x0807d524 */
#include "CIOCPresCtrlDevices.h"
#include "CIOCPresCtrlVersions.h"

extern const CHBTraceInfo traceResponse __asm__("d_09d037e4");
extern const char textError[] __asm__("s_096c02ac");
extern const char textUnknownType[] __asm__("s_096c02b4");
extern const char textOk[] __asm__("s_096c02e8");
extern const char textByte[] __asm__("s_096c02f4");
extern const char textTooLong[] __asm__("s_096c0304");
extern const char textWriteString[] __asm__("s_096c0344");
extern const char textStoreThreshold[] __asm__("s_096c0360");
extern const char textNotInSwitch[] __asm__("s_096c0388");
extern const char textReadInt[] __asm__("s_096c03cc");
extern const char textClamp58S[] __asm__("s_096c03e4");
extern const char textClamp58D[] __asm__("s_096c0414");
extern const char textReadBuffer[] __asm__("s_096c0444");
extern const char textVehicleSpeed[] __asm__("s_096c0460");
extern const char textDrivingDirection[] __asm__("s_096c047c");
extern const char textThresholdStopFlag[] __asm__("s_096c049c");
extern const char textRouteInfoStatus[] __asm__("s_096c04bc");
extern const char textDiagnoseData[] __asm__("s_096c04dc");
extern const char textUnknownResponse[] __asm__("s_096c04f8");

class CGatewayResponse : public CGatewayAccess {
public:
    const CWordAttribute &id() const { return m_id; }
    const CDataAttribute &data() const { return m_data; }

private:
    int m_4[105];
    CWordAttribute m_id;
    CDataAttribute m_data;
};

void CIOCPresCtrlGW::processResponse(const CHBLogDevInfoEvent *, int error)
{
    CHBTrace trace(&traceResponse);
    if (error != 0) {
        trace.info(textError);
        switch (m_operation) {
        case WRITE_STRING:
            m_stub->responseWriteString(3, m_key, error);
            break;
        case READ_INT:
            m_stub->responseReadInt(3, m_key, 0x7fffffff, error);
            break;
        case READ_BUFFER: {
            CPersistenceData data;
            m_stub->responseReadBuffer(3, m_key, data, error);
            break;
        }
        default:
            trace.error(textUnknownType);
            break;
        }
    } else {
        trace.info(textOk);
        unsigned short id = static_cast<CGatewayResponse *>(m_device->access())->id().value();
        CDiagBusData stream(static_cast<CGatewayResponse *>(m_device->access())->data().value());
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
        case WRITE_STRING:
            trace.info(textWriteString);
            if (id == 25) {
                trace.info(textStoreThreshold, bytes[0]);
                m_stub->responseWriteString(3, m_key, 0);
            } else {
                trace.warning(textNotInSwitch, id);
                m_stub->responseWriteString(3, m_key, 5);
                resetRequest();
                return;
            }
            break;
        case READ_INT: {
            trace.info(textReadInt);
            int value;
            switch (id) {
            case 1002:
                value = bytes[0];
                trace.info(textClamp58S, value, bytes[0]);
                break;
            case 1003:
                value = bytes[0];
                trace.info(textClamp58D, value, bytes[0]);
                break;
            default:
                trace.warning(textNotInSwitch, id);
                m_stub->responseReadInt(3, m_key, 0x7fffffff, 5);
                resetRequest();
                return;
            }
            m_stub->responseReadInt(3, m_key, value, 0);
            break;
        }
        case READ_BUFFER: {
            trace.info(textReadBuffer);
            int known = 1;
            CPersistenceData data(length);
            switch (id) {
            case 8:
                trace.info(textVehicleSpeed);
                break;
            case 9:
                trace.info(textDrivingDirection);
                break;
            case 32:
                trace.info(textThresholdStopFlag);
                break;
            case 21:
                trace.info(textRouteInfoStatus);
                break;
            case 1008:
                trace.info(textDiagnoseData);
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
        default:
            trace.warning(textUnknownResponse);
            break;
        }
    }
    resetRequest();
}
