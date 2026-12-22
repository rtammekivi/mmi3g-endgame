/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN13CDiagTelegramC1Ev=0x08fd61bc _ZN13CDiagTelegramD1Ev=0x086f1f08 _ZN12CDiagMessageC1EiijiiP13CDiagTelegram=0x08fd716c _ZN10CDiagBytesC1ERKS_=0x084442e8 _ZN10CDiagBytesD1Ev=0x0835cd58 _ZN12CDiagNumbersC1ERKS_=0x0831b288 _ZN12CDiagNumbersD1Ev=0x080728e0 */
#include "CHBString.h"
#include "CHBTrace.h"

#pragma interface

typedef __SIZE_TYPE__ size_t;
void *operator new[](size_t size);

extern const CHBTraceInfo s_persistenceTrace __asm__("d_09cf5bb0");
extern const char s_persistenceEvent[] __asm__("s_095d103c");
extern const char s_noProxy[] __asm__("s_095d1078");
extern const char s_keyFailed[] __asm__("s_095d10a4");
extern const char s_keyLow[] __asm__("s_095d10d4");
extern const char s_scopeFailed[] __asm__("s_095d10e4");
extern const char s_scopeSis[] __asm__("s_095d1118");
extern const char s_scopeEngineering[] __asm__("s_095d1128");
extern const char s_scopeEeprom[] __asm__("s_095d1140");
extern const char s_scopeIoc[] __asm__("s_095d1154");
extern const char s_scopeDatabase[] __asm__("s_095d1164");
extern const char s_scopeIrc[] __asm__("s_095d1178");
extern const char s_scopeRac[] __asm__("s_095d1188");
extern const char s_scopeNdr[] __asm__("s_095d1198");
extern const char s_unknownScope[] __asm__("s_095d11a8");
extern const char s_responseWriteInt[] __asm__("s_095d11c4");
extern const char s_responseReadInt[] __asm__("s_095d11ec");
extern const char s_responseWriteBuffer[] __asm__("s_095d1214");
extern const char s_responseReadBuffer[] __asm__("s_095d1240");
extern const char s_responseWriteString[] __asm__("s_095d126c");
extern const char s_responseReadString[] __asm__("s_095d1298");
extern const char s_responseWriteArray[] __asm__("s_095d12c4");
extern const char s_responseReadArray[] __asm__("s_095d12f0");
extern const char s_updateId[] __asm__("s_095d131c");
extern const char s_requestBusy[] __asm__("s_095d132c");
extern const char s_requestError[] __asm__("s_095d1368");
extern const char s_resultOk[] __asm__("s_095d13a4");
extern const char s_errorCodeFailed[] __asm__("s_095d13d4");
extern const char s_errorNoErrors[] __asm__("s_095d1408");
extern const char s_errorInvalidNamespace[] __asm__("s_095d1424");
extern const char s_errorInvalidKey[] __asm__("s_095d1448");
extern const char s_errorNoSpace[] __asm__("s_095d1464");
extern const char s_errorTransactionFailed[] __asm__("s_095d147c");
extern const char s_errorCorruptData[] __asm__("s_095d14a0");
extern const char s_errorNoDevice[] __asm__("s_095d14c0");
extern const char s_errorWrongLength[] __asm__("s_095d14e4");
extern const char s_errorStatusTimeout[] __asm__("s_095d150c");
extern const char s_errorDeviceBusy[] __asm__("s_095d152c");
extern const char s_errorDummyData[] __asm__("s_095d1548");
extern const char s_errorNotNotified[] __asm__("s_095d1564");
extern const char s_unknownError[] __asm__("s_095d1584");
extern const char s_valueFailed[] __asm__("s_095d1594");
extern const char s_value[] __asm__("s_095d15c4");
extern const char s_bufferFailed[] __asm__("s_095d15d0");
extern const char s_bufferByte[] __asm__("s_095d1600");
extern const char s_stringFailed[] __asm__("s_095d1610");
extern const char s_string[] __asm__("s_095d1648");
extern const char s_arrayFailed[] __asm__("s_095d1654");
extern const char s_arrayValue[] __asm__("s_095d168c");
extern const char s_notSupported[] __asm__("s_095d169c");
extern const char s_received[] __asm__("s_095d16c4");
extern const char s_otherKey[] __asm__("s_095d16e8");
extern const char s_resultInvalid[] __asm__("s_095d1724");
extern const char s_unknownResult[] __asm__("s_095d175c");

int toAscii(const CHBString &text, char *to, int size, int replacement) __asm__("FUN_08c7ac14");

class CDiagBytes {
public:
    CDiagBytes(const CDiagBytes &bytes);
    ~CDiagBytes();
    char &operator[](int index) __asm__("FUN_0835cd80");
    int count() const { return m_count; }
    int m_count;
    int m_4[3];
};

class CDiagNumbers {
public:
    CDiagNumbers(const CDiagNumbers &numbers);
    ~CDiagNumbers();
    int &operator[](int index) __asm__("FUN_08073230");
    int count() const { return m_count; }
    int m_count;
    int m_4[3];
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

struct CSPHPersistenceProxy {
    const long long &key(int &state) const
    {
        state = m_keyState;
        return m_key;
    }
    const int &scope(int &state) const
    {
        state = m_scopeState;
        return m_scope;
    }
    const int &errorCode(int &state) const
    {
        state = m_errorState;
        return m_errorCode;
    }
    const int &value(int &state) const
    {
        state = m_valueState;
        return m_value;
    }
    const CDiagBytes &buffer(int &state) const
    {
        state = m_bufferState;
        return m_buffer;
    }
    const CHBString &text(int &state) const
    {
        state = m_textState;
        return m_text;
    }
    const CDiagNumbers &numbers(int &state) const
    {
        state = m_numbersState;
        return m_numbers;
    }
    int m_0[27];
    int m_valueState;
    int m_bufferState;
    int m_textState;
    int m_numbersState;
    int m_7c;
    int m_scopeState;
    int m_keyState;
    int m_88[2];
    int m_errorState;
    int m_scope;
    long long m_key;
    int m_errorCode;
    int m_value;
    CDiagBytes m_buffer;
    CHBString m_text;
    CDiagNumbers m_numbers;
};

struct CSPHPersistenceNotificationEvent {
    int m_0[5];
    CSPHPersistenceProxy *m_proxy;
    int m_result;
    unsigned m_updateId;
};

struct CPDiagnosis {
    void processEvent(const CSPHPersistenceNotificationEvent &event) __asm__("FUN_086f1f70");
    void send(CDiagMessage *message) __asm__("FUN_08fd3a88");
};

void CPDiagnosis::processEvent(const CSPHPersistenceNotificationEvent &event)
{
    CHBTrace trace(&s_persistenceTrace);
    trace.info(s_persistenceEvent);
    const CSPHPersistenceProxy *proxy = event.m_proxy;
    if (!proxy) {
        trace.info(s_noProxy);
        return;
    }
    int state;
    long long key = proxy->key(state);
    if (state != 2) {
        trace.info(s_keyFailed);
        return;
    }
    unsigned keyLow = key;
    trace.info(s_keyLow, keyLow);
    int scope = proxy->scope(state);
    if (state != 2) {
        trace.info(s_scopeFailed);
        return;
    }
    switch (scope) {
    case 0:
        trace.info(s_scopeSis);
        break;
    case 1:
        trace.info(s_scopeEngineering);
        break;
    case 2:
        trace.info(s_scopeEeprom);
        break;
    case 3:
        trace.info(s_scopeIoc);
        break;
    case 4:
        trace.info(s_scopeDatabase);
        break;
    case 5:
        trace.info(s_scopeIrc);
        break;
    case 6:
        trace.info(s_scopeRac);
        break;
    case 7:
        trace.info(s_scopeNdr);
        break;
    default:
        trace.info(s_unknownScope, scope);
        break;
    }
    unsigned updateId = event.m_updateId;
    switch (updateId) {
    case 0x80000000u:
        trace.info(s_responseWriteInt);
        break;
    case 0x80000001u:
        trace.info(s_responseReadInt);
        break;
    case 0x80000002u:
        trace.info(s_responseWriteBuffer);
        break;
    case 0x80000003u:
        trace.info(s_responseReadBuffer);
        break;
    case 0x80000004u:
        trace.info(s_responseWriteString);
        break;
    case 0x80000005u:
        trace.info(s_responseReadString);
        break;
    case 0x80000006u:
        trace.info(s_responseWriteArray);
        break;
    case 0x80000007u:
        trace.info(s_responseReadArray);
        break;
    default:
        trace.info(s_updateId, updateId);
        break;
    }
    switch (event.m_result) {
    case 517:
        trace.info(s_requestBusy);
        break;
    case 516:
        trace.info(s_requestError);
        break;
    case 512: {
        trace.info(s_resultOk);
        if ((int)(key >> 32) == 0) {
            int errorCode = proxy->errorCode(state);
            if (state != 2) {
                trace.info(s_errorCodeFailed);
                return;
            }
            switch (errorCode) {
            case 0:
                trace.info(s_errorNoErrors);
                break;
            case 1:
                trace.info(s_errorInvalidNamespace);
                break;
            case 2:
                trace.info(s_errorInvalidKey);
                break;
            case 3:
                trace.info(s_errorNoSpace);
                break;
            case 4:
                trace.info(s_errorTransactionFailed);
                break;
            case 5:
                trace.info(s_errorCorruptData);
                break;
            case 6:
                trace.info(s_errorNoDevice);
                break;
            case 7:
                trace.info(s_errorWrongLength);
                break;
            case 8:
                trace.info(s_errorStatusTimeout);
                break;
            case 9:
                trace.info(s_errorDeviceBusy);
                break;
            case 10:
                trace.info(s_errorDummyData);
                break;
            case 11:
                trace.info(s_errorNotNotified);
                break;
            default:
                trace.info(s_unknownError, errorCode);
                break;
            }
            CDiagTelegram telegram;
            int operation = 2;
            int type = 11;
            int isFailed = errorCode != 0 && errorCode != 10;
            if (isFailed)
                telegram.appendByte(errorCode);
            switch (updateId) {
            case 0x80000000u:
                operation = 1;
                type = 7;
                break;
            case 0x80000002u:
            case 0x80000004u:
            case 0x80000006u:
                operation = 1;
                break;
            case 0x80000001u: {
                int value = proxy->value(state);
                if (state != 2) {
                    trace.info(s_valueFailed);
                    return;
                }
                trace.info(s_value, value);
                telegram.appendNumber(value);
                type = 7;
                break;
            }
            case 0x80000003u: {
                CDiagBytes buffer = proxy->buffer(state);
                if (state != 2) {
                    trace.info(s_bufferFailed);
                    return;
                }
                operation = 2;
                int count = buffer.count();
                for (int i = 0; i < count; i++) {
                    telegram.appendByte(buffer[i]);
                    trace.info(s_bufferByte, i, (unsigned char)buffer[i]);
                }
                break;
            }
            case 0x80000005u: {
                CHBString text = proxy->text(state);
                if (state != 2) {
                    trace.info(s_stringFailed);
                    return;
                }
                int length = text.length();
                int size = length + 1;
                char *buffer = new char[size];
                toAscii(text, buffer, size, '?');
                trace.info(s_string, buffer);
                telegram.append(length, buffer);
                delete[] buffer;
                break;
            }
            case 0x80000007u: {
                CDiagNumbers numbers = proxy->numbers(state);
                if (state != 2) {
                    trace.info(s_arrayFailed);
                    return;
                }
                int count = numbers.count();
                for (int i = 0; i < count; i++) {
                    telegram.appendWord(numbers[i]);
                    trace.info(s_arrayValue, i, numbers[i]);
                }
                break;
            }
            default:
                trace.info(s_notSupported, updateId);
                return;
            }
            int target = scope + 100;
            trace.info(s_received, target);
            if (target == 100)
                target = -99;
            CDiagMessage message(operation, target, keyLow, -99, type, &telegram);
            int isRejected = errorCode != 0 && errorCode != 10;
            if (isRejected)
                message.setError();
            send(&message);
        } else if (trace.isEnabled(64)) {
            trace.debug(s_otherKey, (int)(key >> 32));
        }
        break;
    }
    case 513:
        trace.info(s_resultInvalid);
        break;
    default:
        trace.info(s_unknownResult);
        break;
    }
}
