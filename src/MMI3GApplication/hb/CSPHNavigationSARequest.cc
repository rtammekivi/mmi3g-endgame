/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN23CSPHNavigationSARequestC1Ev=0x090e3e6c _ZN23CSPHNavigationSARequestD1Ev=0x090e4104 _ZN12SAStringListC1Ei=0x0806c468 _ZN12SAStringListD1Ev=0x0804d4b0 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char saLock __asm__("d_09cf5e04");
extern const CHBTraceInfo requestTrace __asm__("d_09d7f44c");
extern const char sourceFile[] __asm__("s_099b22c8");
extern const char unknownRequest[] __asm__("s_099b86d0");

struct SALocation {
    int m_0[26];
};

struct SARouteCriteria {
    int m_0[35];
};

struct SAChannelList {
    int m_0[4];
};

struct SAGeoPosition {
    int m_0[2];
};

struct SARouteOptions {
    int m_0[21];
};

struct SAAddressEntry {
    int m_0[84];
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
    void readFloat(int &value) __asm__("FUN_09052b3c");
    void readInt(int &value) __asm__("FUN_086fcf34");
    void readLong(long long &value) __asm__("FUN_09052ae4");
    void readLocation(SALocation &value) __asm__("FUN_090e4640");
    void readString(CHBString &value) __asm__("FUN_08703df4");
    void readRouteCriteria(SARouteCriteria &value) __asm__("FUN_090e4914");
    void readChannelList(SAChannelList &value) __asm__("FUN_090e4580");
    void readGeoPosition(SAGeoPosition &value) __asm__("FUN_090dcbe0");
    void readShort(short &value) __asm__("FUN_086fcf04");
    void readRouteOptions(SARouteOptions &value) __asm__("FUN_090e4a78");
    void readAddressEntry(SAAddressEntry &value) __asm__("FUN_0908e8a0");
};

struct CSPHNavigationSARequest {
    CSPHNavigationSARequest();
    ~CSPHNavigationSARequest();
    void send() __asm__("FUN_090e55cc");

    short m_0;
    short m_2;
    char m_pad4[8];
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
    int m_32;
    SALocation m_36;
    CHBString m_140;
    char m_pad144[4];
    int m_148;
    int m_152;
    int m_156;
    SALocation m_160;
    CHBString m_264;
    SARouteCriteria m_268;
    CHBString m_408;
    char m_pad412[4];
    int m_416;
    int m_420;
    int m_424;
    SARouteCriteria m_428;
    CHBString m_568;
    char m_pad572[4];
    SAChannelList m_576;
    SALocation m_592;
    CHBString m_696;
    char m_pad700[4];
    CHBString m_704;
    int m_708;
    char m_pad712[4];
    int m_716;
    CHBString m_720;
    int m_724;
    char m_pad728[4];
    int m_732;
    int m_736;
    int m_740;
    int m_744;
    int m_748;
    int m_752;
    int m_756;
    int m_760;
    int m_764;
    SAGeoPosition m_768;
    SAGeoPosition m_776;
    SARouteCriteria m_784;
    char m_pad924[4];
    SALocation m_928;
    char m_pad1032[4];
    SALocation m_1036;
    int m_1140;
    int m_1144;
    int m_1148;
    int m_1152;
    int m_1156;
    SALocation m_1160;
    int m_1264;
    SAStringList m_1268;
    CHBString m_1284;
    CHBString m_1288;
    int m_1292;
    int m_1296;
    int m_1300;
    int m_1304;
    CHBString m_1308;
    CHBString m_1312;
    int m_1316;
    int m_1320;
    char m_pad1324[4];
    int m_1328;
    int m_1332;
    CHBString m_1336;
    short m_1340;
    CHBString m_1344;
    int m_1348;
    int m_1352;
    CHBString m_1356;
    char m_1360;
    CHBString m_1364;
    int m_1368;
    char m_pad1372[4];
    int m_1376;
    char m_pad1380[4];
    SALocation m_1384;
    SARouteCriteria m_1488;
    char m_pad1628[4];
    int m_1632;
    SARouteOptions m_1636;
    SARouteCriteria m_1720;
    int m_1860;
    int m_1864;
    char m_1868;
    SAAddressEntry m_1872;
    char m_2208;
    int m_2212;
    CHBString m_2216;
    int m_2220;
    int m_2224;
    SAStringList m_2228;
    char m_pad2244[4];
    int m_2248;
    char m_pad2252[4];
    CHBString m_2256;
    int m_2260;
    CHBString m_2264;
    int m_2268;
    char m_pad2272[4];
    int m_2276;
    SAGeoPosition m_2280;
    char m_pad2288[4];
    int m_2292;
    SARouteCriteria m_2296;
    CHBString m_2436;
    int m_2440;
    int m_2444;
    int m_2448;
    int m_2452;
    int m_2456;
    int m_2460;
    int m_2464;
    CHBString m_2468;
    char m_pad2472[4];
    CHBString m_2476;
    CHBString m_2480;
    int m_2484;
    CHBString m_2488;
    int m_2492;
    int m_2496;
    CHBString m_2500;
    int m_2504;
    int m_2508;
    int m_2512;
    int m_2516;
    CHBString m_2520;
    int m_2524;
};

class CSPHNavigationSA {
public:
    int onRequest(SARequestStream *stream) __asm__("FUN_090e55ec");

private:
    short id() __asm__("FUN_086fcf76");
    const char *name() __asm__("FUN_086fcfd8");
};

int CSPHNavigationSA::onRequest(SARequestStream *stream)
{
    CHBTrace trace(&requestTrace);
    if (!stream)
        hbAssertFailed(5353, sourceFile);
    short type = stream->m_type;
    CSPHNavigationSARequest request;
    CSPHNavigationSARequest *message = &request;
    message->m_0 = id();
    message->m_2 = type;
    if (type == 1000) {
    } else if (type == 1001) {
        stream->readFloat(request.m_12);
        if (lockStatus(&saLock) != -1)
            return 0;
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_16 = value;
    } else if (type == 1003) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_20 = value;
    } else if (type == 1004) {
        stream->readFloat(request.m_24);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1005) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_28 = value;
    } else if (type == 1006) {
        long long value;
        stream->readLong(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_32 = value;
    } else if (type == 1007) {
        stream->readLocation(request.m_36);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readString(request.m_140);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1008) {
    } else if (type == 1009) {
        long long value;
        stream->readLong(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_148 = value;
    } else if (type == 1010) {
        long long value;
        stream->readLong(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_152 = value;
    } else if (type == 1011) {
        long long value;
        stream->readLong(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_156 = value;
        stream->readLocation(request.m_160);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readString(request.m_264);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1012) {
        stream->readRouteCriteria(request.m_268);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readString(request.m_408);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1013) {
    } else if (type == 1014) {
        long long value;
        stream->readLong(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_416 = value;
    } else if (type == 1015) {
        long long value;
        stream->readLong(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_420 = value;
    } else if (type == 1016) {
        long long value;
        stream->readLong(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_424 = value;
        stream->readRouteCriteria(request.m_428);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readString(request.m_568);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1017) {
    } else if (type == 1018) {
        stream->readChannelList(request.m_576);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1019) {
        stream->readLocation(request.m_592);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1020) {
        stream->readString(request.m_696);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1021) {
    } else if (type == 1022) {
    } else if (type == 1023) {
        stream->readString(request.m_704);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readFloat(request.m_708);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1024) {
    } else if (type == 1025) {
        long long value;
        stream->readLong(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_716 = value;
    } else if (type == 1026) {
        stream->readString(request.m_720);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readFloat(request.m_724);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1027) {
    } else if (type == 1028) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_732 = value;
        int value1;
        stream->readInt(value1);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_736 = value1;
        stream->readFloat(request.m_740);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readFloat(request.m_744);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readFloat(request.m_748);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1029) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_752 = value;
        stream->readFloat(request.m_756);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readFloat(request.m_760);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readFloat(request.m_764);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1030) {
        stream->readGeoPosition(request.m_768);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1031) {
        stream->readGeoPosition(request.m_776);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1032) {
        stream->readRouteCriteria(request.m_784);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1033) {
    } else if (type == 1034) {
    } else if (type == 1035) {
        stream->readLocation(request.m_928);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1036) {
    } else if (type == 1037) {
        stream->readLocation(request.m_1036);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1038) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_1140 = value;
        long long value1;
        stream->readLong(value1);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_1144 = value1;
        long long value2;
        stream->readLong(value2);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_1148 = value2;
    } else if (type == 1039) {
        long long value;
        stream->readLong(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_1152 = value;
    } else if (type == 1040) {
        long long value;
        stream->readLong(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_1156 = value;
    } else if (type == 1041) {
        stream->readLocation(request.m_1160);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1042) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_1264 = value;
        int value1;
        stream->readInt(value1);
        if (lockStatus(&saLock) != -1)
            return 0;
        {
            int count = value1;
            SAStringList list(count);
            for (int i = 0; i < count; ++i) {
                CHBString item;
                stream->readString(item);
                if (lockStatus(&saLock) != -1)
                    return 0;
                list.append(static_cast<CHBString>(item));
            }
            request.m_1268 = list;
        }
        stream->readString(request.m_1284);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readString(request.m_1288);
        if (lockStatus(&saLock) != -1)
            return 0;
        int value2;
        stream->readInt(value2);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_1292 = value2;
    } else if (type == 1043) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_1296 = value;
        int value1;
        stream->readInt(value1);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_1300 = value1;
        int value2;
        stream->readInt(value2);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_1304 = value2;
        stream->readString(request.m_1308);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readString(request.m_1312);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1044) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_1316 = value;
        int value1;
        stream->readInt(value1);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_1320 = value1;
    } else if (type == 1045) {
    } else if (type == 1046) {
    } else if (type == 1047) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_1328 = value;
    } else if (type == 1048) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_1332 = value;
        stream->readString(request.m_1336);
        if (lockStatus(&saLock) != -1)
            return 0;
        int value1;
        stream->readInt(value1);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_1340 = value1;
        stream->readString(request.m_1344);
        if (lockStatus(&saLock) != -1)
            return 0;
        int value2;
        stream->readInt(value2);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_1348 = value2;
    } else if (type == 1049) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_1352 = value;
        stream->readString(request.m_1356);
        if (lockStatus(&saLock) != -1)
            return 0;
        short value1;
        stream->readShort(value1);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_1360 = value1;
    } else if (type == 1050) {
        stream->readString(request.m_1364);
        if (lockStatus(&saLock) != -1)
            return 0;
        long long value;
        stream->readLong(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_1368 = value;
    } else if (type == 1051) {
    } else if (type == 1052) {
        long long value;
        stream->readLong(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_1376 = value;
    } else if (type == 1053) {
    } else if (type == 1054) {
        stream->readLocation(request.m_1384);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1055) {
        stream->readRouteCriteria(request.m_1488);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1056) {
    } else if (type == 1057) {
        stream->readFloat(request.m_1632);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1059) {
        stream->readRouteOptions(request.m_1636);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1060) {
    } else if (type == 1061) {
        stream->readRouteCriteria(request.m_1720);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readInt(request.m_1860);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1062) {
        stream->readInt(request.m_1864);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1063) {
        short value;
        stream->readShort(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_1868 = value;
        stream->readAddressEntry(request.m_1872);
        if (lockStatus(&saLock) != -1)
            return 0;
        short value1;
        stream->readShort(value1);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_2208 = value1;
    } else if (type == 1002) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_2212 = value;
    } else if (type == 1064) {
        stream->readString(request.m_2216);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1065) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_2220 = value;
        int value1;
        stream->readInt(value1);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_2224 = value1;
    } else if (type == 1066) {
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
        request.m_2228 = list;
    } else if (type == 1067) {
    } else if (type == 1068) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_2248 = value;
    } else if (type == 1069) {
    } else if (type == 1070) {
        stream->readString(request.m_2256);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1071) {
        long long value;
        stream->readLong(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_2260 = value;
        stream->readString(request.m_2264);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1072) {
        long long value;
        stream->readLong(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_2268 = value;
    } else if (type == 1073) {
    } else if (type == 1074) {
        long long value;
        stream->readLong(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_2276 = value;
        stream->readGeoPosition(request.m_2280);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1075) {
    } else if (type == 1076) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_2292 = value;
        stream->readRouteCriteria(request.m_2296);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readString(request.m_2436);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1077) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_2440 = value;
        long long value1;
        stream->readLong(value1);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_2444 = value1;
    } else if (type == 1078) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_2448 = value;
    } else if (type == 1079) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_2452 = value;
        long long value1;
        stream->readLong(value1);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_2456 = value1;
    } else if (type == 1080) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_2460 = value;
        long long value1;
        stream->readLong(value1);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_2464 = value1;
        stream->readString(request.m_2468);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1081) {
    } else if (type == 1082) {
        stream->readString(request.m_2476);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1083) {
        stream->readString(request.m_2480);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readInt(request.m_2484);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1084) {
        stream->readString(request.m_2488);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readInt(request.m_2492);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1058) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_2496 = value;
    } else if (type == 1085) {
        stream->readString(request.m_2500);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1086) {
        stream->readFloat(request.m_2504);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1087) {
        stream->readFloat(request.m_2508);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1088) {
        stream->readFloat(request.m_2512);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1089) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_2516 = value;
        stream->readString(request.m_2520);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1090) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_2524 = value;
    } else {
        trace.error(unknownRequest, name(), type);
        return 0;
    }
    request.send();
    return 1;
}
