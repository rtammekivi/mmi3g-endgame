/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char saLock __asm__("d_09cf5e04");
extern const CHBTraceInfo requestTrace __asm__("d_09d7e68c");
extern const char sourceFile[] __asm__("s_09991830");
extern const char unknownRequest[] __asm__("s_09992904");

struct SARequestStream {
    char m_0[36];
    short m_type;
    void readInt(int &value) __asm__("FUN_086fcf34");
    void readLong(long long &value) __asm__("FUN_09052ae4");
    void readFloat(int &value) __asm__("FUN_09052b3c");
};

struct CSPHAMFMTunerSARequest {
    void send() __asm__("FUN_0909294c");

    short m_0;
    short m_2;
    char m_pad4[4];
    int m_8;
    int m_12;
    int m_16;
    short m_20;
    int m_24;
    int m_28;
    int m_32;
    int m_36;
    int m_40;
    int m_44;
    int m_48;
    int m_52;
    short m_56;
    int m_60;
};

class CSPHAMFMTunerSA {
public:
    int onRequest(SARequestStream *stream) __asm__("FUN_0909296c");

private:
    short id() __asm__("FUN_086fcf76");
    const char *name() __asm__("FUN_086fcfd8");
};

int CSPHAMFMTunerSA::onRequest(SARequestStream *stream)
{
    CHBTrace trace(&requestTrace);
    if (!stream)
        hbAssertFailed(1425, sourceFile);
    short type = stream->m_type;
    CSPHAMFMTunerSARequest request;
    CSPHAMFMTunerSARequest *message = &request;
    message->m_0 = id();
    message->m_2 = type;
    if (type == 1000) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_8 = value;
    } else if (type == 1001) {
        stream->readInt(request.m_12);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1002) {
        long long value;
        stream->readLong(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_16 = value;
        int value1;
        stream->readInt(value1);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_20 = value1;
    } else if (type == 1003) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_24 = value;
    } else if (type == 1004) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_28 = value;
    } else if (type == 1005) {
        stream->readFloat(request.m_32);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1006) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_36 = value;
    } else if (type == 1007) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_40 = value;
    } else if (type == 1008) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_44 = value;
    } else if (type == 1009) {
        long long value;
        stream->readLong(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_48 = value;
        int value1;
        stream->readInt(value1);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_52 = value1;
        int value2;
        stream->readInt(value2);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_56 = value2;
    } else if (type == 1010) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_60 = value;
    } else {
        trace.error(unknownRequest, name(), type);
        return 0;
    }
    request.send();
    return 1;
}
