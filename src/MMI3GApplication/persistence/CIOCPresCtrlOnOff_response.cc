/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataC1Ei=0x08386b84 _ZN16CPersistenceDataD1Ev=0x0835cd58 _ZN12CDiagBusDataC1ERKS_=0x0807d454 _ZN12CDiagBusDataD1Ev=0x0807d524 */
#include "CIOCPresCtrlDevices.h"
#include "CIOCPresCtrlVersions.h"

extern const CHBTraceInfo traceResponse __asm__("d_09d038e0");
extern const char textError[] __asm__("s_096c1284");
extern const char textUnknownType[] __asm__("s_096c12b4");
extern const char textOk[] __asm__("s_096c12ec");
extern const char textByte[] __asm__("s_096c12f8");
extern const char textTooLong[] __asm__("s_096c1308");
extern const char textReadInt[] __asm__("s_096c134c");
extern const char textMicState[] __asm__("s_096c136c");
extern const char textMic1[] __asm__("s_096c1380");
extern const char textMic2[] __asm__("s_096c1398");
extern const char textWrongMic[] __asm__("s_096c13b0");
extern const char textVoltageActual[] __asm__("s_096c13e4");
extern const char textInputSignalsState[] __asm__("s_096c1410");
extern const char textResetTests[] __asm__("s_096c1440");
extern const char textTelAdState[] __asm__("s_096c1474");
extern const char textGetSuspendMode[] __asm__("s_096c149c");
extern const char textOpticalDropDown[] __asm__("s_096c14d0");
extern const char textFotTempActual[] __asm__("s_096c14fc");
extern const char textNumberSwResets[] __asm__("s_096c1528");
extern const char textPrioritisedWakeupReason[] __asm__("s_096c1548");
extern const char textLastWakeupReason[] __asm__("s_096c157c");
extern const char textCurrentUptime[] __asm__("s_096c15ac");
extern const char textCurrentWakeupReason[] __asm__("s_096c15cc");
extern const char textLastUptime[] __asm__("s_096c15fc");
extern const char textLastShutdownReason[] __asm__("s_096c1618");
extern const char textResetFotTempMax[] __asm__("s_096c1648");
extern const char textResetNumberSwResets[] __asm__("s_096c1674");
extern const char textAdcValue[] __asm__("s_096c16a4");
extern const char textNotInSwitch[] __asm__("s_096c16cc");
extern const char textReadBuffer[] __asm__("s_096c1714");
extern const char textSourceHandles[] __asm__("s_096c1748");
extern const char textOperatingTime[] __asm__("s_096c1778");
extern const char textWriteInt[] __asm__("s_096c17a8");
extern const char textSetSuspendMode[] __asm__("s_096c17dc");
extern const char textSetOpticalDropDown[] __asm__("s_096c1814");
extern const char textStoreOpticalDropDown[] __asm__("s_096c1848");
extern const char textUnknownResponse[] __asm__("s_096c1880");

class COnOffResponse : public COnOffAccess {
public:
    const CWordAttribute &id() const { return m_id; }
    const CDataAttribute &data() const { return m_data; }

private:
    int m_4[105];
    CWordAttribute m_id;
    CDataAttribute m_data;
};

void CIOCPresCtrlOnOff::processResponse(const CHBLogDevInfoEvent *, int error)
{
    CHBTrace trace(&traceResponse);
    if (error != 0) {
        trace.info(textError);
        switch (m_operation) {
        case READ_INT:
            m_stub->responseReadInt(3, m_key, 0x7fffffff, error);
            break;
        case READ_BUFFER: {
            CPersistenceData data;
            m_stub->responseReadBuffer(3, m_key, data, error);
            break;
        }
        case WRITE_VALUE:
            m_stub->responseWriteInt(3, m_key, error);
            break;
        default:
            trace.error(textUnknownType);
            break;
        }
    } else {
        trace.info(textOk);
        unsigned short id = static_cast<COnOffResponse *>(m_device->access())->id().value();
        CDiagBusData stream(static_cast<COnOffResponse *>(m_device->access())->data().value());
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
        case READ_INT: {
            trace.info(textReadInt);
            int value;
            switch (id) {
            case 809:
                trace.info(textMicState);
                switch (bytes[0]) {
                case 0:
                    value = bytes[2] | (bytes[1] << 8);
                    trace.info(textMic1, value);
                    break;
                case 1:
                    value = bytes[2] | (bytes[1] << 8);
                    trace.info(textMic2, value);
                    break;
                default:
                    trace.warning(textWrongMic);
                    m_stub->responseReadInt(3, m_key, 0x7fffffff, 5);
                    resetRequest();
                    return;
                }
                break;
            case 776:
                trace.info(textVoltageActual, bytes[0]);
                value = bytes[0];
                break;
            case 793:
                trace.info(textInputSignalsState, bytes[0]);
                value = bytes[0];
                break;
            case 812:
                trace.info(textResetTests);
                value = 0;
                break;
            case 813:
                trace.info(textTelAdState, bytes[0]);
                value = bytes[0];
                break;
            case 815:
                trace.info(textGetSuspendMode, bytes[0]);
                value = bytes[0];
                break;
            case 773:
                trace.info(textOpticalDropDown, bytes[0]);
                value = bytes[0];
                break;
            case 774:
                trace.info(textFotTempActual, bytes[0]);
                value = bytes[0];
                break;
            case 790:
                value = bytes[1] | (bytes[0] << 8);
                trace.info(textNumberSwResets, value);
                break;
            case 786:
                trace.info(textPrioritisedWakeupReason, bytes[0]);
                value = bytes[0];
                break;
            case 788:
                trace.info(textLastWakeupReason, bytes[0]);
                value = bytes[0];
                break;
            case 784:
                value = bytes[1] | (bytes[0] << 8);
                trace.info(textCurrentUptime, value);
                break;
            case 785:
                trace.info(textCurrentWakeupReason, bytes[0]);
                value = bytes[0];
                break;
            case 787:
                value = bytes[1] | (bytes[0] << 8);
                trace.info(textLastUptime, value);
                break;
            case 789:
                trace.info(textLastShutdownReason, bytes[0]);
                value = bytes[0];
                break;
            case 801:
                trace.info(textResetFotTempMax, bytes[0]);
                value = bytes[0];
                break;
            case 791:
                trace.info(textResetNumberSwResets, bytes[0]);
                value = bytes[0];
                break;
            case 772:
                switch (bytes[0]) {
                case 9:
                case 10:
                case 11:
                case 12:
                    value = bytes[2] | (bytes[1] << 8);
                    break;
                default:
                    trace.info(textAdcValue, bytes[0]);
                    return;
                }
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
        case READ_BUFFER:
            trace.info(textReadBuffer);
            switch (id) {
            case 810: {
                trace.info(textSourceHandles);
                CPersistenceData data(length);
                data.insert(0, length, (const char *)bytes);
                m_stub->responseReadBuffer(3, m_key, data, 0);
                break;
            }
            case 794: {
                trace.info(textOperatingTime);
                CPersistenceData data(length);
                data.insert(0, length, (const char *)bytes);
                m_stub->responseReadBuffer(3, m_key, data, 0);
                break;
            }
            default: {
                trace.warning(textNotInSwitch, id);
                CPersistenceData data;
                m_stub->responseReadBuffer(3, m_key, data, 5);
                break;
            }
            }
            break;
        case WRITE_VALUE:
            trace.info(textWriteInt);
            switch (id) {
            case 814:
                trace.info(textSetSuspendMode);
                m_stub->responseWriteInt(3, m_key, 0);
                break;
            case 800:
                trace.info(textSetOpticalDropDown);
                m_stub->responseWriteInt(3, m_key, 0);
                break;
            case 804:
                trace.info(textStoreOpticalDropDown);
                m_stub->responseWriteInt(3, m_key, 0);
                break;
            default:
                trace.warning(textNotInSwitch, id);
                m_stub->responseWriteInt(3, m_key, 5);
                break;
            }
            break;
        default:
            trace.warning(textUnknownResponse);
            break;
        }
    }
    resetRequest();
}
