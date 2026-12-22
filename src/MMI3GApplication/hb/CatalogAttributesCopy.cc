/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-optimize-sibling-calls -finline-limit=20000 -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 _ZN17CatalogAttributesC1ERKS_=0x08716e28 _ZN7CFieldAC1Ev=0x0814d510 _ZN7CFieldBC1Ev=0x08569e24 _ZN7CFieldCC1Ev=0x085cee00 _ZN7CFieldDC1Ev=0x08574af8 _ZN7CFieldEC1Ev=0x08570018 _ZN7CFieldFC1Ev=0x08574630 _ZN7CFieldGC1Ev=0x0856ffe0 _ZN7CFieldHC1Ev=0x085cfef0 _ZN11CStringListC1Ev=0x08099b5c _ZN7CFieldIC1Ev=0x08709140 _ZN8CIntListC1Ev=0x08085636 _ZN7CFieldJC1Ev=0x0856a2c4 _ZN7CFieldKC1Ev=0x08573ff4 _ZN7CFieldLC1Ev=0x085cc370 _ZN7CFieldMC1Ev=0x08591b28 _ZN7CFieldNC1Ev=0x08590718 _ZN9CHBBufferC1Ev=0x080642b0 _ZN7CFieldOC1Ev=0x08574124 _ZN7CFieldPC1Ev=0x0856a288 _ZN7CFieldQC1Ev=0x0870920c _ZN7CFieldRC1Ev=0x08574c50 _ZN7CFieldSC1Ev=0x085cc7a4 */

class CFieldA {
public:
    CFieldA();
    CFieldA &operator=(const CFieldA &other) __asm__("FUN_08170154");

private:
    int m_0[6];
};

class CFieldB {
public:
    CFieldB();
    CFieldB &operator=(const CFieldB &other) __asm__("FUN_0856acd0");

private:
    int m_0[35];
};

class CFieldC {
public:
    CFieldC();

private:
    long long m_0;
};

extern char *const emptyString __asm__("d_09a31390");

class CHBString {
public:
    CHBString() : m_0((char *)&emptyString) {}
    CHBString &operator=(const CHBString &other) __asm__("FUN_080641d0");

private:
    char *m_0;
};

class CFieldD {
public:
    CFieldD();
    CFieldD &operator=(const CFieldD &other) __asm__("FUN_0870d73c");

private:
    int m_0[16];
};

class CFieldE {
public:
    CFieldE();
    CFieldE &operator=(const CFieldE &other) __asm__("FUN_0870d810");

private:
    int m_0[8];
};

class CFieldF {
public:
    CFieldF();
    CFieldF &operator=(const CFieldF &other) __asm__("FUN_0870daa8");

private:
    int m_0[34];
};

class CFieldG {
public:
    CFieldG();
    CFieldG &operator=(const CFieldG &other) __asm__("FUN_08579178");

private:
    int m_0[5];
};

class CFieldH {
public:
    CFieldH();
    CFieldH &operator=(const CFieldH &other) __asm__("FUN_085655c4");

private:
    int m_0[26];
};

class CStringList {
public:
    CStringList();
    CStringList &operator=(const CStringList &other) __asm__("FUN_0832d5f8");

private:
    int m_0[4];
};

class CFieldI {
public:
    CFieldI();
    CFieldI &operator=(const CFieldI &other) __asm__("FUN_08709158");

private:
    int m_0;
};

class CIntList {
public:
    CIntList();
    CIntList &operator=(const CIntList &other) __asm__("FUN_08086194");

private:
    int m_0[4];
};

class CFieldJ {
public:
    CFieldJ();
    CFieldJ &operator=(const CFieldJ &other) __asm__("FUN_0870c2e0");

private:
    int m_0[21];
};

class CFieldK {
public:
    CFieldK();
    CFieldK &operator=(const CFieldK &other) __asm__("FUN_0870c320");

private:
    int m_0[41];
};

class CFieldL {
public:
    CFieldL();
    CFieldL &operator=(const CFieldL &other) __asm__("FUN_085cc43c");

private:
    int m_0[4];
};

class CFieldM {
public:
    CFieldM();
    CFieldM &operator=(const CFieldM &other) __asm__("FUN_0870d8e4");

private:
    int m_0[5];
};

class CFieldN {
public:
    CFieldN();
    CFieldN &operator=(const CFieldN &other) __asm__("FUN_0870db80");

private:
    int m_0[9];
};

class CHBBuffer {
public:
    CHBBuffer();
    CHBBuffer &operator=(const CHBBuffer &other) __asm__("FUN_080b1208");

private:
    int m_0[4];
};

class CFieldO {
public:
    CFieldO();
    CFieldO &operator=(const CFieldO &other) __asm__("FUN_0870d9b8");

private:
    int m_0[14];
};

class CFieldP {
public:
    CFieldP();
    CFieldP &operator=(const CFieldP &other) __asm__("FUN_0856bac4");

private:
    int m_0[7];
};

class CFieldQ {
public:
    CFieldQ();
    CFieldQ &operator=(const CFieldQ &other) __asm__("FUN_08709244");

private:
    int m_0[4];
};

class CFieldR {
public:
    CFieldR();
    CFieldR &operator=(const CFieldR &other) __asm__("FUN_08578aac");

private:
    int m_0[20];
};

class CFieldS {
public:
    CFieldS();
    CFieldS &operator=(const CFieldS &other) __asm__("FUN_0870cffc");

private:
    int m_0[30];
};

class CatalogAttributes {
public:
    CatalogAttributes(const CatalogAttributes &other);

private:
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    CFieldA m_28;
    CFieldA m_52;
    int m_76;
    int m_80;
    int m_84;
    CFieldB m_88;
    CFieldC m_228;
    CHBString m_236;
    char m_240;
    int m_244;
    CFieldD m_248;
    int m_312;
    int m_316;
    CHBString m_320;
    CFieldC m_324;
    CFieldE m_332;
    CFieldE m_364;
    CFieldF m_396;
    CFieldG m_532;
    int m_552;
    struct { char m_0[20]; } m_556;
    CFieldH m_576;
    int m_680;
    int m_684;
    CStringList m_688;
    int m_704;
    CFieldI m_708;
    CIntList m_712;
    int m_728;
    CFieldE m_732;
    CFieldB m_764;
    int m_904;
    CFieldB m_908;
    int m_1048;
    CFieldJ m_1052;
    CFieldK m_1136;
    CHBString m_1300;
    CFieldL m_1304;
    int m_1320;
    CFieldM m_1324;
    CFieldN m_1344;
    int m_1380;
    int m_1384;
    int m_1388;
    CHBBuffer m_1392;
    CHBBuffer m_1408;
    CHBString m_1424;
    int m_1428;
    CFieldO m_1432;
    struct { char m_0[16]; } m_1488;
    CHBString m_1504;
    CFieldP m_1508;
    int m_1536;
    CFieldH m_1540;
    CFieldB m_1644;
    int m_1784;
    CFieldQ m_1788;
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
    CFieldH m_1848;
    int m_1952;
    int m_1956;
    int m_1960;
    CStringList m_1964;
    CFieldR m_1980;
    int m_2060;
    CFieldH m_2064;
    CHBString m_2168;
    int m_2172;
    CHBBuffer m_2176;
    CHBBuffer m_2192;
    int m_2208;
    int m_2212;
    int m_2216;
    int m_2220;
    int m_2224;
    int m_2228;
    int m_2232;
    int m_2236;
    CFieldH m_2240;
    int m_2344;
    char m_2348;
    CFieldS m_2352;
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

CatalogAttributes::CatalogAttributes(const CatalogAttributes &other)
{
    *this = other;
}
