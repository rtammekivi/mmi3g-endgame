/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CSPHTTSSARequestC1Ev=0x0911494c _ZN16CSPHTTSSARequestD1Ev=0x09114984 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char saLock __asm__("d_09cf5e04");
extern const CHBTraceInfo requestTrace __asm__("d_09d7feec");
extern const char sourceFile[] __asm__("s_099cc09c");
extern const char unknownRequest[] __asm__("s_099cceb8");

struct SARequestStream {
    char m_0[36];
    short m_type;
    void readInt(int &value) __asm__("FUN_086fcf34");
    void readShort(short &value) __asm__("FUN_086fcf04");
    void readString(CHBString &value) __asm__("FUN_08703df4");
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
    CHBString m_24;
    char m_28;
    CHBString m_32;
    CHBString m_36;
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
    if (type == 1000) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_8 = value;
    } else if (type == 1001) {
        short value;
        stream->readShort(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_12 = value;
        int value1;
        stream->readInt(value1);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_16 = value1;
        int value2;
        stream->readInt(value2);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_20 = value2;
        stream->readString(request.m_24);
        if (lockStatus(&saLock) != -1)
            return 0;
        short value3;
        stream->readShort(value3);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_28 = value3;
    } else if (type == 1002) {
        stream->readString(request.m_32);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1003) {
        stream->readString(request.m_36);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1004) {
        long long value;
        stream->readLong(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_40 = value;
    } else if (type == 1005) {
        long long value;
        stream->readLong(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_44 = value;
    } else if (type == 1006) {
        long long value;
        stream->readLong(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_48 = value;
    } else {
        trace.error(unknownRequest, name(), type);
        return 0;
    }
    request.send();
    return 1;
}
