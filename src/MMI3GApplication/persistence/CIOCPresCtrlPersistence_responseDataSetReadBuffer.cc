/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/persistence */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11SIOCRequestC1Ev=0x09078d98 _ZN11SIOCRequestD1Ev=0x09078d6c _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataD1Ev=0x0835cd58 _ZN9CHBStringC1Ej=0x08079034 _ZN9CHBStringD1Ev=0x08077774 _ZN15CDataSetEntriesC1Ev=0x0890e04c _ZN15CDataSetEntriesC1ERKS_=0x0890e70c _ZN15CDataSetEntriesD1Ev=0x0890e270 _Znaj=0x0807e760 _ZdaPv=0x0807e79c memset=0x0804b7cc atexit=0x0804bfac __tcf_0=0x0890e1ec __tcf_1=0x0890e350 __tcf_2=0x0890e36c __tcf_3=0x0890e388 _ZGVZN23CIOCPresCtrlPersistence32processResponseDataSetReadBufferEPKhiE6buffer=0x09d03c1c _ZZN23CIOCPresCtrlPersistence32processResponseDataSetReadBufferEPKhiE6buffer=0x09d03c4c _ZGVZN23CIOCPresCtrlPersistence32processResponseDataSetReadBufferEPKhiE7request=0x09d03c14 _ZZN23CIOCPresCtrlPersistence32processResponseDataSetReadBufferEPKhiE7request=0x09d03c5c _ZGVZN23CIOCPresCtrlPersistence32processResponseDataSetReadBufferEPKhiE7request_0=0x09d03c0c _ZZN23CIOCPresCtrlPersistence32processResponseDataSetReadBufferEPKhiE7request_0=0x09d03c84 _ZGVZN23CIOCPresCtrlPersistence32processResponseDataSetReadBufferEPKhiE7request_1=0x09d03c04 _ZZN23CIOCPresCtrlPersistence32processResponseDataSetReadBufferEPKhiE7request_1=0x09d03cac */
#include "CIOCPresCtrlDevices.h"

extern "C" void *memset(void *, int, unsigned);

struct SDataSetEntry {
    unsigned short m_offset;
    unsigned short m_length;
    unsigned char m_value;
    char m_5;
};

class CDataSetEntries {
public:
    CDataSetEntries();
    CDataSetEntries(const CDataSetEntries &other);
    ~CDataSetEntries();
    CDataSetEntries &operator=(const CDataSetEntries &other) __asm__("FUN_0890fc68");
    SDataSetEntry &at(int index) __asm__("FUN_0890f0b0");
    int size() const { return m_count; }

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

extern const CHBTraceInfo traceResponseDataSetReadBuffer __asm__("d_09d03a0c");
extern const char sourceFileName[] __asm__("s_096c303c");
extern const char textSimpleBuffer[] __asm__("s_096c4aa0");
extern const char textIdLength[] __asm__("s_096c4ad0");
extern const char textFirstLast[] __asm__("s_096c524c");
extern const char textCrcOk[] __asm__("s_096c5288");
extern const char textResponseFor[] __asm__("s_096c5290");
extern const char textByte[] __asm__("s_096c52ac");
extern const char textDifferentCrc[] __asm__("s_096c52bc");
extern const char textNotPossible[] __asm__("s_096c534c");
extern const char textByteHex[] __asm__("s_096c53a0");
extern const char textWrongLength[] __asm__("s_096c53b4");
extern const char textDtcp[] __asm__("s_096c5428");
extern const char textDtcpCrc[] __asm__("s_096c5444");
extern const char textReplaced[] __asm__("s_096c54f8");
extern const char textNotAll[] __asm__("s_096c5580");
extern const char textFblock[] __asm__("s_096c55b4");
extern const char textFblockCrc[] __asm__("s_096c55d8");
extern const char textLanguages[] __asm__("s_096c5694");
extern const char textLanguagesCrc[] __asm__("s_096c56c8");
extern const char textWrongId[] __asm__("s_096c5794");

void CIOCPresCtrlPersistence::processResponseDataSetReadBuffer(const unsigned char *data, int size)
{
    CHBTrace trace(&traceResponseDataSetReadBuffer);
    if (!data)
        hbAssertFailed(5418, sourceFileName);
    static CPersistenceData buffer;
    buffer.resize(0, 0);
    switch (data[0]) {
    case 0:
    case 1:
    case 3:
    case 33:
    case 35:
    case 36:
    case 39:
    case 40: {
        trace.info(textSimpleBuffer, data[0]);
        if (trace.isEnabled(64)) {
            char id = data[0];
            trace.debug(textIdLength, persistenceKey(id), dataSetLength(id));
        }
        short total = size;
        int expected = dataSetLength(data[0]) + 5;
        if (total == expected) {
            unsigned short received = data[size - 1] | (data[size - 2] << 8);
            const unsigned char *payload = data + 5;
            int length = size - 7;
            unsigned short crc = getCRC16(0xffff, payload, length);
            trace.info(textFirstLast, *payload, data[size - 3], length);
            if (received == crc) {
                trace.info(textCrcOk);
                buffer.insert(0, length, (const char *)payload);
                if (trace.isEnabled(8)) {
                    trace.info(textResponseFor, data[0]);
                    unsigned short count = buffer.size();
                    for (unsigned short i = 0; i < count; i++)
                        trace.info(textByte, i, (unsigned char)buffer.at(i));
                }
                m_stub->responseReadBuffer(3, persistenceKey(data[0]), buffer, 0);
                if (data[0] == 1) {
                    for (unsigned char i = 0; i < 6; i++) {
                        m_engineeringData[i] = buffer.at(i);
                        m_stub->responseReadInt(3, 0x140033 + i, m_engineeringData[i], 0);
                    }
                    m_engineeringState = 3;
                }
            } else {
                trace.warning(textDifferentCrc, received, crc);
                CDataSetEntries entries;
                int count;
                int withCrc = 1;
                char *bytes;
                switch (data[0]) {
                case 0:
                    entries = CPersistenceDefaults::instance()->dataSet(2);
                    count = 22;
                    bytes = new char[22];
                    break;
                case 1:
                    entries = CPersistenceDefaults::instance()->dataSet(3);
                    count = 6;
                    bytes = new char[6];
                    m_engineeringData[0] = 4;
                    m_engineeringData[1] = 3;
                    m_engineeringData[2] = 60;
                    m_engineeringData[3] = 30;
                    m_engineeringData[4] = 10;
                    m_engineeringData[5] = 15;
                    for (unsigned char i = 0; i < 6; i++)
                        m_stub->responseReadInt(3, 0x140033 + i, m_engineeringData[i], 0);
                    m_engineeringState = 0;
                    break;
                case 39:
                    entries = CPersistenceDefaults::instance()->dataSet(14);
                    count = 6;
                    bytes = new char[6];
                    break;
                case 3:
                    entries = CPersistenceDefaults::instance()->dataSet(5);
                    count = 3;
                    bytes = new char[3];
                    break;
                case 33:
                    entries = CPersistenceDefaults::instance()->dataSet(8);
                    count = 7;
                    bytes = new char[7];
                    break;
                case 35:
                    entries = CPersistenceDefaults::instance()->dataSet(10);
                    count = 12;
                    bytes = new char[12];
                    break;
                case 36:
                    entries = CPersistenceDefaults::instance()->dataSet(12);
                    count = 15;
                    bytes = new char[15];
                    break;
                case 40:
                    withCrc = 0;
                    entries = CPersistenceDefaults::instance()->dataSet(11);
                    count = 2;
                    bytes = new char[2];
                    break;
                default:
                    trace.error(textNotPossible);
                    return;
                }
                for (unsigned short i = 0; i < entries.size(); i++)
                    memset(bytes + entries.at(i).m_offset, entries.at(i).m_value, entries.at(i).m_length);
                buffer.insert(0, count, bytes);
                if (withCrc == 1) {
                    buffer.append(data[size - 4]);
                    buffer.append(data[size - 3]);
                }
                if (trace.isEnabled(8)) {
                    for (unsigned short i = 0; i < buffer.size(); i++)
                        trace.info(textByteHex, i, buffer.at(i));
                }
                m_stub->responseReadBuffer(3, persistenceKey(data[0]), buffer, 0);
                delete[] bytes;
            }
        } else {
            trace.warning(textWrongLength, size, expected);
            m_stub->responseReadBuffer(3, persistenceKey(data[0]), buffer, 4);
        }
        break;
    }
    case 2:
        trace.info(textDtcp);
        m_deviceData.insert(m_deviceData.size(), size - 5, (const char *)data + 5);
        if (m_deviceData.size() == 405) {
            unsigned short received = data[size - 1] | (data[size - 2] << 8);
            if (trace.isEnabled(8)) {
                for (unsigned short i = 0; i < m_deviceData.size(); i++)
                    trace.info(textByteHex, i, m_deviceData.at(i));
            }
            m_deviceData.removeLast();
            m_deviceData.removeLast();
            unsigned short crc = m_deviceData.crc();
            if (received == crc) {
                trace.info(textCrcOk);
                m_stub->responseReadBuffer(3, 0x140022, m_deviceData, 0);
                m_deviceData.resize(0, 0);
            } else {
                trace.warning(textDtcpCrc, received, crc);
                m_deviceData.resize(0, 0);
                CDataSetEntries entries(CPersistenceDefaults::instance()->dataSet(4));
                char *bytes = new char[401];
                for (unsigned short i = 0; i < entries.size(); i++)
                    memset(bytes + entries.at(i).m_offset, entries.at(i).m_value, entries.at(i).m_length);
                buffer.insert(0, 401, bytes);
                buffer.append(data[size - 4]);
                buffer.append(data[size - 3]);
                if (trace.isEnabled(8)) {
                    trace.warning(textReplaced);
                    for (unsigned short i = 0; i < buffer.size(); i++)
                        trace.info(textByteHex, i, buffer.at(i));
                }
                m_stub->responseReadBuffer(3, 0x140022, buffer, 0);
                delete[] bytes;
            }
        } else {
            trace.info(textNotAll);
            static SIOCRequest request;
            request.m_key = 0x140022;
            request.m_id = 49;
            request.m_type = READ_REQUEST;
            enqueue(request);
        }
        break;
    case 6:
        trace.info(textFblock);
        m_fblockData.insert(m_fblockData.size(), size - 5, (const char *)data + 5);
        if (m_fblockData.size() == 132) {
            unsigned short received = data[size - 1] | (data[size - 2] << 8);
            if (trace.isEnabled(8)) {
                for (unsigned short i = 0; i < m_fblockData.size(); i++)
                    trace.info(textByteHex, i, m_fblockData.at(i));
            }
            m_fblockData.removeLast();
            m_fblockData.removeLast();
            unsigned short crc = m_fblockData.crc();
            if (received == crc) {
                trace.info(textCrcOk);
                m_stub->responseReadBuffer(3, 0x140026, m_fblockData, 0);
                m_fblockData.resize(0, 0);
            } else {
                trace.warning(textFblockCrc, received, crc);
                m_fblockData.resize(0, 0);
                CDataSetEntries entries(CPersistenceDefaults::instance()->dataSet(7));
                char *bytes = new char[128];
                for (unsigned short i = 0; i < entries.size(); i++)
                    memset(bytes + entries.at(i).m_offset, entries.at(i).m_value, entries.at(i).m_length);
                buffer.insert(0, 128, bytes);
                buffer.append(data[size - 4]);
                buffer.append(data[size - 3]);
                if (trace.isEnabled(8)) {
                    trace.warning(textReplaced);
                    for (unsigned short i = 0; i < buffer.size(); i++)
                        trace.info(textByteHex, i, buffer.at(i));
                }
                m_stub->responseReadBuffer(3, 0x140026, buffer, 0);
                delete[] bytes;
            }
        } else {
            trace.info(textNotAll);
            static SIOCRequest request;
            request.m_key = 0x140026;
            request.m_id = 49;
            request.m_type = READ_REQUEST;
            enqueue(request);
        }
        break;
    case 37:
        trace.info(textLanguages);
        m_languageData.insert(m_languageData.size(), size - 5, (const char *)data + 5);
        if (m_languageData.size() == 325) {
            unsigned short received = data[size - 1] | (data[size - 2] << 8);
            if (trace.isEnabled(8)) {
                for (unsigned short i = 0; i < m_languageData.size(); i++)
                    trace.info(textByteHex, i, m_languageData.at(i));
            }
            m_languageData.removeLast();
            m_languageData.removeLast();
            unsigned short crc = m_languageData.crc();
            int result;
            if (received == crc) {
                trace.info(textCrcOk);
                result = 0;
            } else {
                trace.warning(textLanguagesCrc, received, crc);
                m_languageData.resize(0, 0);
                result = 5;
            }
            if (m_languageRequests & 1) {
                CPersistenceData languages;
                char name[6];
                name[5] = 0;
                CHBString text(5u);
                unsigned short offset = 1;
                unsigned char n = 0;
                if (m_languageData.m_count > 2)
                    n = (m_languageData.m_count - 3) / 5;
                unsigned char count = n;
                if (n != 0 && m_languageData.at(0) < n)
                    count = m_languageData.at(0);
                for (n = 0; n < count; n++, offset += 5) {
                    for (unsigned char k = 0; k < 5; k++)
                        name[k] = m_languageData.at(offset + k);
                    text = name;
                    languages.appendString(text);
                }
                languages.terminate();
                m_stub->responseReadBuffer(3, 0x14002f, languages, result);
            }
            if (((unsigned char)m_languageRequests >> 1) & 1)
                m_stub->responseReadBuffer(3, 0x14002b, m_languageData, result);
            m_languageRequests = 0;
            m_languageData.resize(0, 0);
        } else {
            trace.info(textNotAll);
            static SIOCRequest request;
            request.m_key = 0x14002b;
            request.m_id = 49;
            request.m_type = READ_REQUEST;
            enqueue(request);
        }
        break;
    default:
        trace.warning(textWrongId, data[0]);
        break;
    }
}
