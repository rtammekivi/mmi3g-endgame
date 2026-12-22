/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CSPHTTSSARequestC1Ev=0x0911494c _ZN16CSPHTTSSARequestD1Ev=0x09114984 */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char saLock __asm__("d_09cf5e04");
extern const CHBTraceInfo requestTrace __asm__("d_09d7feec");
extern const char sourceFile[] __asm__("s_099cc09c");
extern const char unknownRequest[] __asm__("s_099cceb8");

struct Value8703df4 {
    int m_0[1];
};

struct SARequestStream {
    char m_0[36];
    short m_type;
    void readInt(int &value) __asm__("FUN_086fcf34");
    void readShort(short &value) __asm__("FUN_086fcf04");
    void readValue(Value8703df4 &value) __asm__("FUN_08703df4");
    void readLong(long long &value) __asm__("FUN_09052ae4");
};

struct CSPHTTSSARequest {
    CSPHTTSSARequest();
    ~CSPHTTSSARequest();
    void send() __asm__("FUN_091168e8");

    short m_0;
    short m_2;
    char m_pad4[4];
    int m_8;
    char m_12;
    int m_16;
    int m_20;
    Value8703df4 m_24;
    char m_28;
    Value8703df4 m_32;
    Value8703df4 m_36;
    int m_40;
    int m_44;
    int m_48;
};

class CSPHTTSSA {
public:
    int onRequest(SARequestStream *stream) __asm__("FUN_09116908");

private:
    short id() __asm__("FUN_086fcf76");
    const char *name() __asm__("FUN_086fcfd8");
};

int CSPHTTSSA::onRequest(SARequestStream *stream)
{
    CHBTrace trace(&requestTrace);
    if (!stream)
        hbAssertFailed(711, sourceFile);
    short type = stream->m_type;
    CSPHTTSSARequest request;
    CSPHTTSSARequest *message = &request;
    message->m_0 = id();
    message->m_2 = type;
    short value0;
    short value1;
    int value2;
    int value3;
    int value4;
    long long value5;
    long long value6;
    long long value7;
    if (type == 1000) {
        stream->readInt(value2);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_8 = value2;
    } else if (type == 1001) {
        stream->readShort(value0);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_12 = value0;
        stream->readInt(value3);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_16 = value3;
        stream->readInt(value4);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_20 = value4;
        stream->readValue(request.m_24);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readShort(value1);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_28 = value1;
    } else if (type == 1002) {
        stream->readValue(request.m_32);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1003) {
        stream->readValue(request.m_36);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1004) {
        stream->readLong(value5);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_40 = value5;
    } else if (type == 1005) {
        stream->readLong(value6);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_44 = value6;
    } else if (type == 1006) {
        stream->readLong(value7);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_48 = value7;
    } else {
        trace.error(unknownRequest, name(), type);
        return 0;
    }
    request.send();
    return 1;
}
