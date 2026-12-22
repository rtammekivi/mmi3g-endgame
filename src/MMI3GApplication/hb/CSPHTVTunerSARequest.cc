/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN20CSPHTVTunerSARequestC1Ev=0x0911b2e8 _ZN20CSPHTVTunerSARequestD1Ev=0x0911b300 _ZN9SAIntListC1Ei=0x080728b0 _ZN9SAIntListD1Ev=0x080728e0 */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char saLock __asm__("d_09cf5e04");
extern const CHBTraceInfo requestTrace __asm__("d_09d8002c");
extern const char sourceFile[] __asm__("s_099cdd18");
extern const char unknownRequest[] __asm__("s_099cf62c");

struct SAIntList {
    SAIntList(int count);
    ~SAIntList();
    SAIntList &operator=(const SAIntList &other) __asm__("FUN_0832d5f8");
    void append(const unsigned &item) __asm__("FUN_0806dfe8");

    int m_0[4];
};

struct SARequestStream {
    char m_0[36];
    short m_type;
    void readLong(long long &value) __asm__("FUN_09052ae4");
    void readInt(int &value) __asm__("FUN_086fcf34");
    void readFloat(int &value) __asm__("FUN_09052b3c");
    void readByte(char &value) __asm__("FUN_090c11e0");
};

struct CSPHTVTunerSARequest {
    CSPHTVTunerSARequest();
    ~CSPHTVTunerSARequest();
    void send() __asm__("FUN_0911c710");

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
    SAIntList m_56;
    int m_72;
    int m_76;
    int m_80;
    int m_84;
    int m_88;
    char m_92;
    int m_96;
    int m_100;
    int m_104;
    char m_tail[4];
};

class CSPHTVTunerSA {
public:
    int onRequest(SARequestStream *stream) __asm__("FUN_0911c730");

private:
    short id() __asm__("FUN_086fcf76");
    const char *name() __asm__("FUN_086fcfd8");
};

int CSPHTVTunerSA::onRequest(SARequestStream *stream)
{
    CHBTrace trace(&requestTrace);
    if (!stream)
        hbAssertFailed(1801, sourceFile);
    short type = stream->m_type;
    CSPHTVTunerSARequest request;
    CSPHTVTunerSARequest *message = &request;
    message->m_0 = id();
    message->m_2 = type;
    if (type == 1000) {
        long long value;
        stream->readLong(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_8 = value;
        int value1;
        stream->readInt(value1);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_12 = value1;
    } else if (type == 1001) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_16 = value;
        int value1;
        stream->readInt(value1);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_20 = value1;
    } else if (type == 1002) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_24 = value;
    } else if (type == 1003) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_28 = value;
    } else if (type == 1004) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_32 = value;
    } else if (type == 1005) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_36 = value;
    } else if (type == 1006) {
        stream->readFloat(request.m_40);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1007) {
        stream->readFloat(request.m_44);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1008) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_48 = value;
        int value1;
        stream->readInt(value1);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_52 = value1;
    } else if (type == 1009) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        int count = value;
        SAIntList list(count);
        for (int i = 0; i < count; ++i) {
            int item;
            stream->readInt(item);
            if (lockStatus(&saLock) != -1)
                return 0;
            list.append(static_cast<unsigned>(item));
        }
        request.m_56 = list;
    } else if (type == 1010) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_72 = value;
        int value1;
        stream->readInt(value1);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_76 = value1;
    } else if (type == 1011) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_80 = value;
    } else if (type == 1012) {
        long long value;
        stream->readLong(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_84 = value;
        int value1;
        stream->readInt(value1);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_88 = value1;
    } else if (type == 1013) {
        stream->readByte(request.m_92);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1014) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_96 = value;
        int value1;
        stream->readInt(value1);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_100 = value1;
    } else if (type == 1015) {
        stream->readFloat(request.m_104);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1016) {
    } else if (type == 1017) {
    } else {
        trace.error(unknownRequest, name(), type);
        return 0;
    }
    request.send();
    return 1;
}
