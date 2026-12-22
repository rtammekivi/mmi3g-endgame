/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-optimize-sibling-calls -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN11CPlayer1045C1Ev=0x087523a0 _ZTV11CPlayer1045=0x095e1b0c _ZN7CWidgetC2EP12CWidgetStyle=0x08186ecc _ZN11CInputFieldC1ERK9CHBStringiiPFvvEii=0x08c57028 _ZN10CStateListC1EiPK10CStateInfo=0x0809ca50 _ZN10CValueListC1EiPK10CStateInfo=0x0809cc98 _ZN10CSelectionC1Ei=0x0809b8c0 */
#include "CHBString.h"
#include "CHBTrace.h"

#pragma interface

struct CStateInfo;
class CWidgetContext;
class CWidgetStyle;
typedef void (*CInputFilter)();

extern const CStateInfo valueInfo __asm__("d_09a6b9f8");

class CPlayerTheme {
public:
    virtual int v0();
    virtual int v1();
    virtual int v2();
    virtual int v3();
    virtual int v4();
    virtual int v5();
    virtual int v6();
    virtual int v7();
    virtual int v8();
    virtual int v9();
    virtual int v10();
    virtual int v11();
    virtual int v12();
    virtual int v13();
    virtual int v14();
    virtual int v15();
    virtual int v16();
    virtual int v17();
    virtual int v18();
    virtual int v19();
    virtual int v20();
    virtual int v21();
    virtual int v22();
};

CPlayerTheme *theme() __asm__("FUN_0855666c");
CWidgetContext *widgetContext() __asm__("FUN_08c59114");
CWidgetStyle *createStyle(CWidgetContext *context, int x, int y, int width, int height, int color, int font, int s7, int s8, int s9, int s10, int s11, int s12, int s13, int s14, int s15, int s16, int s17, int s18, int s19, int s20) __asm__("FUN_08c59334");

class CItemSet {
public:
    void reset(int count) __asm__("FUN_0809e120");
    void add(void *item) __asm__("FUN_0809e178");

private:
    int m_0[5];
};

class CItemRange {
public:
    void assign(int first, int last) __asm__("FUN_0809b69c");

private:
    int m_0[3];
};

static inline void clear(int &value)
{
    value = 0;
}

class CWidget {
public:
    CWidget(CWidgetStyle *style);
    virtual void v0();

protected:
    int m_4[3];
    int m_16;
    int m_20;
    short m_24;
    int m_28;
    int m_32[50];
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

class CValueList {
public:
    CValueList(int state, const CStateInfo *info);

private:
    int m_0[6];
};

class CSelection {
public:
    CSelection(int size);

private:
    int m_0[17];
};

class CPlayer1045 : public CWidget {
public:
    CPlayer1045();
    virtual void v0();

private:
    CValueList m_values;
    CSelection m_selection;
    CSelection m_marks;
};

CPlayer1045::CPlayer1045()
    : CWidget(createStyle(widgetContext(), theme()->v2(), theme()->v3(), theme()->v4(), theme()->v5(), theme()->v11(), theme()->v12(), theme()->v13(), theme()->v14(), theme()->v15(), theme()->v16(), theme()->v17(), theme()->v18(), theme()->v19(), theme()->v20(), theme()->v21(), theme()->v22(), 0, 0, 0, 0)),
      m_values(0, &valueInfo),
      m_selection(13),
      m_marks(13)
{
    m_20 = 0;
    m_16 = 1;
    clear(m_232);
    m_24 = 3332;
    m_28 = 36867;
    m_336.reset(2);
    m_336.add(&m_values);
    m_336.add(&m_selection);
    m_236.reset(2);
    m_236.add(&m_values);
    m_236.add(&m_marks);
    m_296.reset(0);
    m_316.reset(2);
    m_316.add(&m_values);
    m_316.add(&m_marks);
    m_388.assign(2, 0);
    m_376.assign(4, 0);
    m_400.assign(0, 0);
    m_412.assign(0, 0);
}
