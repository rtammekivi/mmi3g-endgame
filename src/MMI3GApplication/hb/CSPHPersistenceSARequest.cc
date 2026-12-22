/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN24CSPHPersistenceSARequestC1Ev=0x090ebe28 _ZN24CSPHPersistenceSARequestD1Ev=0x090ebe84 _ZN10SAByteListC1Ei=0x08386b84 _ZN10SAByteListD1Ev=0x0835cd58 _ZN9SAIntListC1Ei=0x080728b0 _ZN9SAIntListD1Ev=0x080728e0 _ZN12SAStringListC1Ei=0x0806c468 _ZN12SAStringListD1Ev=0x0804d4b0 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char saLock __asm__("d_09cf5e04");
extern const CHBTraceInfo requestTrace __asm__("d_09d7f62c");
extern const char sourceFile[] __asm__("s_099b9dd0");
extern const char unknownRequest[] __asm__("s_099bb024");

struct SAByteList {
    SAByteList(int count);
    ~SAByteList();
    SAByteList &operator=(const SAByteList &other) __asm__("FUN_08444368");
    void append(const unsigned char &item) __asm__("FUN_0832bf24");

    int m_0[4];
};

struct SAIntList {
    SAIntList(int count);
    ~SAIntList();
    SAIntList &operator=(const SAIntList &other) __asm__("FUN_0832d5f8");
    void append(const unsigned &item) __asm__("FUN_0806dfe8");

    int m_0[4];
};

struct SAStringList {
    SAStringList(int count);
    ~SAStringList();
    SAStringList &operator=(const SAStringList &other) __asm__("FUN_080b1208");
    void append(const CHBString &item) __asm__("FUN_08064d54");

    int m_0[4];
};

struct SARequestStream {
    char m_0[36];
    short m_type;
    void readInt(int &value) __asm__("FUN_086fcf34");
    void readLong(long long &value) __asm__("FUN_09052ae4");
    void readString(CHBString &value) __asm__("FUN_08703df4");
    void readByte(char &value) __asm__("FUN_090c11e0");
};

struct CSPHPersistenceSARequest {
    CSPHPersistenceSARequest();
    ~CSPHPersistenceSARequest();
    void send() __asm__("FUN_090ecb8c");

    short m_0;
    short m_2;
    char m_pad4[4];
    int m_8;
    long long m_12;
    int m_20;
    int m_24;
    long long m_28;
    int m_36;
    long long m_40;
    SAByteList m_48;
    int m_64;
    long long m_68;
    int m_76;
    long long m_80;
    CHBString m_88;
    int m_92;
    long long m_96;
    int m_104;
    long long m_108;
    SAIntList m_116;
    int m_132;
    long long m_136;
    int m_144;
    long long m_148;
    int m_156;
    SAIntList m_160;
    int m_176;
    long long m_180;
    int m_188;
    int m_192;
    long long m_196;
    int m_204;
    SAStringList m_208;
    int m_224;
    long long m_228;
    int m_236;
    int m_240;
    int m_244;
    char m_pad248[4];
    int m_252;
};

class CSPHPersistenceSA {
public:
    int onRequest(SARequestStream *stream) __asm__("FUN_090ecbac");

private:
    short id() __asm__("FUN_086fcf76");
    const char *name() __asm__("FUN_086fcfd8");
};

int CSPHPersistenceSA::onRequest(SARequestStream *stream)
{
    CHBTrace trace(&requestTrace);
    if (!stream)
        hbAssertFailed(755, sourceFile);
    short type = stream->m_type;
    CSPHPersistenceSARequest request;
    CSPHPersistenceSARequest *message = &request;
    message->m_0 = id();
    message->m_2 = type;
    if (type == 1000) {
        stream->readInt(request.m_8);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readLong(request.m_12);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readInt(request.m_20);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1001) {
        stream->readInt(request.m_24);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readLong(request.m_28);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1002) {
        stream->readInt(request.m_36);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readLong(request.m_40);
        if (lockStatus(&saLock) != -1)
            return 0;
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        int count = value;
        SAByteList list(count);
        for (int i = 0; i < count; ++i) {
            char item;
            stream->readByte(item);
            if (lockStatus(&saLock) != -1)
                return 0;
            list.append(static_cast<unsigned char>(item));
        }
        request.m_48 = list;
    } else if (type == 1003) {
        stream->readInt(request.m_64);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readLong(request.m_68);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1004) {
        stream->readInt(request.m_76);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readLong(request.m_80);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readString(request.m_88);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1005) {
        stream->readInt(request.m_92);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readLong(request.m_96);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1006) {
        stream->readInt(request.m_104);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readLong(request.m_108);
        if (lockStatus(&saLock) != -1)
            return 0;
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
        request.m_116 = list;
    } else if (type == 1007) {
        stream->readInt(request.m_132);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readLong(request.m_136);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1008) {
        stream->readInt(request.m_144);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readLong(request.m_148);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readInt(request.m_156);
        if (lockStatus(&saLock) != -1)
            return 0;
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
        request.m_160 = list;
    } else if (type == 1009) {
        stream->readInt(request.m_176);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readLong(request.m_180);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readInt(request.m_188);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1010) {
        stream->readInt(request.m_192);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readLong(request.m_196);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readInt(request.m_204);
        if (lockStatus(&saLock) != -1)
            return 0;
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        int count = value;
        SAStringList list(count);
        for (int i = 0; i < count; ++i) {
            CHBString item;
            stream->readString(item);
            if (lockStatus(&saLock) != -1)
                return 0;
            list.append(static_cast<CHBString>(item));
        }
        request.m_208 = list;
    } else if (type == 1011) {
        stream->readInt(request.m_224);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readLong(request.m_228);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readInt(request.m_236);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1012) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_240 = value;
    } else if (type == 1013) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_244 = value;
    } else if (type == 1014) {
    } else if (type == 1015) {
    } else if (type == 1016) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_252 = value;
    } else {
        trace.error(unknownRequest, name(), type);
        return 0;
    }
    request.send();
    return 1;
}
