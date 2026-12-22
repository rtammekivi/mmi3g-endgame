/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-optimize-sibling-calls -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10CPanel3072C1Ev=0x0874d104 _ZTV10CPanel3072=0x095e0fa8 _ZN10CPanelBaseC2Ev=0x080ab738 _ZN10CPanel3073C1Ev=0x0874d4f0 _ZTV10CPanel3073=0x095e1040 _ZN9CPanel273C1Ev=0x08755728 _ZTV9CPanel273=0x095e21dc _ZN9CPanel274C1Ev=0x08755a6c _ZTV9CPanel274=0x095e2274 _ZN10CPanel1122C1Ev=0x08756d74 _ZTV10CPanel1122=0x095e26cc _ZN10CPanel1024C1Ev=0x08759564 _ZTV10CPanel1024=0x095e2d20 _ZN11CPanel1122xC1Ev=0x08759eb8 _ZTV11CPanel1122x=0x095e2f98 _ZN8CPanel34C1Ev=0x0875d72c _ZTV8CPanel34=0x095e3c58 _ZN9CPanel272C1Ev=0x0875ebb0 _ZTV9CPanel272=0x095e3fc0 _ZN8CPanel35C1Ev=0x0875eebc _ZTV8CPanel35=0x095e4058 _ZN8CPanel36C1Ev=0x0875f2fc _ZTV8CPanel36=0x095e40f0 _ZN9CPanel256C1Ev=0x0875f760 _ZTV9CPanel256=0x095e4188 _ZN8CPanel32C1Ev=0x087600d0 _ZTV8CPanel32=0x095e4310 _ZN8CPanel33C1Ev=0x087605f8 _ZTV8CPanel33=0x095e43a8 _ZN9CHBStringD1Ev=0x08077774 _ZN9CTextItemC1Ev=0x0809b87c _ZN11CTextBufferC1Ei=0x0809b8c0 _ZN10CStateListC1EiPK10CStateInfo=0x0809ca50 _ZN12CCommandListC1EiPK10CStateInfo=0x0809cc98 _ZN11CToggleListC1EiPK10CStateInfo=0x0809cdf4 _ZN10CValueListC1EiPK10CStateInfo=0x0809cf20 _ZN12CSoftKeyListC1Ei=0x0809e614 _ZN11CInputFieldC1ERK9CHBStringiiPFvvEii=0x08c57028 */

#include "CHBString.h"

typedef void (*CInputFilter)();

class CItemSet {
public:
    void reset(int mode) __asm__("FUN_0809e120");
    void add(void *item) __asm__("FUN_0809e178");
    int count() const __asm__("FUN_0809e080");

private:
    int m_0[5];
};

class CItemRange {
public:
    void assign(int first, int last) __asm__("FUN_0809b69c");

private:
    int m_0[3];
};

struct CStateInfo;

class CTextItem {
public:
    CTextItem();
    ~CTextItem();

private:
    int m_0;
};

class CTextBuffer {
public:
    CTextBuffer(int size);
    ~CTextBuffer();

private:
    int m_0;
};

class CStateList {
public:
    CStateList(int state, const CStateInfo *info);
    ~CStateList();

private:
    int m_0[6];
};

class CCommandList {
public:
    CCommandList(int state, const CStateInfo *info);
    ~CCommandList();

private:
    int m_0[6];
};

class CToggleList {
public:
    CToggleList(int state, const CStateInfo *info);
    ~CToggleList();

private:
    int m_0[6];
};

class CValueList {
public:
    CValueList(int state, const CStateInfo *info);
    ~CValueList();

private:
    int m_0[6];
};

class CSoftKeyList {
public:
    CSoftKeyList(int state);
    ~CSoftKeyList();

private:
    int m_0[5];
};

class CInputField {
public:
    CInputField(const CHBString &text, int size, int mode, CInputFilter filter, int flags, int mask);
    ~CInputField();

private:
    int m_0;
};

extern const CStateInfo info_09a6b9d8 __asm__("d_09a6b9d8");
extern const CStateInfo info_09a6b9f8 __asm__("d_09a6b9f8");
extern const CStateInfo info_09a6ba18 __asm__("d_09a6ba18");
extern const CStateInfo info_09cf6d98 __asm__("d_09cf6d98");
extern const CStateInfo info_09cf6da8 __asm__("d_09cf6da8");
extern const CStateInfo info_09cf6db8 __asm__("d_09cf6db8");
extern const CStateInfo info_09cf6f88 __asm__("d_09cf6f88");
extern const CStateInfo info_09cf7098 __asm__("d_09cf7098");
extern const CStateInfo info_09cf70a8 __asm__("d_09cf70a8");
extern const CStateInfo info_09cf70d8 __asm__("d_09cf70d8");
extern const CStateInfo info_09cf7178 __asm__("d_09cf7178");
extern const CStateInfo info_09cf7188 __asm__("d_09cf7188");
extern const CStateInfo info_09cf7198 __asm__("d_09cf7198");
extern const CStateInfo info_09cf71a8 __asm__("d_09cf71a8");
extern const CStateInfo info_09cf71b8 __asm__("d_09cf71b8");
extern const CStateInfo info_09cf71c8 __asm__("d_09cf71c8");
extern const CStateInfo info_09cf71d8 __asm__("d_09cf71d8");
extern const CStateInfo info_09cf7228 __asm__("d_09cf7228");
extern const CStateInfo info_09cf7238 __asm__("d_09cf7238");
extern const CStateInfo info_09cf7248 __asm__("d_09cf7248");
extern const CStateInfo info_09cf7258 __asm__("d_09cf7258");
extern const CStateInfo info_09cf7268 __asm__("d_09cf7268");
extern const CStateInfo info_09cf7278 __asm__("d_09cf7278");
extern const CStateInfo info_09cf7288 __asm__("d_09cf7288");
extern const CStateInfo info_09cf7298 __asm__("d_09cf7298");
extern const CStateInfo info_09cf72a8 __asm__("d_09cf72a8");
extern const CStateInfo info_09cf72b8 __asm__("d_09cf72b8");
extern const CStateInfo info_09cf72c8 __asm__("d_09cf72c8");
extern const CStateInfo info_09cf7398 __asm__("d_09cf7398");
extern const CStateInfo info_09cf73a8 __asm__("d_09cf73a8");

class CPanelRoot {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();

protected:
    int m_4;
    int m_8;
    int m_12;
    short m_16;
    char m_18[2];
    int m_20;
    char m_24[116];
};

class CPanelEvents {
public:
    virtual void e0();
};

class CPanelBase : public CPanelRoot, public CPanelEvents {
public:
    CPanelBase();
    ~CPanelBase();

protected:
    char m_144[12];
    CItemSet m_156;
    CItemSet m_176;
    CItemSet m_196;
    CItemSet m_216;
    CItemSet m_236;
    char m_256[12];
    CItemRange m_268;
    char m_280[12];
    int m_292;
    char m_296[16];
    int m_312;
    int m_316;
    char m_320[36];
};

class CPanel3072 : public CPanelBase {
public:
    CPanel3072();
    virtual void v0();

private:
    CTextItem m_356;
    char m_360[64];
    CStateList m_424;
    CCommandList m_448;
    CStateList m_472;
    CStateList m_496;
};

CPanel3072::CPanel3072()
    : m_356(),
      m_424(0, &info_09a6ba18),
      m_448(0, &info_09a6b9f8),
      m_472(0, &info_09cf6db8),
      m_496(0, &info_09cf6da8)
{
    m_4 = 1;
    m_12 = 1;
    m_8 = 0;
    m_16 = 3072;
    m_316 = 0;
    m_292 = 0;
    m_312 = 0;
    m_20 = 0x9004;
    m_196.reset(1);
    m_196.add(&m_356);
    m_156.reset(0);
    m_176.reset(4);
    m_176.add(&m_424);
    m_176.add(&m_448);
    m_176.add(&m_472);
    m_176.add(&m_496);
    m_236.reset(0);
    m_268.assign(1, 0);
}

class CPanel3073 : public CPanelBase {
public:
    CPanel3073();
    virtual void v0();

private:
    CStateList m_356;
    CTextItem m_380;
};

CPanel3073::CPanel3073()
    : m_356(0, &info_09cf6d98),
      m_380()
{
    m_4 = 1;
    m_12 = 1;
    m_8 = 0;
    m_16 = 3073;
    m_316 = 0;
    m_292 = 0;
    m_312 = 0;
    m_20 = 0x9004;
    m_196.reset(1);
    m_196.add(&m_380);
    m_156.reset(0);
    m_176.reset(2);
    m_176.add(&m_356);
    m_176.add(&m_380);
    m_236.reset(0);
    m_268.assign(1, 0);
}

class CPanel273 : public CPanelBase {
public:
    CPanel273();
    virtual void v0();

private:
    CStateList m_356;
    CTextBuffer m_380;
    char m_384[64];
    CStateList m_448;
};

CPanel273::CPanel273()
    : m_356(0, &info_09a6ba18),
      m_380(60),
      m_448(0, &info_09a6ba18)
{
    m_4 = 1;
    m_12 = 1;
    m_8 = 0;
    m_16 = 273;
    m_316 = 0;
    m_292 = 0;
    m_312 = 0;
    m_20 = 0x9804;
    m_196.reset(1);
    m_196.add(&m_448);
    m_156.reset(0);
    m_176.reset(3);
    m_176.add(&m_448);
    m_176.add(&m_356);
    m_176.add(&m_380);
    m_236.reset(0);
    m_268.assign(1, 0);
}

class CPanel274 : public CPanelBase {
public:
    CPanel274();
    virtual void v0();

private:
    CStateList m_356;
};

CPanel274::CPanel274()
    : m_356(0, &info_09a6ba18)
{
    m_4 = 1;
    m_12 = 1;
    m_8 = 0;
    m_16 = 274;
    m_316 = 0;
    m_292 = 0;
    m_312 = 0;
    m_20 = 0x9804;
    m_196.reset(1);
    m_196.add(&m_356);
    m_156.reset(0);
    m_176.reset(1);
    m_176.add(&m_356);
    m_236.reset(0);
    m_268.assign(1, 0);
}

class CPanel1122 : public CPanelBase {
public:
    CPanel1122();
    virtual void v0();

private:
    CStateList m_356;
    CStateList m_380;
    CStateList m_404;
    CStateList m_428;
    CValueList m_452;
};

CPanel1122::CPanel1122()
    : m_356(0, &info_09a6ba18),
      m_380(0, &info_09a6ba18),
      m_404(0, &info_09a6ba18),
      m_428(0, &info_09cf6f88),
      m_452(0, &info_09a6b9d8)
{
    m_4 = 1;
    m_12 = 1;
    m_8 = 0;
    m_16 = 1122;
    m_316 = 0;
    m_292 = 0;
    m_312 = 0;
    m_20 = 0x8001;
    m_196.reset(0);
    m_156.reset(5);
    m_156.add(&m_356);
    m_156.add(&m_380);
    m_156.add(&m_404);
    m_156.add(&m_428);
    m_156.add(&m_452);
    m_176.reset(0);
    m_236.reset(0);
    m_268.assign(0, 0);
}

class CPanel1024 : public CPanelBase {
public:
    CPanel1024();
    virtual void v0();

private:
    CStateList m_356;
};

CPanel1024::CPanel1024()
    : m_356(0, &info_09cf70d8)
{
    m_4 = 1;
    m_12 = 1;
    m_8 = 0;
    m_16 = 1024;
    m_316 = 0;
    m_292 = 0;
    m_312 = 0;
    m_20 = 0x9004;
    m_196.reset(1);
    m_156.reset(0);
    m_176.reset(1);
    m_176.add(&m_356);
    m_236.reset(0);
    m_268.assign(1, 0);
}

class CPanel1122x : public CPanelBase {
public:
    CPanel1122x();
    virtual void v0();

private:
    CStateList m_356;
    CStateList m_380;
    CStateList m_404;
    CStateList m_428;
    CValueList m_452;
};

CPanel1122x::CPanel1122x()
    : m_356(0, &info_09a6ba18),
      m_380(0, &info_09cf70a8),
      m_404(0, &info_09a6ba18),
      m_428(0, &info_09cf7098),
      m_452(0, &info_09a6b9d8)
{
    m_4 = 1;
    m_12 = 1;
    m_8 = 0;
    m_16 = 1122;
    m_316 = 0;
    m_292 = 0;
    m_312 = 0;
    m_20 = 0x8001;
    m_196.reset(0);
    m_156.reset(5);
    m_156.add(&m_356);
    m_156.add(&m_380);
    m_156.add(&m_404);
    m_156.add(&m_428);
    m_156.add(&m_452);
    m_176.reset(0);
    m_236.reset(0);
    m_268.assign(0, 0);
}

class CPanel34 : public CPanelBase {
public:
    CPanel34();
    virtual void v0();

private:
    CStateList m_356;
    CStateList m_380;
    CSoftKeyList m_404;
    CStateList m_424;
};

CPanel34::CPanel34()
    : m_356(0, &info_09a6ba18),
      m_380(0, &info_09cf73a8),
      m_404(0),
      m_424(0, &info_09cf7398)
{
    m_4 = 1;
    m_12 = 1;
    m_8 = 0;
    m_16 = 34;
    m_316 = 0;
    m_292 = 0;
    m_312 = 0;
    m_20 = 0x9804;
    m_196.reset(1);
    m_196.add(&m_404);
    m_156.reset(0);
    m_176.reset(1);
    m_176.add(&m_356);
    m_236.reset(0);
    m_268.assign(1, 0);
}

class CPanel272 : public CPanelBase {
public:
    CPanel272();
    virtual void v0();

private:
    CStateList m_356;
    CStateList m_380;
    CCommandList m_404;
};

CPanel272::CPanel272()
    : m_356(0, &info_09cf72c8),
      m_380(0, &info_09cf72b8),
      m_404(0, &info_09cf72a8)
{
    m_4 = 1;
    m_12 = 1;
    m_8 = 0;
    m_16 = 272;
    m_316 = 0;
    m_292 = 0;
    m_312 = 0;
    m_20 = 0x9804;
    m_196.reset(1);
    m_196.add(&m_404);
    m_156.reset(0);
    m_176.reset(1);
    m_176.add(&m_404);
    m_236.reset(0);
    m_268.assign(1, 0);
}

class CPanel35 : public CPanelBase {
public:
    CPanel35();
    virtual void v0();

private:
    CStateList m_356;
    CStateList m_380;
    CTextBuffer m_404;
    char m_408[64];
    CToggleList m_472;
    CStateList m_496;
    CCommandList m_520;
};

CPanel35::CPanel35()
    : m_356(0, &info_09a6ba18),
      m_380(0, &info_09cf7298),
      m_404(4032),
      m_472(0, &info_09cf7288),
      m_496(0, &info_09cf7278),
      m_520(0, &info_09a6b9f8)
{
    m_4 = 1;
    m_12 = 1;
    m_8 = 0;
    m_16 = 35;
    m_316 = 0;
    m_292 = 0;
    m_312 = 0;
    m_20 = 0x9804;
    m_196.reset(2);
    m_196.add(&m_520);
    m_196.add(&m_404);
    m_156.reset(0);
    m_176.reset(2);
    m_176.add(&m_356);
    m_176.add(&m_472);
    m_236.reset(0);
    m_268.assign(2, 0);
}

class CPanel36 : public CPanelBase {
public:
    CPanel36();
    virtual void v0();

private:
    CStateList m_356;
    CStateList m_380;
    CTextBuffer m_404;
    char m_408[64];
    CToggleList m_472;
    CStateList m_496;
};

CPanel36::CPanel36()
    : m_356(0, &info_09a6ba18),
      m_380(0, &info_09cf7268),
      m_404(4032),
      m_472(0, &info_09cf7258),
      m_496(0, &info_09cf7248)
{
    m_4 = 1;
    m_12 = 1;
    m_8 = 0;
    m_16 = 36;
    m_316 = 0;
    m_292 = 0;
    m_312 = 0;
    m_20 = 0x9804;
    m_196.reset(3);
    m_196.add(&m_356);
    m_196.add(&m_472);
    m_196.add(&m_404);
    m_156.reset(0);
    m_176.reset(2);
    m_176.add(&m_356);
    m_176.add(&m_472);
    m_236.reset(0);
    m_268.assign(3, 0);
}

class CPanel256 : public CPanelBase {
public:
    CPanel256();
    virtual void v0();

private:
    CStateList m_356;
    CStateList m_380;
};

CPanel256::CPanel256()
    : m_356(0, &info_09cf7238),
      m_380(0, &info_09cf7228)
{
    m_4 = 1;
    m_12 = 1;
    m_8 = 0;
    m_16 = 256;
    m_316 = 0;
    m_292 = 0;
    m_312 = 0;
    m_20 = 0x8001;
    m_196.reset(0);
    m_156.reset(1);
    m_176.reset(0);
    m_236.reset(0);
    m_268.assign(0, 0);
}

class CPanel32 : public CPanelBase {
public:
    CPanel32();
    virtual void v0();

private:
    CStateList m_356;
    CInputField m_380;
    char m_384[44];
    CStateList m_428;
    CStateList m_452;
    CInputField m_476;
    char m_480[44];
    CStateList m_524;
    CInputField m_548;
    char m_552[44];
    CToggleList m_596;
};

CPanel32::CPanel32()
    : m_356(0, &info_09a6ba18),
      m_380(CHBString(), 32, 0, 0, 0, 63),
      m_428(0, &info_09cf71d8),
      m_452(0, &info_09a6ba18),
      m_476(CHBString(), 200, 0, 0, 0, 63),
      m_524(0, &info_09cf71c8),
      m_548(CHBString(), 32, 0, 0, 0, 63),
      m_596(0, &info_09cf71b8)
{
    m_4 = 1;
    m_12 = 1;
    m_8 = 0;
    m_16 = 32;
    m_316 = 0;
    m_292 = 0;
    m_312 = 0;
    m_20 = 0x9004;
    m_196.reset(2);
    m_196.add(&m_356);
    m_196.add(&m_596);
    m_156.reset(0);
    m_176.reset(4);
    m_176.add(&m_548);
    m_176.add(&m_380);
    m_176.add(&m_452);
    m_176.add(&m_476);
    m_236.reset(0);
    m_268.assign(2, 0);
}

class CPanel33 : public CPanelBase {
public:
    CPanel33();
    virtual void v0();

private:
    CStateList m_356;
    CStateList m_380;
    CInputField m_404;
    char m_408[44];
    CStateList m_452;
    CStateList m_476;
    CStateList m_500;
    CInputField m_524;
    char m_528[44];
    CToggleList m_572;
};

CPanel33::CPanel33()
    : m_356(0, &info_09a6ba18),
      m_380(0, &info_09cf71a8),
      m_404(CHBString(), 32, 0, 0, 0, 63),
      m_452(0, &info_09cf7198),
      m_476(0, &info_09a6ba18),
      m_500(0, &info_09cf7188),
      m_524(CHBString(), 32, 0, 0, 0, 63),
      m_572(0, &info_09cf7178)
{
    m_4 = 1;
    m_12 = 1;
    m_8 = 0;
    m_16 = 33;
    m_316 = 0;
    m_292 = 0;
    m_312 = 0;
    m_20 = 0x9804;
    m_196.reset(2);
    m_196.add(&m_356);
    m_196.add(&m_572);
    m_156.reset(0);
    m_176.reset(4);
    m_176.add(&m_524);
    m_176.add(&m_404);
    m_176.add(&m_476);
    m_176.add(&m_380);
    m_236.reset(0);
    m_268.assign(2, 0);
}
