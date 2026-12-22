/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-optimize-sibling-calls -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10CDialog276C1Ev=0x08757698 _ZTV10CDialog276=0x095e2944 _ZN11CDialogBaseC2Ev=0x08098884 _ZN8CDialog2C1Ev=0x0875da74 _ZTV8CDialog2=0x095e3cf0 _ZN8CDialog3C1Ev=0x0875e0f8 _ZTV8CDialog3=0x095e3de0 _ZN8CDialog4C1Ev=0x0875e48c _ZTV8CDialog4=0x095e3e58 _ZN8CDialog5C1Ev=0x0875e76c _ZTV8CDialog5=0x095e3ed0 _ZN9CDialog16C1Ev=0x0875f9a4 _ZTV9CDialog16=0x095e4220 _ZN8CDialog1C1Ev=0x0875fdf8 _ZTV8CDialog1=0x095e4298 _ZN9CDialog48C1Ev=0x08760cfc _ZTV9CDialog48=0x095e44b8 _ZN9CHBStringD1Ev=0x08077774 _ZN9CTextItemC1Ev=0x0809b87c _ZN10CStateListC1EiPK10CStateInfo=0x0809ca50 _ZN12CCommandListC1EiPK10CStateInfo=0x0809cc98 _ZN11CInputFieldC1ERK9CHBStringiiPFvvEii=0x08c57028 */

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

class CInputField {
public:
    CInputField(const CHBString &text, int size, int mode, CInputFilter filter, int flags, int mask);
    ~CInputField();

private:
    int m_0;
};

extern const CStateInfo info_09a6b9f8 __asm__("d_09a6b9f8");
extern const CStateInfo info_09a6ba18 __asm__("d_09a6ba18");
extern const CStateInfo info_09cf7108 __asm__("d_09cf7108");
extern const CStateInfo info_09cf7118 __asm__("d_09cf7118");
extern const CStateInfo info_09cf7128 __asm__("d_09cf7128");
extern const CStateInfo info_09cf7138 __asm__("d_09cf7138");
extern const CStateInfo info_09cf71e8 __asm__("d_09cf71e8");
extern const CStateInfo info_09cf71f8 __asm__("d_09cf71f8");
extern const CStateInfo info_09cf7208 __asm__("d_09cf7208");
extern const CStateInfo info_09cf7218 __asm__("d_09cf7218");
extern const CStateInfo info_09cf72d8 __asm__("d_09cf72d8");
extern const CStateInfo info_09cf72e8 __asm__("d_09cf72e8");
extern const CStateInfo info_09cf72f8 __asm__("d_09cf72f8");
extern const CStateInfo info_09cf7308 __asm__("d_09cf7308");
extern const CStateInfo info_09cf7318 __asm__("d_09cf7318");
extern const CStateInfo info_09cf7328 __asm__("d_09cf7328");
extern const CStateInfo info_09cf7338 __asm__("d_09cf7338");
extern const CStateInfo info_09cf7358 __asm__("d_09cf7358");
extern const CStateInfo info_09cf7368 __asm__("d_09cf7368");
extern const CStateInfo info_09cf7378 __asm__("d_09cf7378");
extern const CStateInfo info_09cf7388 __asm__("d_09cf7388");

class CDialogBase {
public:
    CDialogBase();
    ~CDialogBase();
    virtual void v0();

protected:
    struct State {
        int m_0;
        int m_4;
        int m_8;
        int m_12;
        int m_16;
    };
    int m_4;
    int m_8;
    int m_12;
    short m_16;
    char m_18[2];
    int m_20;
    char m_24[116];
    CItemSet m_140;
    CItemSet m_160;
    CItemRange m_180;
    char m_192[40];
    CItemSet m_232;
    CItemSet m_252;
    CItemSet m_272;
    CItemSet m_292;
    CItemSet m_312;

    State &state() { return *(State *)((char *)this + 188); }
};

class CDialog276 : public CDialogBase {
public:
    CDialog276();
    virtual void v0();

private:
    CStateList m_332;
    CInputField m_356;
};

CDialog276::CDialog276()
    : m_332(0, &info_09a6ba18),
      m_356(CHBString(), 11, 0, 0, 0, 63)
{
    m_4 = 1;
    state().m_4 = 1;
    m_8 = 0;
    state().m_12 = 1;
    m_12 = 1;
    m_16 = 276;
    state().m_8 = 0;
    state().m_16 = 0;
    m_20 = 0x9002;
    m_140.reset(2);
    m_140.add(&m_332);
    m_140.add(&m_356);
    m_272.reset(0);
    m_252.reset(0);
    m_232.reset(1);
    m_232.add(&m_332);
    m_180.assign(2, 0);
}

class CDialog2 : public CDialogBase {
public:
    CDialog2();
    virtual void v0();

private:
    CTextItem m_332;
    char m_336[64];
    CStateList m_400;
    CStateList m_424;
    CStateList m_448;
    CStateList m_472;
    CCommandList m_496;
    CStateList m_520;
    CInputField m_544;
    char m_548[44];
    CStateList m_592;
};

CDialog2::CDialog2()
    : m_332(),
      m_400(0, &info_09a6ba18),
      m_424(0, &info_09cf7388),
      m_448(0, &info_09cf7378),
      m_472(0, &info_09cf7368),
      m_496(0, &info_09a6b9f8),
      m_520(0, &info_09a6ba18),
      m_544(CHBString(), 32, 0, 0, 0, 63),
      m_592(0, &info_09cf7358)
{
    m_4 = 1;
    state().m_4 = 0;
    m_8 = 0;
    state().m_12 = 1;
    m_12 = 1;
    m_16 = 2;
    state().m_8 = 0;
    state().m_16 = 0;
    m_20 = 0x9003;
    m_140.reset(1);
    m_140.add(&m_332);
    m_272.reset(7);
    m_272.add(&m_544);
    m_272.add(&m_520);
    m_272.add(&m_592);
    m_272.add(&m_448);
    m_272.add(&m_496);
    m_272.add(&m_400);
    m_272.add(&m_332);
    m_252.reset(0);
    m_232.reset(1);
    m_232.add(&m_544);
    m_180.assign(1, 0);
}

class CDialog3 : public CDialogBase {
public:
    CDialog3();
    virtual void v0();

private:
    CStateList m_332;
    CCommandList m_356;
    CStateList m_380;
    CStateList m_404;
    CInputField m_428;
};

CDialog3::CDialog3()
    : m_332(0, &info_09cf7338),
      m_356(0, &info_09a6b9f8),
      m_380(0, &info_09cf7328),
      m_404(0, &info_09cf7318),
      m_428(CHBString(), 32, 0, 0, 0, 63)
{
    m_4 = 1;
    state().m_4 = 1;
    m_8 = 0;
    state().m_12 = 0;
    m_12 = 1;
    m_16 = 3;
    state().m_8 = 0;
    state().m_16 = 0;
    m_20 = 0x9000;
    m_140.reset(3);
    m_140.add(&m_428);
    m_140.add(&m_356);
    m_140.add(&m_380);
    m_272.reset(0);
    m_252.reset(0);
    m_232.reset(0);
    m_180.assign(3, 0);
}

class CDialog4 : public CDialogBase {
public:
    CDialog4();
    virtual void v0();

private:
    CStateList m_332;
    CStateList m_356;
    CStateList m_380;
    CInputField m_404;
};

CDialog4::CDialog4()
    : m_332(0, &info_09cf7308),
      m_356(0, &info_09cf72f8),
      m_380(0, &info_09cf72e8),
      m_404(CHBString(), 32, 0, 0, 0, 63)
{
    m_4 = 1;
    state().m_4 = 0;
    m_8 = 0;
    state().m_12 = 1;
    m_12 = 1;
    m_16 = 4;
    state().m_8 = 0;
    state().m_16 = 0;
    m_20 = 0x9004;
    m_140.reset(1);
    m_140.add(&m_356);
    m_272.reset(0);
    m_252.reset(2);
    m_252.add(&m_404);
    m_252.add(&m_356);
    m_232.reset(0);
    m_180.assign(1, 0);
}

class CDialog5 : public CDialogBase {
public:
    CDialog5();
    virtual void v0();

private:
    CInputField m_332;
    char m_336[44];
    CStateList m_380;
    CStateList m_404;
};

CDialog5::CDialog5()
    : m_332(CHBString(), 32, 0, 0, 0, 63),
      m_380(0, &info_09a6ba18),
      m_404(0, &info_09cf72d8)
{
    m_4 = 1;
    state().m_4 = 0;
    m_8 = 0;
    state().m_12 = 1;
    m_16 = 5;
    m_12 = 1;
    state().m_8 = 0;
    state().m_16 = 0;
    m_20 = 1;
    m_140.reset(0);
    m_272.reset(3);
    m_272.add(&m_332);
    m_272.add(&m_380);
    m_272.add(&m_404);
    m_252.reset(0);
    m_232.reset(0);
    m_180.assign(0, 0);
}

class CDialog16 : public CDialogBase {
public:
    CDialog16();
    virtual void v0();

private:
    CInputField m_332;
    char m_336[44];
    CStateList m_380;
    CInputField m_404;
    char m_408[44];
    CStateList m_452;
    CStateList m_476;
    CInputField m_500;
    char m_504[44];
    CInputField m_548;
    char m_552[44];
    CInputField m_596;
};

CDialog16::CDialog16()
    : m_332(CHBString(), 32, 0, 0, 0, 63),
      m_380(0, &info_09cf7218),
      m_404(CHBString(), 32, 0, 0, 0, 63),
      m_452(0, &info_09a6ba18),
      m_476(0, &info_09cf7208),
      m_500(CHBString(), 32, 0, 0, 0, 63),
      m_548(CHBString(), 32, 0, 0, 0, 63),
      m_596(CHBString(), 256, 0, 0, 0, 63)
{
    m_4 = 1;
    state().m_4 = 0;
    m_8 = 0;
    state().m_12 = 1;
    m_12 = 1;
    m_16 = 16;
    state().m_8 = 0;
    state().m_16 = 0;
    m_20 = 0x9002;
    m_140.reset(1);
    m_140.add(&m_596);
    m_272.reset(0);
    m_252.reset(0);
    m_232.reset(5);
    m_232.add(&m_548);
    m_232.add(&m_332);
    m_232.add(&m_452);
    m_232.add(&m_404);
    m_232.add(&m_500);
    m_180.assign(1, 0);
}

class CDialog1 : public CDialogBase {
public:
    CDialog1();
    virtual void v0();

private:
    CStateList m_332;
    CStateList m_356;
    CTextItem m_380;
    char m_384[64];
    CStateList m_448;
    CCommandList m_472;
    CCommandList m_496;
    CTextItem m_520;
};

CDialog1::CDialog1()
    : m_332(0, &info_09a6ba18),
      m_356(0, &info_09cf71f8),
      m_380(),
      m_448(0, &info_09cf71e8),
      m_472(0, &info_09a6b9f8),
      m_496(0, &info_09a6b9f8),
      m_520()
{
    m_4 = 1;
    state().m_4 = 0;
    m_8 = 0;
    state().m_12 = 1;
    m_16 = 1;
    m_12 = 1;
    state().m_8 = 0;
    state().m_16 = 0;
    m_20 = 0x9003;
    m_140.reset(2);
    m_140.add(&m_472);
    m_140.add(&m_520);
    m_272.reset(3);
    m_272.add(&m_448);
    m_272.add(&m_496);
    m_272.add(&m_380);
    m_252.reset(0);
    m_232.reset(1);
    m_232.add(&m_472);
    m_180.assign(2, 0);
}

class CDialog48 : public CDialogBase {
public:
    CDialog48();
    virtual void v0();

private:
    CStateList m_332;
    CInputField m_356;
    char m_360[44];
    CStateList m_404;
    CStateList m_428;
    CStateList m_452;
};

CDialog48::CDialog48()
    : m_332(0, &info_09cf7138),
      m_356(CHBString(), 32, 0, 0, 0, 63),
      m_404(0, &info_09cf7128),
      m_428(0, &info_09cf7118),
      m_452(0, &info_09cf7108)
{
    m_4 = 1;
    state().m_4 = 0;
    m_8 = 0;
    state().m_12 = 1;
    m_12 = 1;
    m_16 = 48;
    state().m_8 = 0;
    state().m_16 = 0;
    m_20 = 0x9001;
    m_140.reset(1);
    m_140.add(&m_404);
    m_272.reset(2);
    m_272.add(&m_428);
    m_272.add(&m_356);
    m_252.reset(0);
    m_232.reset(0);
    m_180.assign(1, 0);
}
