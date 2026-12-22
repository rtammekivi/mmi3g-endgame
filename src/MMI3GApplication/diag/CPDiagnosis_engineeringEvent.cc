/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN13CDiagTelegramC1Ev=0x08fd61bc _ZN13CDiagTelegramD1Ev=0x086f1f08 _ZN12CDiagMessageC1EiijiiP13CDiagTelegram=0x08fd716c */
#include "CHBTrace.h"

#pragma interface

extern const CHBTraceInfo s_engineeringTrace __asm__("d_09cf5ba4");
extern const char s_engineeringEvent[] __asm__("s_095d17d8");
extern const char s_response[] __asm__("s_095d1820");
extern const char s_keyIndex[] __asm__("s_095d1840");
extern const char s_dataLength[] __asm__("s_095d1854");
extern const char s_dataByte[] __asm__("s_095d1868");
extern const char s_variableType[] __asm__("s_095d187c");
extern const char s_operation[] __asm__("s_095d1888");
extern const char s_errorId[] __asm__("s_095d1894");
extern const char s_unexpected[] __asm__("s_095d18a4");

class CDiagStream {
public:
    int size() const { return m_size; }
    const unsigned char *data() const __asm__("FUN_0807d964");
    int m_0[4];
    int m_size;
    int m_14;
};

class CDiagTelegram {
public:
    CDiagTelegram();
    ~CDiagTelegram();
    void append(int size, const void *data) __asm__("FUN_08fd6e2c");
    void appendNumber(unsigned value) __asm__("FUN_08fd6fe4");
    void appendWord(int value) __asm__("FUN_08fd701c");
    void appendShort(unsigned short value) __asm__("FUN_08fd7054");
    void appendByte(unsigned char value) __asm__("FUN_08fd70c4");
    int m_0[14];
};

class CDiagMessage {
public:
    CDiagMessage(int operation, int scope, unsigned key, int function, int type, CDiagTelegram *telegram);
    void setError() __asm__("FUN_086f16fc");
    int m_0[7];
};

struct CDiagDescriptor {
    int variableType() __asm__("FUN_086f1790");
    int operation() __asm__("FUN_086f1780");
};

struct CDiagFunctions {
    int find(const int &key) __asm__("FUN_086f30bc");
    CDiagDescriptor *at(int index) __asm__("FUN_086f2734");
    void remove(int index) __asm__("FUN_086f31a8");
    int m_0[4];
};

struct CLockSubject {
    const int &key() const { return m_key; }
    int m_0[27];
    int m_key;
    CDiagStream m_stream;
};

struct CSPPersistenceEngineeringNotificationEvent {
    int m_0[7];
    unsigned m_id;
};

struct CPDiagnosis {
    void processEvent(const CSPPersistenceEngineeringNotificationEvent &event) __asm__("FUN_086f31d0");
    void send(CDiagMessage *message) __asm__("FUN_08fd3a88");
    int m_0[60];
    CLockSubject *m_lock;
    int m_f4[3];
    CDiagFunctions m_functions;
};

void CPDiagnosis::processEvent(const CSPPersistenceEngineeringNotificationEvent &event)
{
    CHBTrace trace(&s_engineeringTrace);
    trace.info(s_engineeringEvent);
    if (event.m_id == 0x80000000u) {
        trace.info(s_response);
        int key = m_lock->key();
        int index = m_functions.find(key);
        trace.info(s_keyIndex, key, index);
        if (index > -1) {
            unsigned length = m_lock->m_stream.size();
            trace.info(s_dataLength, length);
            const unsigned char *data = m_lock->m_stream.data();
            if (trace.isEnabled(8)) {
                for (unsigned char i = 0; (i < length) & (i < 20); i++)
                    trace.info(s_dataByte, i, data[i]);
            }
            CDiagDescriptor *descriptor = m_functions.at(index);
            int type = descriptor->variableType();
            trace.info(s_variableType, type);
            int operation = descriptor->operation();
            trace.info(s_operation, operation);
            CDiagTelegram telegram;
            int isFailed = 0;
            switch (type) {
            case 6:
            case 7: {
                int value;
                if (length == 0) {
                    if (operation == 1)
                        break;
                    isFailed = 1;
                    value = -1;
                } else if (length == 1) {
                    value = data[0];
                } else if (length == 2) {
                    value = data[0] << 8 | data[1];
                } else if (length == 3) {
                    value = data[0] << 16 | data[1] << 8 | data[2];
                } else {
                    value = data[0] << 24 | data[1] << 16 | data[2] << 8 | data[3];
                }
                telegram.appendNumber(value);
                break;
            }
            case 4:
            case 5: {
                unsigned short value;
                if (length == 0) {
                    if (operation == 1)
                        break;
                    isFailed = 1;
                    value = 0xffff;
                } else if (length == 1) {
                    value = data[0];
                } else {
                    value = data[0] << 8 | data[1];
                }
                telegram.appendShort(value);
                break;
            }
            case 1:
            case 2: {
                unsigned char value;
                if (length == 0) {
                    if (operation == 1)
                        break;
                    isFailed = 1;
                    value = 255;
                } else {
                    value = data[0];
                }
                telegram.appendByte(value);
                break;
            }
            default:
                telegram.append(length, data);
                break;
            }
            m_functions.remove(index);
            CDiagMessage message(operation, 201, key, -99, type, &telegram);
            if (isFailed == 1)
                message.setError();
            send(&message);
        } else if (m_lock->m_stream.size() == 2) {
            int errorId = -1;
            int notFound = -1;
            switch (key) {
            case 0xfff001:
            case 0xfff002:
            case 0xfff003:
            case 0xfff004:
            case 0xffffff:
            case 0x3fff001:
            case 0x3fff002:
            case 0x3fff003:
            case 0x3fff004:
            case 0x3fff005:
            case 0x3fff006:
            case 0x5ff0300:
            case 0x5ff0301:
            case 0x5ff0302:
            case 0x5ff0303:
            case 0x5ff0304:
            case 0x5ff0305:
            case ~0xf6000ffe:
            case ~0xf6000ffd:
            case ~0xf6000ffc:
            case ~0xf6000ffb:
            case ~0xf6000ffa:
            case 0xafff001:
            case 0xafff002:
            case 0xafff003:
            case 0xafff004:
            case 0xaffffff:
                errorId = key & 0xffff0000;
                break;
            }
            if (errorId != -1) {
                const unsigned char *data = m_lock->m_stream.data();
                errorId |= data[1] | data[0] << 8;
                trace.info(s_errorId, errorId);
                int errorIndex = m_functions.find(errorId);
                if (errorIndex > notFound) {
                    CDiagDescriptor *descriptor = m_functions.at(errorIndex);
                    int type = descriptor->variableType();
                    trace.info(s_variableType, type);
                    int operation = descriptor->operation();
                    trace.info(s_operation, operation);
                    CDiagTelegram telegram;
                    unsigned char bytes[4];
                    unsigned id = key;
                    unsigned high = id >> 16;
                    bytes[0] = high >> 8;
                    bytes[1] = high;
                    bytes[2] = id >> 8;
                    bytes[3] = id;
                    telegram.append(4, bytes);
                    m_functions.remove(errorIndex);
                    CDiagMessage message(operation, 201, errorId, -99, type, &telegram);
                    message.setError();
                    send(&message);
                }
            }
        }
    } else if (trace.isEnabled(64)) {
        trace.debug(s_unexpected, event.m_id);
    }
}
