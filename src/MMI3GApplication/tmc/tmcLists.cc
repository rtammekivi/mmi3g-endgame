/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 __movstrSI12_i4=0x0804d180 _ZN9CHBStringD1Ev=0x08077774 _ZN18CTmcMessageRequestC1Ev=0x080f7fb2 _Z10hbListCopyI18CTmcMessageRequestEvPT_PKS1_i=0x080d3c14 _ZN7CHBListI18CTmcMessageRequestE6insertEiiPKS0_=0x080d3c90 _ZN17CTmcSourceSettingC1Ev=0x080d4d00 _Z10hbListCopyI17CTmcSourceSettingEvPT_PKS1_i=0x080d5cec _ZN7CHBListI17CTmcSourceSettingE6insertEiiPKS0_=0x080d6c14 _ZN14CTmcQuantifierC1Ev=0x080f7dac _Z10hbListCopyI14CTmcQuantifierEvPT_PKS1_i=0x080d6458 _ZN7CHBListI14CTmcQuantifierE6insertEiiPKS0_=0x080d6658 _ZN7CHBListI14CTmcQuantifierE7reserveEi=0x080f5d74 _ZN13CTmcEventDataC1Ev=0x080f59ec _ZN13CTmcEventDataD1Ev=0x080d5334 _Z10hbListCopyI13CTmcEventDataEvPT_PKS1_i=0x080e3184 _ZN7CHBListI13CTmcEventDataE7reserveEi=0x080f12b8 _ZN11CTmcStretchC1Ev=0x080f7e24 _Z10hbListCopyI11CTmcStretchEvPT_PKS1_i=0x080d655c _ZN7CHBListI11CTmcStretchE6insertEiiPKS0_=0x080d67a0 _ZN7CHBListI11CTmcStretchEC1ERKS1_=0x080d65cc _ZN16CTmcEventMessageC1Ev=0x080f454c _ZN16CTmcEventMessageD1Ev=0x080d5454 _ZN7CHBListI16CTmcEventMessageEC1Ei=0x080dd674 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char s_devCtrlFile[] __asm__("s_093e2eb4");

class CTmcMessageRequest {
public:
    CTmcMessageRequest();

private:
    int m_data[5];
};

class CTmcSourceSetting {
public:
    CTmcSourceSetting();
    CTmcSourceSetting &operator=(const CTmcSourceSetting &other) __asm__("FUN_080d4ddc");

private:
    int m_data[5];
    CHBString m_name;
};

class CTmcQuantifier {
public:
    CTmcQuantifier();

private:
    short m_code;
    short m_value;
};

class CTmcStretch {
public:
    CTmcStretch();

private:
    int m_begin;
    int m_end;
    int m_length;
};

class CTmcEventMessage {
public:
    CTmcEventMessage();
    ~CTmcEventMessage();

private:
    int m_data[46];
};

class CTmcEventData {
public:
    CTmcEventData();
    virtual ~CTmcEventData();

private:
    int m_data[31];
};

class CTmcDetailsRequest {
public:
    CTmcDetailsRequest();
    ~CTmcDetailsRequest();
    CTmcDetailsRequest &operator=(const CTmcDetailsRequest &other) __asm__("FUN_080e9428");

private:
    int m_data[49];
};

template <class T> void hbListCopy(T *dst, const T *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, s_devCtrlFile);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

template <> void hbListCopy(CTmcMessageRequest *dst, const CTmcMessageRequest *src, int n);
template <> void hbListCopy(CTmcStretch *dst, const CTmcStretch *src, int n);

template <> void hbListCopy(CTmcEventData *dst, const CTmcEventData *src, int n);

template <> CHBList<CTmcEventMessage>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new CTmcEventMessage[m_capacity]))
{
}

template void hbListCopy(CTmcSourceSetting *dst, const CTmcSourceSetting *src, int n);
template void hbListCopy(CTmcQuantifier *dst, const CTmcQuantifier *src, int n);
template void CHBList<CTmcMessageRequest>::insert(int index, int n, const CTmcMessageRequest *values);
template void CHBList<CTmcSourceSetting>::insert(int index, int n, const CTmcSourceSetting *values);
template void CHBList<CTmcQuantifier>::insert(int index, int n, const CTmcQuantifier *values);
template void CHBList<CTmcStretch>::insert(int index, int n, const CTmcStretch *values);
template CHBList<CTmcStretch>::CHBList(const CHBList<CTmcStretch> &other);
template void CHBList<CTmcQuantifier>::reserve(int n);
template void CHBList<CTmcEventData>::reserve(int n);
template void CHBList<CTmcMessageRequest>::remove(int first, int last);
template void CHBList<CTmcDetailsRequest>::remove(int first, int last);
