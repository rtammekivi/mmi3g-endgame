/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-optimize-sibling-calls -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CDirectoryRequestC1ER15CHBMemoryStream=0x08716b38 _ZN7CFieldAC1Ev=0x0814d510 _ZN7CFieldBC1Ev=0x08569e24 _ZN7CFieldCC1Ev=0x085cee00 _ZN7CFieldDC1Ev=0x08574af8 _ZN7CFieldEC1Ev=0x08570018 _ZN7CFieldFC1Ev=0x08574630 _ZN7CFieldGC1Ev=0x0856ffe0 _ZN7CFieldHC1Ev=0x085cfef0 _ZN11CStringListC1Ev=0x08099b5c _ZN7CFieldIC1Ev=0x08709140 _ZN8CIntListC1Ev=0x08085636 _ZN7CFieldJC1Ev=0x0856a2c4 _ZN7CFieldKC1Ev=0x08573ff4 _ZN7CFieldLC1Ev=0x085cc370 _ZN7CFieldMC1Ev=0x08591b28 _ZN7CFieldNC1Ev=0x08590718 _ZN9CHBBufferC1Ev=0x080642b0 _ZN7CFieldOC1Ev=0x08574124 _ZN7CFieldPC1Ev=0x0856a288 _ZN7CFieldQC1Ev=0x0870920c _ZN7CFieldRC1Ev=0x08574c50 _ZN7CFieldSC1Ev=0x085cc7a4 */

class CFieldA {
public:
    CFieldA();

private:
    int m_0[6];
};

class CFieldB {
public:
    CFieldB();

private:
    int m_0[35];
};

class CFieldC {
public:
    CFieldC();

private:
    int m_0[2];
};

extern char *const emptyString __asm__("d_09a31390");

class CHBString {
public:
    CHBString() : m_0((char *)&emptyString) {}

private:
    char *m_0;
};

class CFieldD {
public:
    CFieldD();

private:
    int m_0[18];
};

class CFieldE {
public:
    CFieldE();

private:
    int m_0[8];
};

class CFieldF {
public:
    CFieldF();

private:
    int m_0[34];
};

class CFieldG {
public:
    CFieldG();

private:
    int m_0[11];
};

class CFieldH {
public:
    CFieldH();

private:
    int m_0[26];
};

class CStringList {
public:
    CStringList();

private:
    int m_0[4];
};

class CFieldI {
public:
    CFieldI();

private:
    int m_0;
};

class CIntList {
public:
    CIntList();

private:
    int m_0[5];
};

class CFieldJ {
public:
    CFieldJ();

private:
    int m_0[21];
};

class CFieldK {
public:
    CFieldK();

private:
    int m_0[41];
};

class CFieldL {
public:
    CFieldL();

private:
    int m_0[5];
};

class CFieldM {
public:
    CFieldM();

private:
    int m_0[5];
};

class CFieldN {
public:
    CFieldN();

private:
    int m_0[12];
};

class CHBBuffer {
public:
    CHBBuffer();

private:
    int m_0[4];
};

class CFieldO {
public:
    CFieldO();

private:
    int m_0[18];
};

class CFieldP {
public:
    CFieldP();

private:
    int m_0[8];
};

class CFieldQ {
public:
    CFieldQ();

private:
    int m_0[5];
};

class CFieldR {
public:
    CFieldR();

private:
    int m_0[21];
};

class CFieldS {
public:
    CFieldS();

private:
    int m_0[30];
};

class CHBMemoryStream;
class CDirectoryRequest;

CHBMemoryStream &operator>>(CHBMemoryStream &stream, CDirectoryRequest &value) __asm__("FUN_087163d4");

class CDirectoryRequest {
public:
    CDirectoryRequest(CHBMemoryStream &stream);

private:
    char m_0[28];
    CFieldA m_28;
    CFieldA m_52;
    char m_76[12];
    CFieldB m_88;
    CFieldC m_228;
    CHBString m_236;
    char m_240[8];
    CFieldD m_248;
    CHBString m_320;
    CFieldC m_324;
    CFieldE m_332;
    CFieldE m_364;
    CFieldF m_396;
    CFieldG m_532;
    CFieldH m_576;
    char m_680[8];
    CStringList m_688;
    char m_704[4];
    CFieldI m_708;
    CIntList m_712;
    CFieldE m_732;
    CFieldB m_764;
    char m_904[4];
    CFieldB m_908;
    char m_1048[4];
    CFieldJ m_1052;
    CFieldK m_1136;
    CHBString m_1300;
    CFieldL m_1304;
    CFieldM m_1324;
    CFieldN m_1344;
    CHBBuffer m_1392;
    CHBBuffer m_1408;
    CHBString m_1424;
    char m_1428[4];
    CFieldO m_1432;
    CHBString m_1504;
    CFieldP m_1508;
    CFieldH m_1540;
    CFieldB m_1644;
    char m_1784[4];
    CFieldQ m_1788;
    CHBString m_1808;
    char m_1812[12];
    CHBString m_1824;
    char m_1828[20];
    CFieldH m_1848;
    char m_1952[12];
    CStringList m_1964;
    CFieldR m_1980;
    CFieldH m_2064;
    CHBString m_2168;
    char m_2172[4];
    CHBBuffer m_2176;
    CHBBuffer m_2192;
    char m_2208[32];
    CFieldH m_2240;
    char m_2344[8];
    CFieldS m_2352;
    CHBString m_2472;
    char m_2476[80];
    CHBString m_2556;
    char m_2560[4];
    CHBString m_2564;
    CHBString m_2568;
    char m_2572[28];
};

CDirectoryRequest::CDirectoryRequest(CHBMemoryStream &stream)
{
    stream >> *this;
}
