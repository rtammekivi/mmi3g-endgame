/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls -fcheck-new */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN12CASWDLStringC1ERK9CHBString=0x08609b1c _ZN12CMemoryRangeC1Ev=0x086f5f84 _ZN14CDSIDescriptorC1ERK9CHBString=0x086f4e88 _ZN16CGDtcpKeySetProxyC1Ev=0x086f06dc _ZTV16CGDtcpKeySetProxy=0x095d0514 _ZN14CDtcpProxyBaseC2Ev=0x08fd1e08 _ZN17CDtcpProxyHandlerC2Ev=0x08075388 _ZN14CDtcpDspDeviceC1Ev=0x08739e14 */
#include "CASWDLString.h"
#include "CHBTrace.h"
#include "libcImports.h"

#pragma interface

struct CMemoryRange {
    CMemoryRange();
    unsigned start() const __asm__("FUN_086f5fc0");
    unsigned size() const __asm__("FUN_086f5fd0");
    int id() const __asm__("FUN_086f5fe0");
    int m_0[4];
};

struct CMemoryRanges {
    void construct(const CMemoryRanges &ranges) __asm__("FUN_086f6178");
    CMemoryRange &at(int index) __asm__("FUN_086f6208");
    void remove(int from, int to) __asm__("FUN_086f6c48");
    int m_count;
    int m_capacity;
    CMemoryRange *m_items;
    char m_c[16];
};

void copyRanges(CMemoryRange *to, const CMemoryRange *from, int count) __asm__("FUN_086f60fc");

void CMemoryRanges::construct(const CMemoryRanges &ranges)
{
    m_count = ranges.m_count;
    m_capacity = ranges.m_capacity;
    int capacity = ranges.m_capacity;
    CMemoryRange *items = 0;
    if (capacity)
        items = new CMemoryRange[capacity];
    m_items = items;
    memcpy(m_c, ranges.m_c, sizeof(m_c));
    if (m_count)
        copyRanges(m_items, ranges.m_items, m_count);
}

extern CMemoryRanges s_ranges __asm__("d_09cf5c50");

int removeRange(int, int id) __asm__("FUN_086f6cc0");
int removeRange(int, int id)
{
    int removed = 0;
    int count = s_ranges.m_count;
    for (int i = 0; i < count; i++) {
        if (s_ranges.at(i).id() == id) {
            s_ranges.remove(i, i);
            removed = 1;
            count = s_ranges.m_count;
        }
    }
    return removed;
}

class CDSIDescriptor {
public:
    CDSIDescriptor(const CHBString &name);
    int m_0[66];
};

struct CDSIDescriptors {
    void createAll(int from, int to, const CHBString &name) __asm__("FUN_086f4bb8");
    int insert(const int &id, CDSIDescriptor *const &descriptor) __asm__("FUN_086f4b7c");
    void add(int id, CDSIDescriptor *descriptor) { insert(id, descriptor); }
};

void CDSIDescriptors::createAll(int from, int to, const CHBString &name)
{
    for (int i = from; i <= to; i++)
        insert(i, new CDSIDescriptor(name));
}

extern const CHBTraceInfo s_dtcpTrace __asm__("d_09cf5b74");
extern const char s_dspFailed[] __asm__("s_095d0600");
extern const char s_dspOpened[] __asm__("s_095d0630");

class CDtcpProxyBase {
public:
    CDtcpProxyBase();
    virtual void p0();
    virtual void p1();
    virtual void p2();
    virtual void p3();
    virtual void p4();
    virtual void p5();
    virtual void p6();
    virtual void p7();
    virtual void p8();
    virtual void p9();
    virtual void p10();
    virtual void p11();
    virtual void p12();
    virtual void p13();
    virtual void p14();
    virtual void p15();
    int m_4[26];
};

class CDtcpProxyHandler {
public:
    CDtcpProxyHandler();
    virtual void h0();
    int m_4[4];
};

class CDtcpDspDevice {
public:
    CDtcpDspDevice();
    int open() __asm__("FUN_08739e9c");
    int m_0[4];
};

class CGDtcpKeySetProxy : public CDtcpProxyBase, public CDtcpProxyHandler {
public:
    CGDtcpKeySetProxy();
    virtual void p0();
    CDtcpDspDevice m_dsp;
};

CGDtcpKeySetProxy::CGDtcpKeySetProxy()
{
    CHBTrace trace(&s_dtcpTrace);
    if (!m_dsp.open())
        trace.error(s_dspFailed);
    else
        trace.info(s_dspOpened);
}

extern const char s_calculate[] __asm__("s_095d2fb0");
extern const char s_reset[] __asm__("s_095d2fbc");
extern const char s_get[] __asm__("s_095d2fc4");
extern const char s_unknown[] __asm__("s_095d2fc8");

const char *checksumFunctionName(int, int function) __asm__("FUN_086f8f10");
const char *checksumFunctionName(int, int function)
{
    const char *name;
    switch (function) {
    case 1:
        name = s_calculate;
        break;
    case 0:
        name = s_reset;
        break;
    case 2:
        name = s_get;
        break;
    default:
        name = s_unknown;
        break;
    }
    return name;
}
