/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN11CStringListC1Ev=0x080642b0 _ZN11CStringListD1Ev=0x0804d4b0 _ZN9CByteListC1Ev=0x08085636 _ZN9CByteListD1Ev=0x0808588c _ZN8CIntListC1Ev=0x08073e7c _ZN8CIntListD1Ev=0x0804d504 sscanf=0x0804b4d8 */
#include "CASWDLString.h"
#include "CHBTrace.h"

extern "C" int sscanf(const char *text, const char *format, ...);
extern const CHBTraceInfo s_stopTrace __asm__("d_09ce5604");
extern const CHBTraceInfo s_startTrace __asm__("d_09ce549c");
extern const char s_iocFormat[] __asm__("s_095cb120");
extern const char s_iocIndex[] __asm__("s_095cb124");
extern const char s_iocMain[] __asm__("s_095cb144");
extern const char s_deviceFormat[] __asm__("s_095c9b88");
extern const char s_deviceMain[] __asm__("s_095c9b8c");

class CStringList {
public:
    CStringList();
    ~CStringList();
    void append(const CHBString &item) __asm__("FUN_08064d54");
    int m_0[4];
};

class CByteList {
public:
    CByteList();
    ~CByteList();
    void append(const unsigned char &item) __asm__("FUN_08066ae0");
    int m_0[4];
};

class CIntList {
public:
    CIntList();
    ~CIntList();
    void append(const int &item) __asm__("FUN_0806bec8");
    void add(int item) { append(item); }
    int m_0[4];
};

class CSwdlHardwareInfo {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual const CASWDLString &index();
};

class CSwdlConfiguration {
public:
    CSwdlHardwareInfo *hardware() __asm__("FUN_08677100");
    int applicationSize() __asm__("FUN_0867ca70");
    int bootloaderSize() __asm__("FUN_0867caec");
};

CSwdlConfiguration *swdlConfiguration() __asm__("FUN_08681224");

class CSwdlProgressTarget {
public:
    void showDevices(const CStringList &names, const CByteList &indices, const CIntList &sizes, const CIntList &times) __asm__("FUN_086b2b4c");
    void showIoc() __asm__("FUN_086d5cc4");
    void showDevice(int size) __asm__("FUN_086d15ac");
};

void CSwdlProgressTarget::showIoc()
{
    CHBTrace trace(&s_stopTrace);
    CSwdlConfiguration *configuration = swdlConfiguration();
    CSwdlHardwareInfo *hardware = configuration->hardware();
    unsigned index = 0;
    sscanf(hardware->index().c_str(), s_iocFormat, &index);
    trace.info(s_iocIndex, index);
    CStringList names;
    names.append(CHBString(s_iocMain));
    CByteList indices;
    indices.append(index);
    CIntList sizes;
    sizes.add(configuration->applicationSize());
    CIntList times;
    times.add(configuration->bootloaderSize());
    showDevices(names, indices, sizes, times);
}

void CSwdlProgressTarget::showDevice(int size)
{
    CHBTrace trace(&s_startTrace);
    CSwdlHardwareInfo *hardware = swdlConfiguration()->hardware();
    unsigned index = 0;
    sscanf(hardware->index().c_str(), s_deviceFormat, &index);
    CStringList names;
    names.append(CHBString(s_deviceMain));
    CByteList indices;
    indices.append(index);
    CIntList sizes;
    sizes.add(0);
    CIntList times;
    times.append(size);
    showDevices(names, indices, sizes, times);
}
