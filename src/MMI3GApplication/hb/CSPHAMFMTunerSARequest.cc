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
    int value0;
    long long value1;
    int value2;
    int value3;
    int value4;
    int value5;
    int value6;
    int value7;
    long long value8;
    int value9;
    int value10;
    int value11;
    if (type == 1000) {
        stream->readInt(value0);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_8 = value0;
    } else if (type == 1001) {
        stream->readInt(request.m_12);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1002) {
        stream->readLong(value1);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_16 = value1;
        stream->readInt(value2);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_20 = value2;
    } else if (type == 1003) {
        stream->readInt(value3);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_24 = value3;
    } else if (type == 1004) {
        stream->readInt(value4);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_28 = value4;
    } else if (type == 1005) {
        stream->readFloat(request.m_32);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1006) {
        stream->readInt(value5);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_36 = value5;
    } else if (type == 1007) {
        stream->readInt(value6);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_40 = value6;
    } else if (type == 1008) {
        stream->readInt(value7);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_44 = value7;
    } else if (type == 1009) {
        stream->readLong(value8);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_48 = value8;
        stream->readInt(value9);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_52 = value9;
        stream->readInt(value10);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_56 = value10;
    } else if (type == 1010) {
        stream->readInt(value11);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_60 = value11;
    } else {
        trace.error(unknownRequest, name(), type);
        return 0;
    }
    request.send();
    return 1;
}
