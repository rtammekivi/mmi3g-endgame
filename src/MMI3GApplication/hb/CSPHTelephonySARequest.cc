/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN22CSPHTelephonySARequestC1Ev=0x0910fcb8 _ZN22CSPHTelephonySARequestD1Ev=0x0910fd30 _ZN13SACallForwardC1Ev=0x0907bd8c _ZN17SACallForwardListC1Ei=0x0882b5c0 _ZN17SACallForwardListD1Ev=0x087328e8 _ZN13SACallBarringC1Ev=0x0907c05c _ZN17SACallBarringListC1Ei=0x0882b550 _ZN17SACallBarringListD1Ev=0x08732aa0 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char saLock __asm__("d_09cf5e04");
extern const CHBTraceInfo requestTrace __asm__("d_09d7fdac");
extern const char sourceFile[] __asm__("s_099c8f24");
extern const char unknownRequest[] __asm__("s_099cb0c4");

struct SACallForward {
    SACallForward();
    int m_0;
    int m_4;
    CHBString m_8;
    int m_12;
};

struct SACallForwardList {
    SACallForwardList(int count);
    ~SACallForwardList();
    SACallForwardList &operator=(const SACallForwardList &other) __asm__("FUN_08732c08");
    void append(const SACallForward &item) __asm__("FUN_0882d9dc");

    int m_0[7];
};

struct SACallBarring {
    SACallBarring();
    int m_0;
    int m_4;
    CHBString m_8;
};

struct SACallBarringList {
    SACallBarringList(int count);
    ~SACallBarringList();
    SACallBarringList &operator=(const SACallBarringList &other) __asm__("FUN_08732d9c");
    void append(const SACallBarring &item) __asm__("FUN_0882dd08");

    int m_0[7];
};

struct SARequestStream {
    char m_0[36];
    short m_type;
    void readString(CHBString &value) __asm__("FUN_08703df4");
    void readInt(int &value) __asm__("FUN_086fcf34");
    void readShort(short &value) __asm__("FUN_086fcf04");
    void readFloat(int &value) __asm__("FUN_09052b3c");
    void readCallForward(SACallForward &value) __asm__("FUN_0910ec24");
    void readCallBarring(SACallBarring &value) __asm__("FUN_0910ed24");
};

struct CSPHTelephonySARequest {
    CSPHTelephonySARequest();
    ~CSPHTelephonySARequest();
    void send() __asm__("FUN_091116f0");

    short m_0;
    short m_2;
    char m_pad4[4];
    CHBString m_8;
    int m_12;
    char m_pad16[4];
    CHBString m_20;
    int m_24;
    int m_28;
    int m_32;
    int m_36;
    int m_40;
    char m_pad44[2];
    char m_46;
    CHBString m_48;
    int m_52;
    CHBString m_56;
    CHBString m_60;
    int m_64;
    CHBString m_68;
    CHBString m_72;
    int m_76;
    char m_pad80[4];
    int m_84;
    char m_88;
    SACallForwardList m_92;
    SACallBarringList m_120;
    int m_148;
    int m_152;
    char m_pad156[4];
    CHBString m_160;
    int m_164;
};

class CSPHTelephonySA {
public:
    int onRequest(SARequestStream *stream) __asm__("FUN_09111710");

private:
    short id() __asm__("FUN_086fcf76");
    const char *name() __asm__("FUN_086fcfd8");
};

int CSPHTelephonySA::onRequest(SARequestStream *stream)
{
    CHBTrace trace(&requestTrace);
    if (!stream)
        hbAssertFailed(2361, sourceFile);
    short type = stream->m_type;
    CSPHTelephonySARequest request;
    CSPHTelephonySARequest *message = &request;
    message->m_0 = id();
    message->m_2 = type;
    if (type == 1000) {
        stream->readString(request.m_8);
        if (lockStatus(&saLock) != -1)
            return 0;
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_12 = value;
    } else if (type == 1001) {
    } else if (type == 1002) {
    } else if (type == 1003) {
    } else if (type == 1004) {
        stream->readString(request.m_20);
        if (lockStatus(&saLock) != -1)
            return 0;
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_24 = value;
    } else if (type == 1005) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_28 = value;
    } else if (type == 1006) {
        stream->readInt(request.m_32);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1007) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_36 = value;
    } else if (type == 1008) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_40 = value;
    } else if (type == 1009) {
    } else if (type == 1010) {
    } else if (type == 1011) {
        short value;
        stream->readShort(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_46 = value;
    } else if (type == 1012) {
        stream->readString(request.m_48);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1013) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_52 = value;
        stream->readString(request.m_56);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readString(request.m_60);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1014) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_64 = value;
        stream->readString(request.m_68);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readString(request.m_72);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1015) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_76 = value;
    } else if (type == 1016) {
    } else if (type == 1017) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_84 = value;
        short value1;
        stream->readShort(value1);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_88 = value1;
    } else if (type == 1018) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        int count = value;
        SACallForwardList list(count);
        for (int i = 0; i < count; ++i) {
            SACallForward item;
            stream->readCallForward(item);
            if (lockStatus(&saLock) != -1)
                return 0;
            list.append(item);
        }
        request.m_92 = list;
    } else if (type == 1019) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        int count = value;
        SACallBarringList list(count);
        for (int i = 0; i < count; ++i) {
            SACallBarring item;
            stream->readCallBarring(item);
            if (lockStatus(&saLock) != -1)
                return 0;
            list.append(item);
        }
        request.m_120 = list;
    } else if (type == 1020) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_148 = value;
    } else if (type == 1021) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_152 = value;
    } else if (type == 1023) {
    } else if (type == 1022) {
    } else if (type == 1024) {
        stream->readString(request.m_160);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1025) {
        stream->readFloat(request.m_164);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else {
        trace.error(unknownRequest, name(), type);
        return 0;
    }
    request.send();
    return 1;
}
