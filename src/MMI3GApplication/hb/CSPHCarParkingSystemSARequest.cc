/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char saLock __asm__("d_09cf5e04");
extern const CHBTraceInfo requestTrace __asm__("d_09d7eccc");
extern const char sourceFile[] __asm__("s_099a2774");
extern const char unknownRequest[] __asm__("s_099a3c0c");

struct SARequestStream {
    char m_0[36];
    short m_type;
    void readInt(int &value) __asm__("FUN_086fcf34");
    void readFloat(int &value) __asm__("FUN_09052b3c");
};

struct CSPHCarParkingSystemSARequest {
    void send() __asm__("FUN_090b69a0");

    short m_0;
    short m_2;
    char m_pad4[4];
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
    int m_32;
    int m_36;
    int m_40;
    int m_44;
    int m_48;
    int m_52;
    int m_56;
    int m_60;
    int m_64;
    int m_68;
};

class CSPHCarParkingSystemSA {
public:
    int onRequest(SARequestStream *stream) __asm__("FUN_090b69c0");

private:
    short id() __asm__("FUN_086fcf76");
    const char *name() __asm__("FUN_086fcfd8");
};

int CSPHCarParkingSystemSA::onRequest(SARequestStream *stream)
{
    CHBTrace trace(&requestTrace);
    if (!stream)
        hbAssertFailed(1074, sourceFile);
    short type = stream->m_type;
    CSPHCarParkingSystemSARequest request;
    CSPHCarParkingSystemSARequest *message = &request;
    message->m_0 = id();
    message->m_2 = type;
    if (type == 1000) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_8 = value;
    } else if (type == 1001) {
        stream->readFloat(request.m_12);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1002) {
        stream->readInt(request.m_16);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1003) {
        stream->readInt(request.m_20);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1004) {
        stream->readInt(request.m_24);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1005) {
        stream->readInt(request.m_28);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1006) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_32 = value;
    } else if (type == 1007) {
        stream->readFloat(request.m_36);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1008) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_40 = value;
    } else if (type == 1009) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_44 = value;
    } else if (type == 1010) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_48 = value;
        stream->readFloat(request.m_52);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1011) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_56 = value;
    } else if (type == 1012) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_60 = value;
    } else if (type == 1013) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_64 = value;
        stream->readFloat(request.m_68);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else {
        trace.error(unknownRequest, name(), type);
        return 0;
    }
    request.send();
    return 1;
}
