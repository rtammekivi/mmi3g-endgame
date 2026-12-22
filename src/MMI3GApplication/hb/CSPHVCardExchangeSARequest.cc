/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN26CSPHVCardExchangeSARequestC1Ev=0x0911e9ac _ZN26CSPHVCardExchangeSARequestD1Ev=0x0911e9e4 _ZN8SAIdListC1Ei=0x0887d62c _ZN8SAIdListD1Ev=0x08788060 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char saLock __asm__("d_09cf5e04");
extern const CHBTraceInfo requestTrace __asm__("d_09d800cc");
extern const char sourceFile[] __asm__("s_099cfa14");
extern const char unknownRequest[] __asm__("s_099d08f4");

struct SAIdList {
    SAIdList(int count);
    ~SAIdList();
    SAIdList &operator=(const SAIdList &other) __asm__("FUN_0887d848");
    void append(const unsigned long long &item) __asm__("FUN_08789b58");

    int m_0[5];
};

struct SARequestStream {
    char m_0[36];
    short m_type;
    void readInt(int &value) __asm__("FUN_086fcf34");
    void readLong(long long &value) __asm__("FUN_09052ae4");
    void readString(CHBString &value) __asm__("FUN_08703df4");
};

struct CSPHVCardExchangeSARequest {
    CSPHVCardExchangeSARequest();
    ~CSPHVCardExchangeSARequest();
    void send() __asm__("FUN_0911f488");

    short m_0;
    short m_2;
    char m_pad4[4];
    int m_8;
    int m_12;
    long long m_16;
    int m_24;
    int m_28;
    int m_32;
    CHBString m_36;
    char m_pad40[4];
    int m_44;
    int m_48;
    SAIdList m_52;
    char m_pad72[4];
    int m_76;
    CHBString m_80;
    int m_84;
    int m_88;
    SAIdList m_92;
    char m_pad112[4];
    int m_116;
};

class CSPHVCardExchangeSA {
public:
    int onRequest(SARequestStream *stream) __asm__("FUN_0911f4a8");

private:
    short id() __asm__("FUN_086fcf76");
    const char *name() __asm__("FUN_086fcfd8");
};

int CSPHVCardExchangeSA::onRequest(SARequestStream *stream)
{
    CHBTrace trace(&requestTrace);
    if (!stream)
        hbAssertFailed(657, sourceFile);
    short type = stream->m_type;
    CSPHVCardExchangeSARequest request;
    CSPHVCardExchangeSARequest *message = &request;
    message->m_0 = id();
    message->m_2 = type;
    if (type == 1000) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_8 = value;
        long long value1;
        stream->readLong(value1);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_12 = value1;
    } else if (type == 1001) {
        stream->readLong(request.m_16);
        if (lockStatus(&saLock) != -1)
            return 0;
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_24 = value;
    } else if (type == 1002) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_28 = value;
        long long value1;
        stream->readLong(value1);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_32 = value1;
    } else if (type == 1003) {
        stream->readString(request.m_36);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1004) {
    } else if (type == 1005) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_44 = value;
        int value1;
        stream->readInt(value1);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_48 = value1;
        int value2;
        stream->readInt(value2);
        if (lockStatus(&saLock) != -1)
            return 0;
        int count = value2;
        SAIdList list(count);
        for (int i = 0; i < count; ++i) {
            long long item;
            stream->readLong(item);
            if (lockStatus(&saLock) != -1)
                return 0;
            list.append(static_cast<unsigned long long>(item));
        }
        request.m_52 = list;
    } else if (type == 1006) {
    } else if (type == 1007) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_76 = value;
        stream->readString(request.m_80);
        if (lockStatus(&saLock) != -1)
            return 0;
        int value1;
        stream->readInt(value1);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_84 = value1;
        int value2;
        stream->readInt(value2);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_88 = value2;
        int value3;
        stream->readInt(value3);
        if (lockStatus(&saLock) != -1)
            return 0;
        int count = value3;
        SAIdList list(count);
        for (int i = 0; i < count; ++i) {
            long long item;
            stream->readLong(item);
            if (lockStatus(&saLock) != -1)
                return 0;
            list.append(static_cast<unsigned long long>(item));
        }
        request.m_92 = list;
    } else if (type == 1008) {
    } else if (type == 1009) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_116 = value;
    } else {
        trace.error(unknownRequest, name(), type);
        return 0;
    }
    request.send();
    return 1;
}
