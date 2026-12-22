/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 memcpy=0x08049910 __movstrSI12_i4=0x0804d180 */

class CInterfaceVersion {
public:
    ~CInterfaceVersion();
    CInterfaceVersion &operator=(const CInterfaceVersion &version) __asm__("FUN_0806d09c");

private:
    short m_0;
    short m_2;
    short m_4;
};

class CHBString {
public:
    CHBString &operator=(const CHBString &other) __asm__("FUN_080641d0");

private:
    int m_0;
};

class CIntList {
public:
    CIntList &operator=(const CIntList &other) __asm__("FUN_08086194");

private:
    int m_0[4];
};

class CHBPairList {
public:
    CHBPairList &operator=(const CHBPairList &other) __asm__("FUN_080b1208");

private:
    int m_0[4];
};

class CatalogValueD {
public:
    CatalogValueD &operator=(const CatalogValueD &other) __asm__("FUN_08170154");

private:
    int m_0[6];
};

class CStringList {
public:
    CStringList &operator=(const CStringList &other) __asm__("FUN_0832d5f8");

private:
    int m_0[4];
};

class CatalogValueF {
public:
    CatalogValueF &operator=(const CatalogValueF &other) __asm__("FUN_085655c4");

private:
    int m_0[26];
};

class CatalogValueG {
public:
    CatalogValueG &operator=(const CatalogValueG &other) __asm__("FUN_0856acd0");

private:
    int m_0[35];
};

class CatalogValueH {
public:
    CatalogValueH &operator=(const CatalogValueH &other) __asm__("FUN_0856bac4");

private:
    int m_0[7];
};

class CatalogValueI {
public:
    CatalogValueI &operator=(const CatalogValueI &other) __asm__("FUN_08578aac");

private:
    int m_0[20];
};

class CatalogValueJ {
public:
    CatalogValueJ &operator=(const CatalogValueJ &other) __asm__("FUN_08579178");

private:
    int m_0[5];
};

class CatalogValueK {
public:
    CatalogValueK &operator=(const CatalogValueK &other) __asm__("FUN_085cc43c");

private:
    int m_0[4];
};

class CatalogValueL {
public:
    CatalogValueL &operator=(const CatalogValueL &other) __asm__("FUN_08709158");

private:
    int m_0;
};

class CatalogValueM {
public:
    CatalogValueM &operator=(const CatalogValueM &other) __asm__("FUN_08709244");

private:
    int m_0[4];
};

class CatalogValueN {
public:
    CatalogValueN &operator=(const CatalogValueN &other) __asm__("FUN_0870c2e0");

private:
    int m_0[21];
};

class CatalogValueO {
public:
    CatalogValueO &operator=(const CatalogValueO &other) __asm__("FUN_0870c320");

private:
    int m_0[41];
};

class CatalogValueP {
public:
    CatalogValueP &operator=(const CatalogValueP &other) __asm__("FUN_0870cffc");

private:
    int m_0[30];
};

class CatalogValueQ {
public:
    CatalogValueQ &operator=(const CatalogValueQ &other) __asm__("FUN_0870d73c");

private:
    int m_0[16];
};

class CatalogValueR {
public:
    CatalogValueR &operator=(const CatalogValueR &other) __asm__("FUN_0870d810");

private:
    int m_0[8];
};

class CatalogValueS {
public:
    CatalogValueS &operator=(const CatalogValueS &other) __asm__("FUN_0870d8e4");

private:
    int m_0[5];
};

class CatalogValueT {
public:
    CatalogValueT &operator=(const CatalogValueT &other) __asm__("FUN_0870d9b8");

private:
    int m_0[14];
};

class CatalogValueU {
public:
    CatalogValueU &operator=(const CatalogValueU &other) __asm__("FUN_0870daa8");

private:
    int m_0[34];
};

class CatalogValueV {
public:
    CatalogValueV &operator=(const CatalogValueV &other) __asm__("FUN_0870db80");

private:
    int m_0[9];
};

struct CatalogData20 {
    int m_0[5];
};

struct CatalogData16 {
    int m_0[4];
};

struct CatalogAttributes {
    const int &v0() const { return m_0; }
    const int &v4() const { return m_4; }
    const int &v8() const { return m_8; }
    const int &v12() const { return m_12; }
    const int &v16() const { return m_16; }
    const int &v20() const { return m_20; }
    const int &v24() const { return m_24; }
    const CatalogValueD &v28() const { return m_28; }
    const CatalogValueD &v52() const { return m_52; }
    const int &v76() const { return m_76; }
    const int &v80() const { return m_80; }
    const int &v84() const { return m_84; }
    const CatalogValueG &v88() const { return m_88; }
    const long long &v228() const { return m_228; }
    const CHBString &v236() const { return m_236; }
    const char &v240() const { return m_240; }
    const int &v244() const { return m_244; }
    const CatalogValueQ &v248() const { return m_248; }
    const int &v312() const { return m_312; }
    const int &v316() const { return m_316; }
    const CHBString &v320() const { return m_320; }
    const long long &v324() const { return m_324; }
    const CatalogValueR &v332() const { return m_332; }
    const CatalogValueR &v364() const { return m_364; }
    const CatalogValueU &v396() const { return m_396; }
    const CatalogValueJ &v532() const { return m_532; }
    const int &v552() const { return m_552; }
    const CatalogData20 &v556() const { return m_556; }
    const CatalogValueF &v576() const { return m_576; }
    const int &v680() const { return m_680; }
    const int &v684() const { return m_684; }
    const CStringList &v688() const { return m_688; }
    const int &v704() const { return m_704; }
    const CatalogValueL &v708() const { return m_708; }
    const CIntList &v712() const { return m_712; }
    const int &v728() const { return m_728; }
    const CatalogValueR &v732() const { return m_732; }
    const CatalogValueG &v764() const { return m_764; }
    const int &v904() const { return m_904; }
    const CatalogValueG &v908() const { return m_908; }
    const int &v1048() const { return m_1048; }
    const CatalogValueN &v1052() const { return m_1052; }
    const CatalogValueO &v1136() const { return m_1136; }
    const CHBString &v1300() const { return m_1300; }
    const CatalogValueK &v1304() const { return m_1304; }
    const int &v1320() const { return m_1320; }
    const CatalogValueS &v1324() const { return m_1324; }
    const CatalogValueV &v1344() const { return m_1344; }
    const int &v1380() const { return m_1380; }
    const int &v1384() const { return m_1384; }
    const int &v1388() const { return m_1388; }
    const CHBPairList &v1392() const { return m_1392; }
    const CHBPairList &v1408() const { return m_1408; }
    const CHBString &v1424() const { return m_1424; }
    const int &v1428() const { return m_1428; }
    const CatalogValueT &v1432() const { return m_1432; }
    const CatalogData16 &v1488() const { return m_1488; }
    const CHBString &v1504() const { return m_1504; }
    const CatalogValueH &v1508() const { return m_1508; }
    const int &v1536() const { return m_1536; }
    const CatalogValueF &v1540() const { return m_1540; }
    const CatalogValueG &v1644() const { return m_1644; }
    const int &v1784() const { return m_1784; }
    const CatalogValueM &v1788() const { return m_1788; }
    const int &v1804() const { return m_1804; }
    const CHBString &v1808() const { return m_1808; }
    const int &v1812() const { return m_1812; }
    const int &v1816() const { return m_1816; }
    const int &v1820() const { return m_1820; }
    const CHBString &v1824() const { return m_1824; }
    const int &v1828() const { return m_1828; }
    const int &v1832() const { return m_1832; }
    const int &v1836() const { return m_1836; }
    const int &v1840() const { return m_1840; }
    const int &v1844() const { return m_1844; }
    const CatalogValueF &v1848() const { return m_1848; }
    const int &v1952() const { return m_1952; }
    const int &v1956() const { return m_1956; }
    const int &v1960() const { return m_1960; }
    const CStringList &v1964() const { return m_1964; }
    const CatalogValueI &v1980() const { return m_1980; }
    const int &v2060() const { return m_2060; }
    const CatalogValueF &v2064() const { return m_2064; }
    const CHBString &v2168() const { return m_2168; }
    const int &v2172() const { return m_2172; }
    const CHBPairList &v2176() const { return m_2176; }
    const CHBPairList &v2192() const { return m_2192; }
    const int &v2208() const { return m_2208; }
    const int &v2212() const { return m_2212; }
    const int &v2216() const { return m_2216; }
    const int &v2220() const { return m_2220; }
    const int &v2224() const { return m_2224; }
    const int &v2228() const { return m_2228; }
    const int &v2232() const { return m_2232; }
    const int &v2236() const { return m_2236; }
    const CatalogValueF &v2240() const { return m_2240; }
    const int &v2344() const { return m_2344; }
    const char &v2348() const { return m_2348; }
    const CatalogValueP &v2352() const { return m_2352; }
    const CHBString &v2472() const { return m_2472; }
    const int &v2476() const { return m_2476; }
    const int &v2480() const { return m_2480; }
    const int &v2484() const { return m_2484; }
    const int &v2488() const { return m_2488; }
    const int &v2492() const { return m_2492; }
    const int &v2496() const { return m_2496; }
    const int &v2500() const { return m_2500; }
    const int &v2504() const { return m_2504; }
    const int &v2508() const { return m_2508; }
    const int &v2512() const { return m_2512; }
    const int &v2516() const { return m_2516; }
    const int &v2520() const { return m_2520; }
    const int &v2524() const { return m_2524; }
    const int &v2528() const { return m_2528; }
    const int &v2532() const { return m_2532; }
    const int &v2536() const { return m_2536; }
    const int &v2540() const { return m_2540; }
    const int &v2544() const { return m_2544; }
    const int &v2548() const { return m_2548; }
    const int &v2552() const { return m_2552; }
    const CHBString &v2556() const { return m_2556; }
    const int &v2560() const { return m_2560; }
    const CHBString &v2564() const { return m_2564; }
    const CHBString &v2568() const { return m_2568; }

    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    CatalogValueD m_28;
    CatalogValueD m_52;
    int m_76;
    int m_80;
    int m_84;
    CatalogValueG m_88;
    long long m_228;
    CHBString m_236;
    char m_240;
    int m_244;
    CatalogValueQ m_248;
    int m_312;
    int m_316;
    CHBString m_320;
    long long m_324;
    CatalogValueR m_332;
    CatalogValueR m_364;
    CatalogValueU m_396;
    CatalogValueJ m_532;
    int m_552;
    CatalogData20 m_556;
    CatalogValueF m_576;
    int m_680;
    int m_684;
    CStringList m_688;
    int m_704;
    CatalogValueL m_708;
    CIntList m_712;
    int m_728;
    CatalogValueR m_732;
    CatalogValueG m_764;
    int m_904;
    CatalogValueG m_908;
    int m_1048;
    CatalogValueN m_1052;
    CatalogValueO m_1136;
    CHBString m_1300;
    CatalogValueK m_1304;
    int m_1320;
    CatalogValueS m_1324;
    CatalogValueV m_1344;
    int m_1380;
    int m_1384;
    int m_1388;
    CHBPairList m_1392;
    CHBPairList m_1408;
    CHBString m_1424;
    int m_1428;
    CatalogValueT m_1432;
    CatalogData16 m_1488;
    CHBString m_1504;
    CatalogValueH m_1508;
    int m_1536;
    CatalogValueF m_1540;
    CatalogValueG m_1644;
    int m_1784;
    CatalogValueM m_1788;
    int m_1804;
    CHBString m_1808;
    int m_1812;
    int m_1816;
    int m_1820;
    CHBString m_1824;
    int m_1828;
    int m_1832;
    int m_1836;
    int m_1840;
    int m_1844;
    CatalogValueF m_1848;
    int m_1952;
    int m_1956;
    int m_1960;
    CStringList m_1964;
    CatalogValueI m_1980;
    int m_2060;
    CatalogValueF m_2064;
    CHBString m_2168;
    int m_2172;
    CHBPairList m_2176;
    CHBPairList m_2192;
    int m_2208;
    int m_2212;
    int m_2216;
    int m_2220;
    int m_2224;
    int m_2228;
    int m_2232;
    int m_2236;
    CatalogValueF m_2240;
    int m_2344;
    char m_2348;
    CatalogValueP m_2352;
    CHBString m_2472;
    int m_2476;
    int m_2480;
    int m_2484;
    int m_2488;
    int m_2492;
    int m_2496;
    int m_2500;
    int m_2504;
    int m_2508;
    int m_2512;
    int m_2516;
    int m_2520;
    int m_2524;
    int m_2528;
    int m_2532;
    int m_2536;
    int m_2540;
    int m_2544;
    int m_2548;
    int m_2552;
    CHBString m_2556;
    int m_2560;
    CHBString m_2564;
    CHBString m_2568;
};

class CatalogMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const int &v56() const { return m_56.m_0; }
    const int &v60() const { return m_56.m_4; }
    const int &v64() const { return m_56.m_8; }
    const int &v68() const { return m_56.m_12; }
    const int &v72() const { return m_56.m_16; }
    const int &v76() const { return m_56.m_20; }
    const int &v80() const { return m_56.m_24; }
    const CatalogValueD &v84() const { return m_56.m_28; }
    const CatalogValueD &v108() const { return m_56.m_52; }
    const int &v132() const { return m_56.m_76; }
    const int &v136() const { return m_56.m_80; }
    const int &v140() const { return m_56.m_84; }
    const CatalogValueG &v144() const { return m_56.m_88; }
    const long long &v284() const { return m_56.m_228; }
    const CHBString &v292() const { return m_56.m_236; }
    const char &v296() const { return m_56.m_240; }
    const int &v300() const { return m_56.m_244; }
    const CatalogValueQ &v304() const { return m_56.m_248; }
    const int &v368() const { return m_56.m_312; }
    const int &v372() const { return m_56.m_316; }
    const CHBString &v376() const { return m_56.m_320; }
    const long long &v380() const { return m_56.m_324; }
    const CatalogValueR &v388() const { return m_56.m_332; }
    const CatalogValueR &v420() const { return m_56.m_364; }
    const CatalogValueU &v452() const { return m_56.m_396; }
    const CatalogValueJ &v588() const { return m_56.m_532; }
    const int &v608() const { return m_56.m_552; }
    const CatalogData20 &v612() const { return m_56.m_556; }
    const CatalogValueF &v632() const { return m_56.m_576; }
    const int &v736() const { return m_56.m_680; }
    const int &v740() const { return m_56.m_684; }
    const CStringList &v744() const { return m_56.m_688; }
    const int &v760() const { return m_56.m_704; }
    const CatalogValueL &v764() const { return m_56.m_708; }
    const CIntList &v768() const { return m_56.m_712; }
    const int &v784() const { return m_56.m_728; }
    const CatalogValueR &v788() const { return m_56.m_732; }
    const CatalogValueG &v820() const { return m_56.m_764; }
    const int &v960() const { return m_56.m_904; }
    const CatalogValueG &v964() const { return m_56.m_908; }
    const int &v1104() const { return m_56.m_1048; }
    const CatalogValueN &v1108() const { return m_56.m_1052; }
    const CatalogValueO &v1192() const { return m_56.m_1136; }
    const CHBString &v1356() const { return m_56.m_1300; }
    const CatalogValueK &v1360() const { return m_56.m_1304; }
    const int &v1376() const { return m_56.m_1320; }
    const CatalogValueS &v1380() const { return m_56.m_1324; }
    const CatalogValueV &v1400() const { return m_56.m_1344; }
    const int &v1436() const { return m_56.m_1380; }
    const int &v1440() const { return m_56.m_1384; }
    const int &v1444() const { return m_56.m_1388; }
    const CHBPairList &v1448() const { return m_56.m_1392; }
    const CHBPairList &v1464() const { return m_56.m_1408; }
    const CHBString &v1480() const { return m_56.m_1424; }
    const int &v1484() const { return m_56.m_1428; }
    const CatalogValueT &v1488() const { return m_56.m_1432; }
    const CatalogData16 &v1544() const { return m_56.m_1488; }
    const CHBString &v1560() const { return m_56.m_1504; }
    const CatalogValueH &v1564() const { return m_56.m_1508; }
    const int &v1592() const { return m_56.m_1536; }
    const CatalogValueF &v1596() const { return m_56.m_1540; }
    const CatalogValueG &v1700() const { return m_56.m_1644; }
    const int &v1840() const { return m_56.m_1784; }
    const CatalogValueM &v1844() const { return m_56.m_1788; }
    const int &v1860() const { return m_56.m_1804; }
    const CHBString &v1864() const { return m_56.m_1808; }
    const int &v1868() const { return m_56.m_1812; }
    const int &v1872() const { return m_56.m_1816; }
    const int &v1876() const { return m_56.m_1820; }
    const CHBString &v1880() const { return m_56.m_1824; }
    const int &v1884() const { return m_56.m_1828; }
    const int &v1888() const { return m_56.m_1832; }
    const int &v1892() const { return m_56.m_1836; }
    const int &v1896() const { return m_56.m_1840; }
    const int &v1900() const { return m_56.m_1844; }
    const CatalogValueF &v1904() const { return m_56.m_1848; }
    const int &v2008() const { return m_56.m_1952; }
    const int &v2012() const { return m_56.m_1956; }
    const int &v2016() const { return m_56.m_1960; }
    const CStringList &v2020() const { return m_56.m_1964; }
    const CatalogValueI &v2036() const { return m_56.m_1980; }
    const int &v2116() const { return m_56.m_2060; }
    const CatalogValueF &v2120() const { return m_56.m_2064; }
    const CHBString &v2224() const { return m_56.m_2168; }
    const int &v2228() const { return m_56.m_2172; }
    const CHBPairList &v2232() const { return m_56.m_2176; }
    const CHBPairList &v2248() const { return m_56.m_2192; }
    const int &v2264() const { return m_56.m_2208; }
    const int &v2268() const { return m_56.m_2212; }
    const int &v2272() const { return m_56.m_2216; }
    const int &v2276() const { return m_56.m_2220; }
    const int &v2280() const { return m_56.m_2224; }
    const int &v2284() const { return m_56.m_2228; }
    const int &v2288() const { return m_56.m_2232; }
    const int &v2292() const { return m_56.m_2236; }
    const CatalogValueF &v2296() const { return m_56.m_2240; }
    const int &v2400() const { return m_56.m_2344; }
    const char &v2404() const { return m_56.m_2348; }
    const CatalogValueP &v2408() const { return m_56.m_2352; }
    const CHBString &v2528() const { return m_56.m_2472; }
    const int &v2532() const { return m_56.m_2476; }
    const int &v2536() const { return m_56.m_2480; }
    const int &v2540() const { return m_56.m_2484; }
    const int &v2544() const { return m_56.m_2488; }
    const int &v2548() const { return m_56.m_2492; }
    const int &v2552() const { return m_56.m_2496; }
    const int &v2556() const { return m_56.m_2500; }
    const int &v2560() const { return m_56.m_2504; }
    const int &v2564() const { return m_56.m_2508; }
    const int &v2568() const { return m_56.m_2512; }
    const int &v2572() const { return m_56.m_2516; }
    const int &v2576() const { return m_56.m_2520; }
    const int &v2580() const { return m_56.m_2524; }
    const int &v2584() const { return m_56.m_2528; }
    const int &v2588() const { return m_56.m_2532; }
    const int &v2592() const { return m_56.m_2536; }
    const int &v2596() const { return m_56.m_2540; }
    const int &v2600() const { return m_56.m_2544; }
    const int &v2604() const { return m_56.m_2548; }
    const int &v2608() const { return m_56.m_2552; }
    const CHBString &v2612() const { return m_56.m_2556; }
    const int &v2616() const { return m_56.m_2560; }
    const CHBString &v2620() const { return m_56.m_2564; }
    const CHBString &v2624() const { return m_56.m_2568; }
    const CatalogAttributes &attributes() const { return m_56; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    CatalogAttributes m_56;
};

class CPCatalogProxy {
public:
    void handleMessage(const CatalogMessage &message) __asm__("FUN_087136ac");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    int m_100;
    int m_104;
    int m_108;
    int m_112;
    int m_116;
    int m_120;
    int m_124;
    CatalogValueD m_128;
    CatalogValueD m_152;
    int m_176;
    int m_180;
    int m_184;
    CatalogValueG m_188;
    long long m_328;
    CHBString m_336;
    char m_340;
    int m_344;
    CatalogValueQ m_348;
    int m_412;
    int m_416;
    CHBString m_420;
    long long m_424;
    CatalogValueR m_432;
    CatalogValueR m_464;
    CatalogValueU m_496;
    CatalogValueJ m_632;
    int m_652;
    CatalogData20 m_656;
    CatalogValueF m_676;
    int m_780;
    int m_784;
    CStringList m_788;
    int m_804;
    CatalogValueL m_808;
    CIntList m_812;
    int m_828;
    CatalogValueR m_832;
    CatalogValueG m_864;
    int m_1004;
    CatalogValueG m_1008;
    int m_1148;
    CatalogValueN m_1152;
    CatalogValueO m_1236;
    CHBString m_1400;
    CatalogValueK m_1404;
    int m_1420;
    CatalogValueS m_1424;
    CatalogValueV m_1444;
    int m_1480;
    int m_1484;
    int m_1488;
    CHBPairList m_1492;
    CHBPairList m_1508;
    CHBString m_1524;
    int m_1528;
    CatalogValueT m_1532;
    CatalogData16 m_1588;
    CHBString m_1604;
    CatalogValueH m_1608;
    char m_1636[496];
    int m_2132;
    CatalogValueF m_2136;
    CatalogValueG m_2240;
    int m_2380;
    CatalogValueM m_2384;
    int m_2400;
    CHBString m_2404;
    int m_2408;
    int m_2412;
    int m_2416;
    CHBString m_2420;
    int m_2424;
    int m_2428;
    int m_2432;
    int m_2436;
    int m_2440;
    CatalogValueF m_2444;
    int m_2548;
    int m_2552;
    int m_2556;
    CStringList m_2560;
    CatalogValueI m_2576;
    int m_2656;
    CatalogValueF m_2660;
    CHBString m_2764;
    int m_2768;
    CHBPairList m_2772;
    CHBPairList m_2788;
    int m_2804;
    int m_2808;
    int m_2812;
    int m_2816;
    int m_2820;
    int m_2824;
    int m_2828;
    int m_2832;
    CatalogValueF m_2836;
    int m_2940;
    char m_2944;
    CatalogValueP m_2948;
    CHBString m_3068;
    int m_3072;
    int m_3076;
    int m_3080;
    int m_3084;
    int m_3088;
    int m_3092;
    int m_3096;
    int m_3100;
    int m_3104;
    int m_3108;
    int m_3112;
    int m_3116;
    int m_3120;
    int m_3124;
    int m_3128;
    int m_3132;
    int m_3136;
    int m_3140;
    int m_3144;
    int m_3148;
    CHBString m_3152;
    int m_3156;
    CHBString m_3160;
    CHBString m_3164;
};

struct CatalogEventMap {
    char m_0[28];
    unsigned *m_ids;
};

extern const CatalogEventMap eventMap __asm__("d_09cf63cc");

void CPCatalogProxy::handleMessage(const CatalogMessage &message)
{
    unsigned id = message.m_36;
    unsigned attribute = id;
    unsigned type = message.m_32;
    int valid = 0;
    switch (type) {
    case 0x202:
        valid = 1;
    case 0x203:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0xfffffffe:
                m_36 = message.interfaceVersion();
                break;
            case 0xc0000011:
                m_100 = message.v56();
                break;
            case 0xc0000010:
                m_104 = message.v60();
                break;
            case 0xc000000f:
                m_108 = message.v64();
                break;
            case 0xc000000e:
                m_112 = message.v68();
                break;
            case 0xc0000014:
                m_116 = message.v72();
                break;
            case 0xc0000013:
                m_120 = message.v76();
                break;
            case 0xc0000012:
                m_124 = message.v80();
                break;
            case 0xc0000016:
                m_128 = message.attributes().m_28;
                break;
            case 0xc0000004:
                m_152 = message.attributes().m_52;
                break;
            case 0xc000000c:
                m_176 = message.v132();
                break;
            case 0xc0000000:
                m_180 = message.v136();
                break;
            case 0xc0000007:
                m_184 = message.v140();
                break;
            case 0xc0000005:
                m_188 = message.attributes().m_88;
                break;
            case 0xc0000015:
                m_328 = message.v284();
                break;
            case 0xc0000003:
                m_336 = message.attributes().m_236;
                break;
            case 0xc0000006:
                m_340 = message.v296();
                break;
            case 0xc000000b:
                m_344 = message.v300();
                break;
            case 0xc0000008:
                m_348 = message.attributes().m_248;
                break;
            case 0xc0000001:
                m_412 = message.v368();
                break;
            case 0xc000000a:
                m_416 = message.v372();
                break;
            case 0xc0000002:
                m_420 = message.attributes().m_320;
                break;
            case 0xc0000009:
                m_424 = message.attributes().v324();
                break;
            case 0xc000001f:
                m_432 = message.attributes().m_332;
                break;
            case 0xc0000020:
                m_464 = message.attributes().m_364;
                break;
            case 0xc0000021:
                m_496 = message.attributes().m_396;
                break;
            case 0xc0000018:
                m_632 = message.attributes().m_532;
                break;
            case 0xc000001d:
                m_652 = message.v608();
                break;
            case 0xc0000017:
                m_656 = message.attributes().m_556;
                break;
            case 0xc000000d:
                m_676 = message.attributes().m_576;
                break;
            case 0xc0000019:
                m_780 = message.v736();
                break;
            case 0xc000001a:
                m_784 = message.v740();
                break;
            case 0xc000001b:
                m_788 = message.attributes().m_688;
                break;
            case 0xc000001c:
                m_804 = message.v760();
                break;
            case 0xc000001e:
                m_808 = message.attributes().m_708;
                break;
            case 0xc0000022:
                m_812 = message.attributes().m_712;
                break;
            case 0xc0000023:
                m_828 = message.v784();
                break;
            case 0xc0000024:
                m_832 = message.attributes().m_732;
                break;
            case 0xc0000025:
                m_864 = message.attributes().m_764;
                break;
            case 0xc0000026:
                m_1004 = message.v960();
                break;
            case 0xc0000027:
                m_1008 = message.attributes().m_908;
                break;
            case 0xc0000028:
                m_1148 = message.v1104();
                break;
            case 0xc0000029:
                m_1152 = message.attributes().m_1052;
                break;
            case 0xc000002a:
                m_1236 = message.attributes().m_1136;
                break;
            case 0xc000002b:
                m_1400 = message.attributes().m_1300;
                break;
            case 0xc000002c:
                m_1404 = message.attributes().m_1304;
                break;
            case 0xc000002d:
                m_1420 = message.v1376();
                break;
            case 0xc000002e:
                m_1424 = message.attributes().m_1324;
                break;
            case 0xc000002f:
                m_1444 = message.attributes().m_1344;
                break;
            case 0xc0000030:
                m_1480 = message.v1436();
                break;
            case 0xc0000031:
                m_1484 = message.v1440();
                break;
            case 0xc0000032:
                m_1488 = message.v1444();
                break;
            case 0xc0000033:
                m_1492 = message.attributes().m_1392;
                break;
            case 0xc0000034:
                m_1508 = message.attributes().m_1408;
                break;
            case 0xc0000035:
                m_1524 = message.attributes().m_1424;
                break;
            case 0xc0000036:
                m_1528 = message.v1484();
                break;
            case 0xc0000037:
                m_1532 = message.attributes().m_1432;
                break;
            case 0xc0000038:
                m_1588 = message.attributes().m_1488;
                break;
            case 0xc0000039:
                m_1604 = message.attributes().m_1504;
                break;
            case 0xc000003a:
                m_1608 = message.attributes().m_1508;
                break;
            }
        }
        break;
    case 0x200:
        valid = 1;
    case 0x201:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0x80000004:
                m_2132 = message.attributes().v1536();
                m_2136 = message.attributes().v1540();
                break;
            case 0x80000000:
                m_2132 = message.attributes().v1536();
                m_2240 = message.attributes().v1644();
                break;
            case 0x80000003:
                m_2132 = message.attributes().v1536();
                m_2380 = message.attributes().v1784();
                break;
            case 0x80000002:
                m_2384 = message.attributes().v1788();
                break;
            case 0x80000001:
                m_2400 = message.attributes().v1804();
                break;
            case 0x80000005:
                m_2404 = message.attributes().v1808();
                m_2408 = message.attributes().v1812();
                m_2412 = message.attributes().v1816();
                m_2416 = message.attributes().v1820();
                m_2420 = message.attributes().v1824();
                m_2424 = message.attributes().v1828();
                m_2428 = message.attributes().v1832();
                m_2432 = message.attributes().v1836();
                m_2436 = message.attributes().v1840();
                m_2400 = message.attributes().v1804();
                break;
            case 0x80000006:
                m_2440 = message.attributes().v1844();
                m_2444 = message.attributes().v1848();
                m_2548 = message.attributes().v1952();
                m_2552 = message.attributes().v1956();
                m_2556 = message.attributes().v1960();
                m_2560 = message.attributes().v1964();
                m_2400 = message.attributes().v1804();
                break;
            case 0x80000007:
                m_2576 = message.attributes().v1980();
                m_2656 = message.attributes().v2060();
                break;
            case 0x80000008:
                m_2660 = message.attributes().v2064();
                break;
            case 0x8000000c:
                m_2576 = message.attributes().v1980();
                m_2656 = message.attributes().v2060();
                break;
            case 0x80000009:
                m_2764 = message.attributes().v2168();
                m_2768 = message.attributes().v2172();
                break;
            case 0x8000000a:
                m_2772 = message.attributes().v2176();
                m_2788 = message.attributes().v2192();
                m_2804 = message.attributes().v2208();
                break;
            case 0x8000000b:
                m_2764 = message.attributes().v2168();
                m_2808 = message.attributes().v2212();
                m_2812 = message.attributes().v2216();
                m_2816 = message.attributes().v2220();
                break;
            case 0x8000000f:
                m_2764 = message.attributes().v2168();
                m_2820 = message.attributes().v2224();
                m_2768 = message.attributes().v2172();
                break;
            case 0x80000010:
                m_2824 = message.attributes().v2228();
                break;
            case 0x8000000d:
                m_2828 = message.attributes().v2232();
                m_2832 = message.attributes().v2236();
                break;
            case 0x80000011:
                m_2836 = message.attributes().v2240();
                break;
            case 0x80000012:
                m_2940 = message.attributes().v2344();
                break;
            case 0x80000013:
                m_2944 = message.attributes().v2348();
                m_2948 = message.attributes().v2352();
                break;
            case 0x80000014:
                m_3068 = message.attributes().v2472();
                m_2400 = message.attributes().v1804();
                break;
            case 0x80000015:
                m_3072 = message.attributes().v2476();
                m_2824 = message.attributes().v2228();
                break;
            case 0x80000016:
                m_3076 = message.attributes().v2480();
                m_3080 = message.attributes().v2484();
                m_3084 = message.attributes().v2488();
                break;
            case 0x80000017:
                m_3088 = message.attributes().v2492();
                m_3080 = message.attributes().v2484();
                m_3084 = message.attributes().v2488();
                break;
            case 0x80000018:
                m_3092 = message.attributes().v2496();
                m_3096 = message.attributes().v2500();
                m_3084 = message.attributes().v2488();
                break;
            case 0x80000019:
                m_3100 = message.attributes().v2504();
                m_3084 = message.attributes().v2488();
                break;
            case 0x8000001a:
                m_3104 = message.attributes().v2508();
                m_3084 = message.attributes().v2488();
                break;
            case 0x8000001b:
                m_3108 = message.attributes().v2512();
                m_3084 = message.attributes().v2488();
                break;
            case 0x8000001c:
                m_3112 = message.attributes().v2516();
                break;
            case 0x8000001d:
                m_3116 = message.attributes().v2520();
                m_3120 = message.attributes().v2524();
                break;
            case 0x8000001e:
                m_3124 = message.attributes().v2528();
                break;
            case 0x8000001f:
                m_3128 = message.attributes().v2532();
                break;
            case 0x80000020:
                m_3132 = message.attributes().v2536();
                m_2240 = message.attributes().v1644();
                break;
            case 0x80000021:
                m_3136 = message.attributes().v2540();
                break;
            case 0x80000022:
                m_3140 = message.attributes().v2544();
                break;
            case 0x80000024:
                m_3144 = message.attributes().v2548();
                m_3148 = message.attributes().v2552();
                break;
            case 0x80000025:
                m_3144 = message.attributes().v2548();
                m_3148 = message.attributes().v2552();
                break;
            case 0x80000026:
                m_3152 = message.attributes().v2556();
                break;
            case 0x80000028:
                m_3072 = message.attributes().v2476();
                m_2764 = message.attributes().v2168();
                break;
            case 0x80000029:
                m_3072 = message.attributes().v2476();
                m_3156 = message.attributes().v2560();
                m_3160 = message.attributes().v2564();
                m_3164 = message.attributes().v2568();
                break;
            }
        }
        break;
    case 0x204:
    case 0x205: {
        unsigned mapped = eventMap.m_ids[id];
        if (mapped < 0xc0000000) {
            setAttributeState(mapped, 1);
            attribute = mapped;
        }
        break;
    }
    }
    dispatch(attribute, id, type, message.m_40);
}
