/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN23CSPHCarClimateSARequestC1Ev=0x0909e40c _ZN23CSPHCarClimateSARequestD1Ev=0x0909e424 */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char saLock __asm__("d_09cf5e04");
extern const CHBTraceInfo requestTrace __asm__("d_09d7e9ac");
extern const char sourceFile[] __asm__("s_09997aa4");
extern const char unknownRequest[] __asm__("s_0999aae4");

struct SAClimateState {
    int m_0[5];
};

struct SARequestStream {
    char m_0[36];
    short m_type;
    void readInt(int &value) __asm__("FUN_086fcf34");
    void readFloat(int &value) __asm__("FUN_09052b3c");
    void readClimateState(SAClimateState &value) __asm__("FUN_090a0700");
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
    SAClimateState m_116;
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
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_32 = value;
    } else if (type == 1007) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_36 = value;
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
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_64 = value;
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
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_88 = value;
    } else if (type == 1021) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_92 = value;
    } else if (type == 1022) {
        stream->readFloat(request.m_96);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1023) {
        stream->readInt(request.m_100);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1024) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_104 = value;
    } else if (type == 1025) {
        stream->readInt(request.m_108);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1026) {
        stream->readInt(request.m_112);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readClimateState(request.m_116);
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
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_168 = value;
        int value1;
        stream->readInt(value1);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_172 = value1;
        int value2;
        stream->readInt(value2);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_176 = value2;
        int value3;
        stream->readInt(value3);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_180 = value3;
    } else if (type == 1036) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_184 = value;
        int value1;
        stream->readInt(value1);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_188 = value1;
        int value2;
        stream->readInt(value2);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_192 = value2;
        int value3;
        stream->readInt(value3);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_196 = value3;
    } else if (type == 1037) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_200 = value;
        int value1;
        stream->readInt(value1);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_204 = value1;
        int value2;
        stream->readInt(value2);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_208 = value2;
        int value3;
        stream->readInt(value3);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_212 = value3;
    } else if (type == 1038) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_216 = value;
        int value1;
        stream->readInt(value1);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_220 = value1;
        int value2;
        stream->readInt(value2);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_224 = value2;
        int value3;
        stream->readInt(value3);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_228 = value3;
    } else if (type == 1039) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_232 = value;
        int value1;
        stream->readInt(value1);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_236 = value1;
        int value2;
        stream->readInt(value2);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_240 = value2;
        int value3;
        stream->readInt(value3);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_244 = value3;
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
