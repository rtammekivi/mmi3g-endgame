/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataD1Ev=0x0835cd58 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CDiagBusDataC1ERKS_=0x0807d454 _ZN12CDiagBusDataD1Ev=0x0807d524 */
#include "CIOCPresCtrlDevices.h"
#include "CIOCPresCtrlVersions.h"

extern const CHBTraceInfo traceResponseLin __asm__("d_09d03dcc");
extern const char textError[] __asm__("s_096c98c0");
extern const char textUnknownType[] __asm__("s_096c98c8");
extern const char textWriteInt[] __asm__("s_096c9900");
extern const char textResetTemperature[] __asm__("s_096c991c");
extern const char textNotInSwitch[] __asm__("s_096c9934");
extern const char textReadString[] __asm__("s_096c997c");
extern const char textCharData[] __asm__("s_096c9998");
extern const char textUnequalIds[] __asm__("s_096c99a8");
extern const char textIdData[] __asm__("s_096c99e0");
extern const char textTooLongStream[] __asm__("s_096c99fc");
extern const char textTooLong[] __asm__("s_096c9a40");
extern const char textReadBuffer[] __asm__("s_096c9a4c");
extern const char textByte[] __asm__("s_096c9a68");
extern const char *const logPrefix __asm__("d_09a50338");
extern const char *const logName __asm__("d_09a50334");

class CLinResponse : public CLinAccess {
public:
    const CWordAttribute &id() const { return m_id; }
    const CDataAttribute &data() const { return m_data; }

private:
    int m_4[105];
    CWordAttribute m_id;
    CDataAttribute m_data;
};

void CIOCPresCtrlLinDevices::processResponseLin(const CHBLogDevInfoEvent *, int error)
{
    CHBTrace trace(&traceResponseLin);
    unsigned result = error;
    if (result != 0) {
        switch (m_operation) {
        case WRITE_VALUE:
            m_stub->responseWriteInt(3, m_key, error);
            break;
        case READ_STRING:
            m_stub->responseReadString(3, m_key, textError, error);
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
        unsigned short id = static_cast<CLinResponse *>(m_device->access())->id().value();
        long long key = 0x10000 | id;
        CDiagBusData stream(static_cast<CLinResponse *>(m_device->access())->data().value());
        switch (m_operation) {
        case WRITE_VALUE:
            trace.info(textWriteInt, logPrefix, logName);
            if (id == 36) {
                trace.info(textResetTemperature);
                m_stub->responseWriteInt(3, m_key, result);
            } else {
                trace.warning(textNotInSwitch, id);
                m_stub->responseWriteInt(3, m_key, 5);
            }
            break;
        case READ_STRING: {
            trace.info(textReadString, logPrefix, logName);
            CHBString text;
            unsigned char length = stream.size();
            if (length <= 13) {
                char bytes[16];
                stream.source().read(bytes, length);
                bytes[length] = result;
                trace.info(textCharData, bytes);
                CHBString value(bytes);
                if (key != m_key)
                    trace.error(textUnequalIds);
                if (trace.isEnabled(64))
                    trace.debug(textIdData, key, value.text());
                m_stub->responseReadString(3, key, value, result);
            } else {
                trace.error(textTooLongStream);
                m_stub->responseReadString(3, key, textTooLong, 7);
            }
            break;
        }
        case READ_BUFFER: {
            trace.info(textReadBuffer, logPrefix, logName);
            CPersistenceData data;
            unsigned char length = stream.size();
            if (length > 13 || length != (unsigned char)m_received + (unsigned char)m_expected) {
                trace.error(textTooLongStream);
                m_stub->responseReadBuffer(3, key, data, 7);
            } else {
                char bytes[16];
                stream.source().read(bytes, length);
                for (unsigned char i = m_expected; i < length; ++i) {
                    data.append(bytes[i]);
                    trace.info(textByte, i, bytes[i]);
                }
                if (key != m_key)
                    trace.error(textUnequalIds);
                m_stub->responseReadBuffer(3, key, data, 0);
            }
            break;
        }
        default:
            trace.error(textUnknownType);
            break;
        }
    }
    resetRequest();
}
