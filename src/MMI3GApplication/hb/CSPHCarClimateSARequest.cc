/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN23CSPHCarClimateSARequestC1Ev=0x0909e40c _ZN23CSPHCarClimateSARequestD1Ev=0x0909e424 */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char saLock __asm__("d_09cf5e04");
extern const CHBTraceInfo requestTrace __asm__("d_09d7e9ac");
extern const char sourceFile[] __asm__("s_09997aa4");
extern const char unknownRequest[] __asm__("s_0999aae4");

struct Value90a0700 {
    int m_0[5];
};

struct SARequestStream {
    char m_0[36];
    short m_type;
    void readInt(int &value) __asm__("FUN_086fcf34");
    void readFloat(int &value) __asm__("FUN_09052b3c");
    void readValue(Value90a0700 &value) __asm__("FUN_090a0700");
};

struct CSPHCarClimateSARequest {
    CSPHCarClimateSARequest();
    ~CSPHCarClimateSARequest();
    void send() __asm__("FUN_090a3764");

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
    int m_72;
    int m_76;
    int m_80;
    int m_84;
    int m_88;
    int m_92;
    int m_96;
    int m_100;
    int m_104;
    int m_108;
    int m_112;
    Value90a0700 m_116;
    int m_136;
    int m_140;
    int m_144;
    int m_148;
    int m_152;
    int m_156;
    int m_160;
    int m_164;
    int m_168;
    int m_172;
    int m_176;
    int m_180;
    int m_184;
    int m_188;
    int m_192;
    int m_196;
    int m_200;
    int m_204;
    int m_208;
    int m_212;
    int m_216;
    int m_220;
    int m_224;
    int m_228;
    int m_232;
    int m_236;
    int m_240;
    int m_244;
    int m_248;
    int m_252;
    int m_256;
};

class CSPHCarClimateSA {
public:
    int onRequest(SARequestStream *stream) __asm__("FUN_090a3784");

private:
    short id() __asm__("FUN_086fcf76");
    const char *name() __asm__("FUN_086fcfd8");
};

int CSPHCarClimateSA::onRequest(SARequestStream *stream)
{
    CHBTrace trace(&requestTrace);
    if (!stream)
        hbAssertFailed(2273, sourceFile);
    short type = stream->m_type;
    CSPHCarClimateSARequest request;
    CSPHCarClimateSARequest *message = &request;
    message->m_0 = id();
    message->m_2 = type;
    int value0;
    int value1;
    int value2;
    int value3;
    int value4;
    int value5;
    int value6;
    int value7;
    int value8;
    int value9;
    int value10;
    int value11;
    int value12;
    int value13;
    int value14;
    int value15;
    int value16;
    int value17;
    int value18;
    int value19;
    int value20;
    int value21;
    int value22;
    int value23;
    int value24;
    int value25;
    int value26;
    int value27;
    if (type == 1000) {
        stream->readInt(request.m_8);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1001) {
        stream->readInt(request.m_12);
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
        stream->readInt(value0);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_24 = value0;
    } else if (type == 1005) {
        stream->readInt(value1);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_28 = value1;
    } else if (type == 1006) {
        stream->readInt(value2);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_32 = value2;
    } else if (type == 1007) {
        stream->readInt(value3);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_36 = value3;
    } else if (type == 1008) {
        stream->readInt(request.m_40);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1009) {
        stream->readInt(request.m_44);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1010) {
        stream->readInt(request.m_48);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1011) {
        stream->readInt(request.m_52);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1012) {
        stream->readFloat(request.m_56);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1013) {
        stream->readFloat(request.m_60);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1014) {
        stream->readInt(value4);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_64 = value4;
    } else if (type == 1015) {
        stream->readInt(request.m_68);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1016) {
        stream->readFloat(request.m_72);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1017) {
        stream->readFloat(request.m_76);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1018) {
        stream->readFloat(request.m_80);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1019) {
        stream->readFloat(request.m_84);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1020) {
        stream->readInt(value5);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_88 = value5;
    } else if (type == 1021) {
        stream->readInt(value6);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_92 = value6;
    } else if (type == 1022) {
        stream->readFloat(request.m_96);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1023) {
        stream->readInt(request.m_100);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1024) {
        stream->readInt(value7);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_104 = value7;
    } else if (type == 1025) {
        stream->readInt(request.m_108);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1026) {
        stream->readInt(request.m_112);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readValue(request.m_116);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1027) {
        stream->readInt(request.m_136);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1028) {
        stream->readInt(request.m_140);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1029) {
        stream->readInt(request.m_144);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1030) {
        stream->readInt(request.m_148);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1031) {
        stream->readInt(request.m_152);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1032) {
        stream->readInt(request.m_156);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1033) {
        stream->readInt(request.m_160);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1034) {
        stream->readInt(request.m_164);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1035) {
        stream->readInt(value8);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_168 = value8;
        stream->readInt(value9);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_172 = value9;
        stream->readInt(value10);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_176 = value10;
        stream->readInt(value11);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_180 = value11;
    } else if (type == 1036) {
        stream->readInt(value12);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_184 = value12;
        stream->readInt(value13);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_188 = value13;
        stream->readInt(value14);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_192 = value14;
        stream->readInt(value15);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_196 = value15;
    } else if (type == 1037) {
        stream->readInt(value16);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_200 = value16;
        stream->readInt(value17);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_204 = value17;
        stream->readInt(value18);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_208 = value18;
        stream->readInt(value19);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_212 = value19;
    } else if (type == 1038) {
        stream->readInt(value20);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_216 = value20;
        stream->readInt(value21);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_220 = value21;
        stream->readInt(value22);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_224 = value22;
        stream->readInt(value23);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_228 = value23;
    } else if (type == 1039) {
        stream->readInt(value24);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_232 = value24;
        stream->readInt(value25);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_236 = value25;
        stream->readInt(value26);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_240 = value26;
        stream->readInt(value27);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_244 = value27;
        stream->readFloat(request.m_248);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1040) {
        stream->readFloat(request.m_252);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1041) {
        stream->readFloat(request.m_256);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else {
        trace.error(unknownRequest, name(), type);
        return 0;
    }
    request.send();
    return 1;
}
