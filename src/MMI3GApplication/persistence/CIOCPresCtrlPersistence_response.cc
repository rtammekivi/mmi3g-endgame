/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11SIOCRequestC1Ev=0x09078d98 _ZN11SIOCRequestD1Ev=0x09078d6c _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataC1Ei=0x08386b84 _ZN16CPersistenceDataD1Ev=0x0835cd58 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CDiagBusDataC1ERKS_=0x0807d454 _ZN12CDiagBusDataD1Ev=0x0807d524 _ZN15CDataSetEntriesC1ERKS_=0x0890e70c _ZN15CDataSetEntriesD1Ev=0x0890e270 memcpy=0x08049910 */
#include "CIOCPresCtrlDevices.h"
#include "CIOCPresCtrlVersions.h"

extern "C" void *memcpy(void *, const void *, unsigned);

struct SDataSetEntry {
    unsigned short m_offset;
    unsigned short m_length;
    unsigned char m_value;
    char m_5;
};

class CDataSetEntries {
public:
    CDataSetEntries(const CDataSetEntries &other);
    ~CDataSetEntries();
    SDataSetEntry &at(int index) __asm__("FUN_0890f0b0");

private:
    int m_count;
    int m_capacity;
    SDataSetEntry *m_data;
    SDataSetEntry m_default;
};

class CPersistenceDefaults {
public:
    static CPersistenceDefaults *instance() __asm__("FUN_0907a2d4");
    CDataSetEntries &dataSet(unsigned id) __asm__("FUN_09079504");
};

class CPersistenceResponse : public CPersistenceAccess {
public:
    const CWordAttribute &id() const { return m_id; }
    const CDataAttribute &data() const { return m_data; }

private:
    int m_4[105];
    CWordAttribute m_id;
    CDataAttribute m_data;
};

void traceDump(CHBTrace *trace, const unsigned char *bytes, int size) __asm__("FUN_08079834");

extern const CHBTraceInfo traceResponse __asm__("d_09d03b5c");
extern const char textPending[] __asm__("s_096c720c");
extern const char textTrue[] __asm__("s_096c5dc0");
extern const char textFalse[] __asm__("s_096c5dc8");
extern const char textYes[] __asm__("s_096c725c");
extern const char textNo[] __asm__("s_096c7260");
extern const char textUnexpected[] __asm__("s_096c7264");
extern const char textExpected[] __asm__("s_096c72d0");
extern const char textError[] __asm__("s_096c72f4");
extern const char textUnknownType[] __asm__("s_096c732c");
extern const char textErrorValue[] __asm__("s_096c4c1c");
extern const char textTooLong[] __asm__("s_096c736c");
extern const char textReadInt[] __asm__("s_096c73b8");
extern const char textGetCountryVariant[] __asm__("s_096c73dc");
extern const char textGetSteeringWheel[] __asm__("s_096c7464");
extern const char textGetVehicleDerivat[] __asm__("s_096c74c8");
extern const char textGetConfigurationLine[] __asm__("s_096c7520");
extern const char textGetModelLine[] __asm__("s_096c7580");
extern const char textGetDisplayCount[] __asm__("s_096c75dc");
extern const char textGetMicrophone[] __asm__("s_096c763c");
extern const char textGetDeviceList[] __asm__("s_096c7698");
extern const char textGetExtDeviceList[] __asm__("s_096c76c8");
extern const char textGetFunctionList[] __asm__("s_096c76f0");
extern const char textGetProtocolSwitch[] __asm__("s_096c7718");
extern const char textGetDataSet[] __asm__("s_096c7744");
extern const char textGetWord[] __asm__("s_096c7760");
extern const char textGetByte[] __asm__("s_096c779c");
extern const char textGetFlag[] __asm__("s_096c77f4");
extern const char textGetBemTimer[] __asm__("s_096c7844");
extern const char textGetMultimediaLock[] __asm__("s_096c7870");
extern const char textBadMultimediaLock[] __asm__("s_096c78a8");
extern const char textGetWatchdog[] __asm__("s_096c7920");
extern const char textBadRegionCode[] __asm__("s_096c7950");
extern const char textGetRegionCode[] __asm__("s_096c79ac");
extern const char textGetProdMode[] __asm__("s_096c7a08");
extern const char textGetAmiAux[] __asm__("s_096c7a3c");
extern const char textReadIntNotInSwitch[] __asm__("s_096c7a70");
extern const char textResponseReadInt[] __asm__("s_096c7ac0");
extern const char textWriteInt[] __asm__("s_096c7b00");
extern const char textSetCountryVariant[] __asm__("s_096c7b20");
extern const char textSetAmiAux[] __asm__("s_096c7b88");
extern const char textSetSteeringWheel[] __asm__("s_096c7bdc");
extern const char textSetVehicleDerivat[] __asm__("s_096c7c24");
extern const char textSetConfigurationLine[] __asm__("s_096c7c5c");
extern const char textSetModelLine[] __asm__("s_096c7c9c");
extern const char textSetDisplayCount[] __asm__("s_096c7cdc");
extern const char textSetMicrophone[] __asm__("s_096c7d20");
extern const char textSetOther[] __asm__("s_096c7d5c");
extern const char textSetDeviceList[] __asm__("s_096c7d74");
extern const char textSetExtDeviceList[] __asm__("s_096c7da4");
extern const char textSetFunctionList[] __asm__("s_096c7dcc");
extern const char textSetProtocolSwitch[] __asm__("s_096c7df4");
extern const char textSetDataSet[] __asm__("s_096c7e20");
extern const char textWriteIntNotInSwitch[] __asm__("s_096c7e3c");
extern const char textResponseWriteInt[] __asm__("s_096c7e84");
extern const char textReadString[] __asm__("s_096c7eb8");
extern const char textGetSparePartNumber[] __asm__("s_096c7edc");
extern const char textNoData[] __asm__("s_096c7f10");
extern const char textGetString[] __asm__("s_096c7f24");
extern const char textReadStringNotInSwitch[] __asm__("s_096c7f44");
extern const char textEmpty[] __asm__("s_096c7f8c");
extern const char textResponseReadString[] __asm__("s_096c7f90");
extern const char textResponseWriteString[] __asm__("s_096c7fd0");
extern const char textGetCarMenu[] __asm__("s_096c8008");
extern const char textCount[] __asm__("s_096c8028");
extern const char textValue[] __asm__("s_096c8030");
extern const char textBadCrc[] __asm__("s_096c8048");
extern const char textBadLength[] __asm__("s_096c80b8");
extern const char textWrongId[] __asm__("s_096c8134");
extern const char textSetRepairShopCode[] __asm__("s_096c8178");

void CIOCPresCtrlPersistence::processResponse(const CHBLogDevInfoEvent *, int error)
{
    CHBTrace trace(&traceResponse);
    unsigned short id = static_cast<CPersistenceResponse *>(m_device->access())->id().value();
    trace.info(textPending, id, (unsigned short)m_id, m_key, m_operation == 0 ? textTrue : textFalse);
    if ((m_operation == 0 || (unsigned short)m_id != id) && error == 0) {
        do {
            trace.warning(textUnexpected, id, m_operation == 0 ? textYes : textNo, (unsigned short)m_id);
        } while (0);
        return;
    }
    trace.info(textExpected);
    stopTimer(RESPONSE_TIMER);
    if (error != 0) {
        trace.warning(textError);
        if (error == 9) {
            SIOCRequest request;
            request.m_key = m_key;
            request.m_id = (unsigned short)m_id;
            switch (m_operation) {
            case 1:
            case 3:
            case 5:
                request.m_type = READ_REQUEST;
                break;
            case 2:
                request.m_value = m_value;
                request.m_type = WRITE_REQUEST;
                break;
            case 4:
                request.m_text = m_text;
                request.m_type = WRITE_REQUEST;
                break;
            case 6:
                request.m_data = m_data;
                request.m_type = WRITE_REQUEST;
                break;
            default:
                trace.error(textUnknownType);
                break;
            }
            m_queue.insert(0, 1, request);
            startTimer(0, 200);
        } else {
            switch (m_operation) {
            case 1:
                m_stub->responseReadInt(3, m_key, 0x7fffffff, error);
                break;
            case 2:
                m_stub->responseWriteInt(3, m_key, error);
                break;
            case 3:
                m_stub->responseReadString(3, m_key, textErrorValue, error);
                break;
            case 4:
                m_stub->responseWriteString(3, m_key, error);
                break;
            case 5: {
                CPersistenceData data;
                m_stub->responseReadBuffer(3, m_key, data, error);
                break;
            }
            case 6:
                m_stub->responseWriteBuffer(3, m_key, error);
                break;
            default:
                trace.error(textUnknownType);
                break;
            }
        }
    } else {
        m_12c = 0;
        CDiagBusData stream(static_cast<CPersistenceResponse *>(m_device->access())->data().value());
        unsigned char length = stream.size();
        unsigned char bytes[128];
        if ((signed char)length >= 0) {
            stream.source().read(bytes, length);
            if (trace.isEnabled(8))
                traceDump(&trace, bytes, length);
        } else {
            trace.warning(textTooLong, length);
            sendResponseError(7);
            finishResponse();
            return;
        }
        switch (m_operation) {
        case 1: {
            trace.info(textReadInt);
            int value;
            switch (id) {
            case 0x14:
                m_countryVariant = bytes[0];
                value = m_countryVariant;
                trace.info(textGetCountryVariant, value, m_countryVariant, bytes[0]);
                break;
            case 0x15:
                m_steeringWheel = bytes[0];
                value = m_steeringWheel;
                trace.info(textGetSteeringWheel, value, m_steeringWheel, bytes[0]);
                break;
            case 0x16:
                m_vehicleDerivat = bytes[0];
                value = m_vehicleDerivat;
                trace.info(textGetVehicleDerivat, value, m_vehicleDerivat, bytes[0]);
                break;
            case 0x17:
                m_configurationLine = bytes[0];
                value = m_configurationLine;
                trace.info(textGetConfigurationLine, value, m_configurationLine, bytes[0]);
                break;
            case 0x18:
                m_modelLine = bytes[0];
                value = m_modelLine;
                trace.info(textGetModelLine, value, m_modelLine, bytes[0]);
                break;
            case 0x1d:
                m_displayCount = bytes[0];
                value = m_displayCount;
                trace.info(textGetDisplayCount, value, m_displayCount, bytes[0]);
                break;
            case 0x1e:
                m_microphone = bytes[0];
                value = m_microphone;
                trace.info(textGetMicrophone, value, m_microphone, bytes[0]);
                break;
            case 0x19:
                m_pendingReads[DEVICE_LIST] = 0;
                processResponseDeviceList(bytes);
                trace.info(textGetDeviceList);
                return;
            case 0x1a:
                m_pendingReads[EXT_DEVICE_LIST] = 0;
                processResponseExtDeviceList(bytes);
                trace.info(textGetExtDeviceList);
                return;
            case 0x1b:
                m_pendingReads[FUNCTION_LIST] = 0;
                processResponseFunctionList(bytes);
                trace.info(textGetFunctionList);
                return;
            case 0x1c:
                m_pendingReads[PROTOCOL_SWITCH] = 0;
                processResponseProtocolSwitch(bytes);
                trace.info(textGetProtocolSwitch);
                return;
            case 0x31:
                processResponseDataSetReadInt(bytes);
                trace.info(textGetDataSet);
                return;
            case 0x21:
                value = bytes[0] | bytes[1] << 8;
                trace.info(textGetWord, value);
                break;
            case 0x23:
            case 0x24:
                value = bytes[0];
                trace.info(textGetByte, value);
                break;
            case 0x2e:
            case 0x2f:
                value = bytes[0];
                trace.info(textGetFlag, value);
                break;
            case 0x30:
                value = bytes[0] | bytes[1] << 8 | bytes[2] << 16 | bytes[3] << 24;
                trace.info(textGetBemTimer, value);
                break;
            case 0x3b:
                value = bytes[1];
                trace.info(textGetMultimediaLock, value);
                if (bytes[0] != 0 || bytes[1] > 3) {
                    trace.warning(textBadMultimediaLock, bytes[0], bytes[1]);
                    m_stub->responseReadInt(3, m_key, 0x7fffffff, 5);
                    finishResponse();
                    return;
                }
                break;
            case 0x38:
                value = bytes[0];
                trace.info(textGetWatchdog, value);
                break;
            case 0x39:
                value = bytes[0];
                if (bytes[0] > 5) {
                    trace.error(textBadRegionCode, value);
                    m_stub->responseReadInt(3, m_key, 0x7fffffff, 5);
                    finishResponse();
                    return;
                }
                trace.info(textGetRegionCode, value);
                break;
            case 0x3c:
                value = bytes[0];
                trace.info(textGetProdMode, value);
                break;
            case 0x1f:
                value = bytes[0];
                trace.info(textGetAmiAux, value);
                break;
            default:
                trace.warning(textReadIntNotInSwitch, id);
                m_stub->responseReadInt(3, m_key, 0x7fffffff, 5);
                finishResponse();
                return;
            }
            trace.info(textResponseReadInt, m_key, value);
            m_stub->responseReadInt(3, m_key, value, 0);
            break;
        }
        case 2:
            trace.info(textWriteInt);
            switch (id) {
            case 0x114:
                trace.info(textSetCountryVariant, m_countryVariant);
                break;
            case 0x11f:
                trace.info(textSetAmiAux);
                break;
            case 0x115:
                trace.info(textSetSteeringWheel, m_steeringWheel);
                break;
            case 0x116:
                trace.info(textSetVehicleDerivat, m_vehicleDerivat);
                break;
            case 0x117:
                trace.info(textSetConfigurationLine, m_configurationLine);
                break;
            case 0x118:
                trace.info(textSetModelLine, m_modelLine);
                break;
            case 0x11d:
                trace.info(textSetDisplayCount, m_displayCount);
                break;
            case 0x11e:
                trace.info(textSetMicrophone, m_microphone);
                break;
            case 0x121:
            case 0x123:
            case 0x124:
            case 0x12e:
            case 0x12f:
            case 0x130:
            case 0x138:
            case 0x139:
            case 0x13b:
            case 0x13c:
                trace.info(textSetOther);
                break;
            case 0x119:
                trace.info(textSetDeviceList);
                confirmDeviceList();
                return;
            case 0x11a:
                trace.info(textSetExtDeviceList);
                confirmExtDeviceList();
                return;
            case 0x11b:
                trace.info(textSetFunctionList);
                confirmFunctionList();
                return;
            case 0x11c:
                trace.info(textSetProtocolSwitch);
                confirmProtocolSwitch();
                return;
            case 0x131:
                trace.info(textSetDataSet);
                processResponseWriteInt(bytes);
                return;
            default:
                trace.warning(textWriteIntNotInSwitch, id);
                m_stub->responseWriteInt(3, m_key, 5);
                finishResponse();
                return;
            }
            trace.info(textResponseWriteInt, m_key);
            m_stub->responseWriteInt(3, m_key, 0);
            break;
        case 3: {
            trace.info(textReadString);
            CHBString text;
            switch (id) {
            case 6: {
                char buffer[129];
                memcpy(buffer, bytes, length);
                buffer[length] = 0;
                text = buffer;
                trace.info(textGetSparePartNumber, text.text());
                break;
            }
            case 3:
            case 10:
            case 0x22:
            case 0x25: {
                int printable = 1;
                for (unsigned char i = 0; i < length; ++i) {
                    if (bytes[i] == 0)
                        break;
                    if (bytes[i] < 0x20) {
                        printable = 0;
                        break;
                    }
                }
                if (printable) {
                    char buffer[129];
                    memcpy(buffer, bytes, length);
                    buffer[length] = 0;
                    text = buffer;
                } else {
                    text = textNoData;
                }
                trace.info(textGetString, text.text());
                break;
            }
            default:
                trace.warning(textReadStringNotInSwitch, id);
                m_stub->responseReadString(3, m_key, textEmpty, 5);
                return;
            }
            trace.info(textResponseReadString, m_key, text.text());
            m_stub->responseReadString(3, m_key, text, 0);
            break;
        }
        case 4:
            trace.info(textResponseWriteString, m_key);
            m_stub->responseWriteString(3, m_key, 0);
            break;
        case 5:
            switch (id) {
            case 0x31:
                processResponseDataSetReadBuffer(bytes, length);
                break;
            case 7:
            case 8:
            case 15: {
                CPersistenceData data(length);
                data.insert(0, length, (const char *)bytes);
                m_stub->responseReadBuffer(3, m_key, data, 0);
                break;
            }
            case 0x40: {
                trace.info(textGetCarMenu);
                CDataSetEntries defaults(CPersistenceDefaults::instance()->dataSet(1));
                CPersistenceData data(length / 3);
                if (length % 3 == 0) {
                    trace.info(textCount, length);
                    for (unsigned char i = 0; i < length / 3; ++i) {
                        const unsigned char *entry = bytes + i * 3;
                        unsigned short crc = entry[2] | entry[1] << 8;
                        if (crc == getCRC16(0xffff, entry, 1)) {
                            data.append(entry[0]);
                            trace.info(textValue, i, entry[0]);
                        } else {
                            data.append(defaults.at(0).m_value);
                            trace.warning(textBadCrc, i, defaults.at(0).m_value);
                        }
                    }
                } else {
                    trace.warning(textBadLength, length);
                    for (unsigned char i = 0; i < 26; ++i)
                        data.append(defaults.at(0).m_value);
                }
                m_stub->responseReadBuffer(3, 0x110012LL, data, 0);
                break;
            }
            default:
                trace.warning(textWrongId);
                break;
            }
            break;
        case 6:
            switch (id) {
            case 0x131:
                processResponseDataSetWriteBuffer(bytes, length);
                break;
            case 0x10f:
                trace.info(textSetRepairShopCode);
                m_stub->responseWriteBuffer(3, m_key, 0);
                break;
            default:
                trace.warning(textWrongId);
                break;
            }
            break;
        default:
            trace.error(textUnknownType);
            break;
        }
    }
    finishResponse();
}
