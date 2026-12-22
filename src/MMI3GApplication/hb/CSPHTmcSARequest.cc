/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CSPHTmcSARequestC1Ev=0x0905bd90 _ZN16CSPHTmcSARequestD1Ev=0x0905bdc8 _ZN16TmcMessageIdListC1Ei=0x08069378 _ZN16TmcMessageIdListD1Ev=0x0804d504 */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char saLock __asm__("d_09cf5e04");
extern const CHBTraceInfo requestTrace __asm__("d_09d7de8c");
extern const char sourceFile[] __asm__("s_09989954");
extern const char unknownRequest[] __asm__("s_0998a4a0");

struct TmcMessageIdList {
    TmcMessageIdList(int count);
    ~TmcMessageIdList();
    TmcMessageIdList &operator=(const TmcMessageIdList &other) __asm__("FUN_080d6bd4");
    void append(const int &item) __asm__("FUN_0806bec8");

    int m_0[4];
};

struct SARequestStream {
    char m_0[36];
    short m_type;
    void readInt(int &value) __asm__("FUN_086fcf34");
    void readLong(long long &value) __asm__("FUN_09052ae4");
};

struct CSPHTmcSARequest {
    CSPHTmcSARequest();
    ~CSPHTmcSARequest();
    void send() __asm__("FUN_0905c0bc");

    short m_client;
    short m_type;
    char m_4[4];
    int m_phonemesForTmcMsgValue;
    int m_setTmcWindowOneValue;
    int m_setTmcWindowOneValue2;
    TmcMessageIdList m_setTmcWindowOneValue3;
    int m_setTmcWindowTwoValue;
    int m_setTmcWindowTwoValue2;
    TmcMessageIdList m_setTmcWindowTwoValue3;
    int m_setTmcWindowThreeValue;
    int m_setTmcWindowThreeValue2;
    TmcMessageIdList m_setTmcWindowThreeValue3;
};

class CSPHTmcSA {
public:
    int onRequest(SARequestStream *stream) __asm__("FUN_0905c0dc");

private:
    short id() __asm__("FUN_086fcf76");
    const char *name() __asm__("FUN_086fcfd8");
};

int CSPHTmcSA::onRequest(SARequestStream *stream)
{
    CHBTrace trace(&requestTrace);
    if (!stream)
        hbAssertFailed(1200, sourceFile);
    short type = stream->m_type;
    CSPHTmcSARequest request;
    CSPHTmcSARequest *message = &request;
    message->m_client = id();
    message->m_type = type;
    if (type == 1003) {
        stream->readInt(request.m_phonemesForTmcMsgValue);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1000) {
        long long value;
        stream->readLong(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_setTmcWindowOneValue = value;
        stream->readInt(request.m_setTmcWindowOneValue2);
        if (lockStatus(&saLock) != -1)
            return 0;
        int value2;
        stream->readInt(value2);
        if (lockStatus(&saLock) != -1)
            return 0;
        int count = value2;
        TmcMessageIdList list(count);
        for (int i = 0; i < count; ++i) {
            int item;
            stream->readInt(item);
            if (lockStatus(&saLock) != -1)
                return 0;
            list.append(static_cast<int>(item));
        }
        request.m_setTmcWindowOneValue3 = list;
    } else if (type == 1001) {
        long long value;
        stream->readLong(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_setTmcWindowTwoValue = value;
        stream->readInt(request.m_setTmcWindowTwoValue2);
        if (lockStatus(&saLock) != -1)
            return 0;
        int value2;
        stream->readInt(value2);
        if (lockStatus(&saLock) != -1)
            return 0;
        int count = value2;
        TmcMessageIdList list(count);
        for (int i = 0; i < count; ++i) {
            int item;
            stream->readInt(item);
            if (lockStatus(&saLock) != -1)
                return 0;
            list.append(static_cast<int>(item));
        }
        request.m_setTmcWindowTwoValue3 = list;
    } else if (type == 1002) {
        long long value;
        stream->readLong(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_setTmcWindowThreeValue = value;
        stream->readInt(request.m_setTmcWindowThreeValue2);
        if (lockStatus(&saLock) != -1)
            return 0;
        int value2;
        stream->readInt(value2);
        if (lockStatus(&saLock) != -1)
            return 0;
        int count = value2;
        TmcMessageIdList list(count);
        for (int i = 0; i < count; ++i) {
            int item;
            stream->readInt(item);
            if (lockStatus(&saLock) != -1)
                return 0;
            list.append(static_cast<int>(item));
        }
        request.m_setTmcWindowThreeValue3 = list;
    } else {
        trace.error(unknownRequest, name(), type);
        return 0;
    }
    request.send();
    return 1;
}
