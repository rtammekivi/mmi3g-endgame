/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN11CPlayer1078C1Ev=0x08764814 _ZTV11CPlayer1078=0x095e4be8 _ZN7CWidgetC2EP12CWidgetStyle=0x08186ecc _ZN11CInputFieldC1ERK9CHBStringiiPFvvEii=0x08c57028 _ZN10CStateListC1EiPK10CStateInfo=0x0809ca50 _ZN10CValueListC1EiPK10CStateInfo=0x0809cc98 _ZN10CSelectionC1Ei=0x0809b8c0 */
#include "CHBString.h"
#include "CHBTrace.h"

#pragma interface

struct CStateInfo;
class CWidgetContext;
class CWidgetStyle;
typedef void (*CInputFilter)();

extern const CStateInfo stateInfo __asm__("d_09cf74d8");
extern const CStateInfo booleanInfo __asm__("d_09a6ba18");
extern const CStateInfo markInfo __asm__("d_09cf74c8");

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

class CInputField {
public:
    CInputField(const CHBString &text, int size, int mode, CInputFilter filter, int flags, int mask);

private:
    int m_0[12];
};

class CStateList {
public:
    CStateList(int state, const CStateInfo *info);

private:
    int m_0[6];
};

class CPlayer1078 : public CWidget {
public:
    CPlayer1078();
    virtual void v0();

private:
    CInputField m_title;
    CStateList m_state;
    CInputField m_artist;
    CStateList m_enabled;
    CStateList m_marks;
    CInputField m_album;
    CInputField m_genre;
    CInputField m_details;
};

CPlayer1078::CPlayer1078()
    : CWidget(createStyle(widgetContext(), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1000, 10, 0, 0, 20000, 0)),
      m_title(CHBString(), 32, 0, 0, 0, 63),
      m_state(0, &stateInfo),
      m_artist(CHBString(), 32, 0, 0, 0, 63),
      m_enabled(0, &booleanInfo),
      m_marks(0, &markInfo),
      m_album(CHBString(), 32, 0, 0, 0, 63),
      m_genre(CHBString(), 32, 0, 0, 0, 63),
      m_details(CHBString(), 256, 0, 0, 0, 63)
{
    m_20 = 0;
    m_16 = 1;
    clear(m_232);
    m_24 = 16;
    m_28 = 36866;
    m_336.reset(1);
    m_336.add(&m_details);
    m_236.reset(0);
    m_296.reset(0);
    m_316.reset(5);
    m_316.add(&m_genre);
    m_316.add(&m_title);
    m_316.add(&m_enabled);
    m_316.add(&m_artist);
    m_316.add(&m_album);
    m_388.assign(1, 0);
    m_376.assign(5, 0);
    m_400.assign(0, 0);
    m_412.assign(0, 0);
}
