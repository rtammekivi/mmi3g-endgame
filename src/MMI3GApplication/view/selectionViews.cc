/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-optimize-sibling-calls -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CSelection263C1Ev=0x08758538 _ZTV13CSelection263=0x095e2ab0 _ZN14CSelectionBaseC2Ev=0x08c7231c _ZN13CSelection279C1Ev=0x0875873c _ZTV13CSelection279=0x095e2a34 _ZN10CEntry1249C1Ev=0x0875a9f0 _ZTV10CEntry1249=0x095e32a8 _ZN10CEntryBaseC2Ev=0x08758df0 _ZN9CHBStringD1Ev=0x08077774 _ZN9CItemListC1Ev=0x08098974 _ZN10CStateListC1EiPK10CStateInfo=0x0809ca50 _ZN11CInputFieldC1ERK9CHBStringiiPFvvEii=0x08c57028 */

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

class CInputField {
public:
    CInputField(const CHBString &text, int size, int mode, CInputFilter filter, int flags, int mask);
    ~CInputField();

private:
    int m_0;
};

extern const CStateInfo info_09a6ba18 __asm__("d_09a6ba18");

class CSelectionBase {
public:
    CSelectionBase();
    ~CSelectionBase();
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
    char m_160[20];
    CItemRange m_180;
    char m_192[40];
    int m_232;
    char m_236[112];

    State &state() { return *(State *)((char *)this + 188); }
};

class CEntryBase {
public:
    CEntryBase();
    ~CEntryBase();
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
    char m_160[20];
    CItemRange m_180;
    char m_192[40];
    unsigned char m_232;
    char m_233[23];
    CItemSet m_256;
    CItemSet m_276;
    char m_296[44];

    State &state() { return *(State *)((char *)this + 188); }
};

class CSelection263 : public CSelectionBase {
public:
    CSelection263();
    virtual void v0();

private:
    CStateList m_348;
    CStateList m_372;
    CStateList m_396;
    CStateList m_420;
    CStateList m_444;
    CStateList m_468;
    CStateList m_492;
    CStateList m_516;
    CStateList m_540;
    CStateList m_564;
    CItemList m_588;
};

CSelection263::CSelection263()
    : m_348(0, &info_09a6ba18),
      m_372(0, &info_09a6ba18),
      m_396(0, &info_09a6ba18),
      m_420(0, &info_09a6ba18),
      m_444(0, &info_09a6ba18),
      m_468(0, &info_09a6ba18),
      m_492(0, &info_09a6ba18),
      m_516(0, &info_09a6ba18),
      m_540(0, &info_09a6ba18),
      m_564(0, &info_09a6ba18),
      m_588()
{
    m_4 = 1;
    state().m_4 = 1;
    m_8 = 0;
    state().m_12 = 1;
    m_12 = 1;
    state().m_8 = 0;
    state().m_16 = 0;
    m_16 = 263;
    m_232 = 10;
    m_588.append(&m_348);
    m_588.append(&m_372);
    m_588.append(&m_396);
    m_588.append(&m_420);
    m_588.append(&m_444);
    m_588.append(&m_468);
    m_588.append(&m_492);
    m_588.append(&m_516);
    m_588.append(&m_540);
    m_588.append(&m_564);
    m_20 = 0x9002;
    m_140.add(&m_348);
    m_140.add(&m_372);
    m_140.add(&m_396);
    m_140.add(&m_420);
    m_140.add(&m_444);
    m_140.add(&m_468);
    m_140.add(&m_492);
    m_140.add(&m_516);
    m_140.add(&m_540);
    m_140.add(&m_564);
    m_180.assign(m_232, 0);
}

class CSelection279 : public CSelectionBase {
public:
    CSelection279();
    virtual void v0();

private:
    CStateList m_348;
    CStateList m_372;
    CStateList m_396;
    CStateList m_420;
    CStateList m_444;
    CStateList m_468;
    CStateList m_492;
    CStateList m_516;
    CStateList m_540;
    CStateList m_564;
    CItemList m_588;
};

CSelection279::CSelection279()
    : m_348(0, &info_09a6ba18),
      m_372(0, &info_09a6ba18),
      m_396(0, &info_09a6ba18),
      m_420(0, &info_09a6ba18),
      m_444(0, &info_09a6ba18),
      m_468(0, &info_09a6ba18),
      m_492(0, &info_09a6ba18),
      m_516(0, &info_09a6ba18),
      m_540(0, &info_09a6ba18),
      m_564(0, &info_09a6ba18),
      m_588()
{
    m_4 = 1;
    state().m_4 = 1;
    m_8 = 0;
    state().m_12 = 1;
    m_12 = 1;
    state().m_8 = 0;
    state().m_16 = 0;
    m_16 = 279;
    m_232 = 10;
    m_588.append(&m_348);
    m_588.append(&m_372);
    m_588.append(&m_396);
    m_588.append(&m_420);
    m_588.append(&m_444);
    m_588.append(&m_468);
    m_588.append(&m_492);
    m_588.append(&m_516);
    m_588.append(&m_540);
    m_588.append(&m_564);
    m_20 = 0x9002;
    m_140.add(&m_348);
    m_140.add(&m_372);
    m_140.add(&m_396);
    m_140.add(&m_420);
    m_140.add(&m_444);
    m_140.add(&m_468);
    m_140.add(&m_492);
    m_140.add(&m_516);
    m_140.add(&m_540);
    m_140.add(&m_564);
    m_180.assign(m_232, 0);
}

class CEntry1249 : public CEntryBase {
public:
    CEntry1249();
    virtual void v0();

private:
    CInputField m_340;
    char m_344[44];
    CInputField m_388;
};

CEntry1249::CEntry1249()
    : m_340(CHBString(), 30, 0, 0, 0, 63),
      m_388(CHBString(), 30, 0, 0, 0, 63)
{
    m_4 = 1;
    state().m_4 = 1;
    m_8 = 0;
    state().m_12 = 1;
    m_12 = 1;
    state().m_8 = 0;
    state().m_16 = 0;
    m_16 = 1249;
    m_232 = 2;
    m_20 = 0x9003;
    m_140.reset(1);
    m_140.add(&m_340);
    m_140.add(&m_388);
    m_276.reset(1);
    m_276.add(&m_340);
    m_276.add(&m_388);
    m_256.reset(0);
    m_180.assign(m_232, 0);
}
