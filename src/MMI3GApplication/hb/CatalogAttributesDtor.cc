/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CatalogFieldAC1Ev=0x0814d510 _ZN13CatalogFieldAD1Ev=0x0814d5a4 _ZN13CatalogFieldBC1Ev=0x08569e24 _ZN13CatalogFieldBD1Ev=0x08569dd8 _ZN13CatalogFieldCC1Ev=0x085cee00 _ZN9CHBStringD1Ev=0x08077774 _ZN13CatalogFieldDC1Ev=0x08574af8 _ZN13CatalogFieldDD1Ev=0x0857419c _ZN13CatalogFieldEC1Ev=0x08570018 _ZN13CatalogFieldED1Ev=0x08574044 _ZN13CatalogFieldFC1Ev=0x08574630 _ZN13CatalogFieldFD1Ev=0x08574650 _ZN13CatalogFieldGC1Ev=0x0856ffe0 _ZN13CatalogFieldGD1Ev=0x085740a0 _ZN13CatalogFieldHC1Ev=0x085cfef0 _ZN13CatalogFieldHD1Ev=0x0855e270 _ZN11CStringListC1Ev=0x08099b5c _ZN11CStringListD1Ev=0x080728e0 _ZN13CatalogFieldIC1Ev=0x08709140 _ZN13CatalogFieldID1Ev=0x0870917c _ZN8CIntListC1Ev=0x08085636 _ZN8CIntListD1Ev=0x0808588c _ZN13CatalogFieldJC1Ev=0x0856a2c4 _ZN13CatalogFieldJD1Ev=0x08563d10 _ZN13CatalogFieldKC1Ev=0x08573ff4 _ZN13CatalogFieldKD1Ev=0x0857401c _ZN13CatalogFieldLC1Ev=0x085cc370 _ZN13CatalogFieldMC1Ev=0x08591b28 _ZN13CatalogFieldMD1Ev=0x08591f68 _ZN13CatalogFieldNC1Ev=0x08590718 _ZN13CatalogFieldND1Ev=0x08590738 _ZN11CHBPairListC1Ev=0x080642b0 _ZN11CHBPairListD1Ev=0x0804d4b0 _ZN13CatalogFieldOC1Ev=0x08574124 _ZN13CatalogFieldOD1Ev=0x08574144 _ZN13CatalogFieldPC1Ev=0x0856a288 _ZN13CatalogFieldPD1Ev=0x08563ce8 _ZN13CatalogFieldQC1Ev=0x0870920c _ZN13CatalogFieldQD1Ev=0x087091f4 _ZN13CatalogFieldRC1Ev=0x08574c50 _ZN13CatalogFieldRD1Ev=0x08574bf8 _ZN13CatalogFieldSC1Ev=0x085cc7a4 _ZN13CatalogFieldSD1Ev=0x085746ac _ZN17CatalogAttributesD1Ev=0x08714c6c */

extern const char emptyString[] __asm__("d_09a31390");

class CatalogFieldA {
public:
    CatalogFieldA();
    ~CatalogFieldA();

private:
    int m_0[6];
};

class CatalogFieldB {
public:
    CatalogFieldB();
    ~CatalogFieldB();

private:
    int m_0[35];
};

class CatalogFieldC {
public:
    CatalogFieldC();

private:
    int m_0[2];
};

class CHBString {
public:
    CHBString() : m_data(emptyString) {}
    ~CHBString();

private:
    const char *m_data;
};

class CatalogFieldD {
public:
    CatalogFieldD();
    ~CatalogFieldD();

private:
    int m_0[18];
};

class CatalogFieldE {
public:
    CatalogFieldE();
    ~CatalogFieldE();

private:
    int m_0[8];
};

class CatalogFieldF {
public:
    CatalogFieldF();
    ~CatalogFieldF();

private:
    int m_0[34];
};

class CatalogFieldG {
public:
    CatalogFieldG();
    ~CatalogFieldG();

private:
    int m_0[11];
};

class CatalogFieldH {
public:
    CatalogFieldH();
    ~CatalogFieldH();

private:
    int m_0[26];
};

class CStringList {
public:
    CStringList();
    ~CStringList();

private:
    int m_0[4];
};

class CatalogFieldI {
public:
    CatalogFieldI();
    ~CatalogFieldI();

private:
    int m_0;
};

class CIntList {
public:
    CIntList();
    ~CIntList();

private:
    int m_0[5];
};

class CatalogFieldJ {
public:
    CatalogFieldJ();
    ~CatalogFieldJ();

private:
    int m_0[21];
};

class CatalogFieldK {
public:
    CatalogFieldK();
    ~CatalogFieldK();

private:
    int m_0[41];
};

class CatalogFieldL {
public:
    CatalogFieldL();

private:
    int m_0[5];
};

class CatalogFieldM {
public:
    CatalogFieldM();
    ~CatalogFieldM();

private:
    int m_0[5];
};

class CatalogFieldN {
public:
    CatalogFieldN();
    ~CatalogFieldN();

private:
    int m_0[12];
};

class CHBPairList {
public:
    CHBPairList();
    ~CHBPairList();

private:
    int m_0[4];
};

class CatalogFieldO {
public:
    CatalogFieldO();
    ~CatalogFieldO();

private:
    int m_0[18];
};

class CatalogFieldP {
public:
    CatalogFieldP();
    ~CatalogFieldP();

private:
    int m_0[7];
};

class CatalogFieldQ {
public:
    CatalogFieldQ();
    ~CatalogFieldQ();

private:
    int m_0[5];
};

class CatalogFieldR {
public:
    CatalogFieldR();
    ~CatalogFieldR();

private:
    int m_0[21];
};

class CatalogFieldS {
public:
    CatalogFieldS();
    ~CatalogFieldS();

private:
    int m_0[30];
};

class CatalogAttributes {
public:
    ~CatalogAttributes();

private:
    char m_0[28];
    CatalogFieldA m_28;
    CatalogFieldA m_52;
    char m_76[12];
    CatalogFieldB m_88;
    CatalogFieldC m_228;
    CHBString m_236;
    char m_240[8];
    CatalogFieldD m_248;
    CHBString m_320;
    CatalogFieldC m_324;
    CatalogFieldE m_332;
    CatalogFieldE m_364;
    CatalogFieldF m_396;
    CatalogFieldG m_532;
    CatalogFieldH m_576;
    char m_680[8];
    CStringList m_688;
    char m_704[4];
    CatalogFieldI m_708;
    CIntList m_712;
    CatalogFieldE m_732;
    CatalogFieldB m_764;
    char m_904[4];
    CatalogFieldB m_908;
    char m_1048[4];
    CatalogFieldJ m_1052;
    CatalogFieldK m_1136;
    CHBString m_1300;
    CatalogFieldL m_1304;
    CatalogFieldM m_1324;
    CatalogFieldN m_1344;
    CHBPairList m_1392;
    CHBPairList m_1408;
    CHBString m_1424;
    char m_1428[4];
    CatalogFieldO m_1432;
    CHBString m_1504;
    CatalogFieldP m_1508;
    char m_1536[4];
    CatalogFieldH m_1540;
    CatalogFieldB m_1644;
    char m_1784[4];
    CatalogFieldQ m_1788;
    CHBString m_1808;
    char m_1812[12];
    CHBString m_1824;
    char m_1828[20];
    CatalogFieldH m_1848;
    char m_1952[12];
    CStringList m_1964;
    CatalogFieldR m_1980;
    CatalogFieldH m_2064;
    CHBString m_2168;
    char m_2172[4];
    CHBPairList m_2176;
    CHBPairList m_2192;
    char m_2208[32];
    CatalogFieldH m_2240;
    char m_2344[8];
    CatalogFieldS m_2352;
    CHBString m_2472;
    char m_2476[80];
    CHBString m_2556;
    char m_2560[4];
    CHBString m_2564;
    CHBString m_2568;
};

CatalogAttributes::~CatalogAttributes()
{
}
