/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-optimize-sibling-calls -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CPlayer1056C1Ev=0x08750074 _ZTV11CPlayer1056=0x095e13c8 _ZN11CPlayerBaseC2Ei=0x08c60388 _ZN11CPlayer1043C1Ev=0x08750164 _ZTV11CPlayer1043=0x095e1354 _ZN8CMenu260C1Ev=0x0874da18 _ZTV8CMenu260=0x095e1124 _ZN9CMenuBaseC2Ei=0x08186ecc _ZN8CList512C1Ev=0x0874dcd8 _ZTV8CList512=0x095e1194 _ZN9CListBaseC2Ei=0x08186f10 _ZN10CEditor513C1Ev=0x0874def4 _ZTV10CEditor513=0x095e1204 _ZN11CEditorBaseC2Ei=0x08186f54 _ZN11CEditor3072C1Ev=0x0874f090 _ZTV11CEditor3072=0x095e166c _ZN12CBrowser3361C1Ev=0x08750be8 _ZTV12CBrowser3361=0x095e174c _ZN12CBrowserBaseC2Ei=0x08c628a0 _ZN9CMenu3345C1Ev=0x087545e8 _ZTV9CMenu3345=0x095e20bc _ZN9CHBStringD1Ev=0x08077774 _ZN9CItemListC1Ev=0x08098974 _ZN10CStateListC1EiPK10CStateInfo=0x0809ca50 _ZN12CCommandListC1EiPK10CStateInfo=0x0809cc98 _ZN11CToggleListC1EiPK10CStateInfo=0x0809cdf4 _ZN10CValueListC1EiPK10CStateInfo=0x0809cf20 _ZN6CLabelC1Ev=0x081b8ff4 _ZN11CInputFieldC1ERK9CHBStringiiPFvvEii=0x08c57028 */

#include "CHBString.h"

typedef void (*CInputFilter)();

class CViewContext {
public:
    static CViewContext *current() __asm__("FUN_08c59114");
    int language() __asm__("FUN_08c594e0");
};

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

class CItemList {
public:
    CItemList();
    ~CItemList();
    void append(void *const &item) __asm__("FUN_0805f580");

private:
    int m_0[4];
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

class CLabel {
public:
    CLabel();
    ~CLabel();

private:
    int m_0[4];
};

class CInputField {
public:
    CInputField(const CHBString &text, int size, int mode, CInputFilter filter, int flags, int mask);
    ~CInputField();

private:
    int m_0;
};

void filter0() __asm__("FUN_08c7ac40");
extern const CStateInfo info_09a6b9d8 __asm__("d_09a6b9d8");
extern const CStateInfo info_09a6b9f8 __asm__("d_09a6b9f8");
extern const CStateInfo info_09a6ba18 __asm__("d_09a6ba18");
extern const CStateInfo info_09cf6e58 __asm__("d_09cf6e58");
extern const CStateInfo info_09cf6e78 __asm__("d_09cf6e78");

class CPlayerBase {
public:
    CPlayerBase(int language);
    ~CPlayerBase();
    virtual void v0();

protected:
    char m_4[12];
    int m_16;
    int m_20;
    short m_24;
    char m_26[2];
    int m_28;
    char m_32[200];
    int m_232;
    CItemSet m_236;
    CItemSet m_256;
    CItemSet m_276;
    CItemSet m_296;
    CItemSet m_316;
    CItemSet m_336;
    CItemSet m_356;
    CItemRange m_376;
    CItemRange m_388;
    CItemRange m_400;
    CItemRange m_412;
};

class CMenuBase {
public:
    CMenuBase(int language);
    ~CMenuBase();
    virtual void v0();

protected:
    char m_4[12];
    int m_16;
    int m_20;
    short m_24;
    char m_26[2];
    int m_28;
    char m_32[200];
    int m_232;
    CItemSet m_236;
    CItemSet m_256;
    CItemSet m_276;
    CItemSet m_296;
    CItemSet m_316;
    CItemSet m_336;
    CItemSet m_356;
    CItemRange m_376;
    CItemRange m_388;
    CItemRange m_400;
    CItemRange m_412;
};

class CListBase {
public:
    CListBase(int language);
    ~CListBase();
    virtual void v0();

protected:
    char m_4[12];
    int m_16;
    int m_20;
    short m_24;
    char m_26[2];
    int m_28;
    char m_32[200];
    int m_232;
    CItemSet m_236;
    CItemSet m_256;
    CItemSet m_276;
    CItemSet m_296;
    CItemSet m_316;
    CItemSet m_336;
    CItemSet m_356;
    CItemRange m_376;
    CItemRange m_388;
    CItemRange m_400;
    CItemRange m_412;
};

class CEditorBase {
public:
    CEditorBase(int language);
    ~CEditorBase();
    virtual void v0();

protected:
    char m_4[12];
    int m_16;
    int m_20;
    short m_24;
    char m_26[2];
    int m_28;
    char m_32[200];
    int m_232;
    CItemSet m_236;
    CItemSet m_256;
    CItemSet m_276;
    CItemSet m_296;
    CItemSet m_316;
    CItemSet m_336;
    CItemSet m_356;
    CItemRange m_376;
    CItemRange m_388;
    CItemRange m_400;
    CItemRange m_412;
};

class CBrowserBase {
public:
    CBrowserBase(int language);
    ~CBrowserBase();
    virtual void v0();

protected:
    char m_4[12];
    int m_16;
    int m_20;
    short m_24;
    char m_26[2];
    int m_28;
    char m_32[200];
    int m_232;
    CItemSet m_236;
    CItemSet m_256;
    CItemSet m_276;
    CItemSet m_296;
    CItemSet m_316;
    CItemSet m_336;
    CItemSet m_356;
    CItemRange m_376;
    CItemRange m_388;
    CItemRange m_400;
    CItemRange m_412;
};

class CPlayer1056 : public CPlayerBase {
public:
    CPlayer1056();
    virtual void v0();

private:
    unsigned char m_424;
    unsigned char m_425;
    char m_426[2];
    int m_428;
    char m_432[8];
    CLabel m_440;
    CItemList m_456;
    CItemList m_472;
    CLabel m_488;
};

CPlayer1056::CPlayer1056()
    : CPlayerBase(CViewContext::current()->language()),
      m_440(),
      m_456(),
      m_472(),
      m_488()
{
    m_16 = 1;
    m_232 = 1;
    m_20 = 0;
    m_24 = 1056;
    m_424 = 99;
    m_425 = 4;
    m_428 = 1;
    m_28 = 0x9000;
    m_376.assign(m_424, 0);
    m_388.assign(m_424, 0);
    m_400.assign(1, 0);
    m_412.assign(1, 0);
}

class CPlayer1043 : public CPlayerBase {
public:
    CPlayer1043();
    virtual void v0();

private:
    unsigned char m_424;
    unsigned char m_425;
    char m_426[2];
    int m_428;
    char m_432[8];
    CLabel m_440;
    CItemList m_456;
    CItemList m_472;
};

CPlayer1043::CPlayer1043()
    : CPlayerBase(CViewContext::current()->language()),
      m_440(),
      m_456(),
      m_472()
{
    m_16 = 1;
    m_232 = 1;
    m_20 = 0;
    m_24 = 1043;
    m_424 = 6;
    m_425 = 3;
    m_428 = 1;
    m_28 = 0x9003;
    m_376.assign(m_424, 0);
    m_388.assign(m_424, 0);
    m_400.assign(1, 0);
    m_412.assign(1, 0);
}

class CMenu260 : public CMenuBase {
public:
    CMenu260();
    virtual void v0();

private:
    CInputField m_424;
    char m_428[44];
    CStateList m_472;
    CStateList m_496;
    CCommandList m_520;
};

CMenu260::CMenu260()
    : CMenuBase(CViewContext::current()->language()),
      m_424(CHBString(), 11, 0, filter0, 0, 63),
      m_472(0, &info_09a6ba18),
      m_496(0, &info_09a6ba18),
      m_520(0, &info_09a6b9f8)
{
    m_20 = 0;
    m_16 = 1;
    m_232 = 1;
    m_24 = 260;
    m_28 = 0x9002;
    m_336.reset(2);
    m_336.add(&m_472);
    m_336.add(&m_424);
    m_236.reset(0);
    m_296.reset(0);
    m_316.reset(1);
    m_316.add(&m_472);
    m_388.assign(2, 0);
    m_376.assign(1, 0);
    m_400.assign(0, 0);
    m_412.assign(0, 0);
}

class CList512 : public CListBase {
public:
    CList512();
    virtual void v0();

private:
    CStateList m_424;
    CStateList m_448;
    CCommandList m_472;
};

CList512::CList512()
    : CListBase(CViewContext::current()->language()),
      m_424(0, &info_09cf6e78),
      m_448(0, &info_09a6ba18),
      m_472(0, &info_09a6b9f8)
{
    m_16 = 1;
    m_20 = 0;
    m_232 = 1;
    m_24 = 512;
    m_28 = 0x9003;
    m_336.add(&m_424);
    m_236.add(&m_424);
    m_388.assign(1, 0);
    m_376.assign(1, 0);
    m_400.assign(1, 0);
    m_412.assign(1, 0);
}

class CEditor513 : public CEditorBase {
public:
    CEditor513();
    virtual void v0();

private:
    unsigned char m_424;
    char m_425[3];
    CToggleList m_428;
    CToggleList m_452;
    CToggleList m_476;
};

CEditor513::CEditor513()
    : CEditorBase(CViewContext::current()->language()),
      m_428(-2147483647, &info_09cf6e58),
      m_452(-2147483647, &info_09cf6e58),
      m_476(-2147483647, &info_09cf6e58)
{
    m_16 = 1;
    m_20 = 0;
    m_232 = 1;
    m_24 = 513;
    m_424 = 3;
    m_28 = 0x9000;
    m_336.reset(2);
    m_336.add(&m_428);
    m_336.add(&m_452);
    m_336.add(&m_476);
    m_236.reset(0);
    m_296.reset(0);
    m_376.assign(m_424, 0);
    m_388.assign(m_424, 0);
    m_412.assign(m_276.count(), 0);
    m_400.assign(m_256.count(), 0);
}

class CEditor3072 : public CEditorBase {
public:
    CEditor3072();
    virtual void v0();

private:
    unsigned char m_424;
    char m_425[3];
    CCommandList m_428;
    CCommandList m_452;
    CValueList m_476;
    CStateList m_500;
};

CEditor3072::CEditor3072()
    : CEditorBase(CViewContext::current()->language()),
      m_428(0, &info_09a6b9f8),
      m_452(0, &info_09a6b9f8),
      m_476(0, &info_09a6b9d8),
      m_500(0, &info_09a6ba18)
{
    m_16 = 1;
    m_20 = 0;
    m_232 = 1;
    m_24 = 3072;
    m_424 = 3;
    m_28 = 0x901f;
    m_336.reset(2);
    m_336.add(&m_428);
    m_336.add(&m_452);
    m_336.add(&m_476);
    m_236.reset(2);
    m_236.add(&m_428);
    m_236.add(&m_452);
    m_236.add(&m_476);
    m_296.reset(2);
    m_296.add(&m_428);
    m_296.add(&m_452);
    m_296.add(&m_476);
    m_256.add(&m_500);
    m_276.add(&m_500);
    m_376.assign(m_424, 0);
    m_388.assign(m_424, 0);
    m_412.assign(m_276.count(), 0);
    m_400.assign(m_256.count(), 0);
}

class CBrowser3361 : public CBrowserBase {
public:
    CBrowser3361();
    virtual void v0();

private:
    int m_424;
    char m_428[12];
    CValueList m_440;
    CValueList m_464;
    CValueList m_488;
    CValueList m_512;
    CValueList m_536;
    CValueList m_560;
    CItemList m_584;
};

CBrowser3361::CBrowser3361()
    : CBrowserBase(CViewContext::current()->language()),
      m_440(0, &info_09a6b9d8),
      m_464(0, &info_09a6b9d8),
      m_488(0, &info_09a6b9d8),
      m_512(0, &info_09a6b9d8),
      m_536(0, &info_09a6b9d8),
      m_560(0, &info_09a6b9d8),
      m_584()
{
    m_16 = 1;
    m_232 = 1;
    m_20 = 0;
    m_24 = 3361;
    m_424 = 6;
    m_584.append(&m_440);
    m_584.append(&m_464);
    m_584.append(&m_488);
    m_584.append(&m_512);
    m_584.append(&m_536);
    m_584.append(&m_560);
    m_28 = 0x9000;
    m_336.add(&m_440);
    m_336.add(&m_464);
    m_336.add(&m_488);
    m_336.add(&m_512);
    m_336.add(&m_536);
    m_336.add(&m_560);
    m_376.assign(m_424, 0);
    m_388.assign(m_424, 0);
    m_400.assign(1, 0);
    m_412.assign(1, 0);
}

class CMenu3345 : public CMenuBase {
public:
    CMenu3345();
    virtual void v0();

private:
    CCommandList m_424;
};

CMenu3345::CMenu3345()
    : CMenuBase(CViewContext::current()->language()),
      m_424(0, &info_09a6b9f8)
{
    m_16 = 1;
    m_20 = 0;
    m_232 = 1;
    m_24 = 3345;
    m_28 = 0x9002;
    m_336.reset(1);
    m_336.add(&m_424);
    m_236.reset(0);
    m_296.reset(0);
    m_316.reset(1);
    m_388.assign(1, 0);
    m_376.assign(1, 0);
    m_400.assign(0, 0);
    m_412.assign(0, 0);
}
