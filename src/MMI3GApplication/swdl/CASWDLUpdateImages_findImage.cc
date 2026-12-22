/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _ZN12CASWDLStringC1ERK9CHBString=0x08609b1c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c  */
#define CASWDLSTRING_FROM_TEXT
#include "CASWDLString.h"
#include "CHBTrace.h"

#pragma interface

extern const CHBTraceInfo s_addressTrace __asm__("d_09ce5794");
extern const char s_number[] __asm__("s_095cc8b8");
extern const char s_application[] __asm__("s_095cc8bc");
extern const char s_startAddress[] __asm__("s_095cc8c8");
extern const char s_addressFormat[] __asm__("s_095cc8b4");

extern "C" int sscanf(const char *text, const char *format, ...) __asm__("FUN_0804b4d8");
int isEqual(const CASWDLString &a, const CASWDLString &b) __asm__("FUN_08609cf4");

struct CIntList;

struct CSwdlImage {
    CASWDLString name() const __asm__("FUN_08609e88");
};

struct CSwdlImages {
    CSwdlImage &at(int index) __asm__("FUN_08644e04");
};

struct CSwdlModule {
    int m_0[13];
    unsigned char m_count;
    int m_38[5];
    CSwdlImages m_images;
};

struct CSwdlModules {
    CSwdlModule *find(const CASWDLString &name, int) __asm__("FUN_08658474");
};

struct CSwdlPersistence {
    int read(const CASWDLString &module, const CASWDLString &image, unsigned index, int device, const CASWDLString &key,
             const CASWDLString &name, CASWDLString &value) __asm__("FUN_086e1a94");
};

class CSwdlHardwareInfo {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual const CASWDLString &index();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual const CASWDLString &name();
};

struct CSwdlConfiguration {
    CSwdlHardwareInfo *hardware() __asm__("FUN_08677100");
    CSwdlPersistence *persistence() __asm__("FUN_08677a48");
    CSwdlModules *modules() __asm__("FUN_08676c88");
};

CSwdlConfiguration *swdlConfiguration() __asm__("FUN_08681224");

struct CASWDLUpdateImages {
    int findImage(unsigned *address, CIntList *sums) __asm__("FUN_086dcaf8");
    void collect(const CSwdlModule &module, const CSwdlImage &image, CIntList &sums) __asm__("FUN_086dc920");
    int m_0[20];
    CHBString m_name;
};

int CASWDLUpdateImages::findImage(unsigned *address, CIntList *sums)
{
    CHBTrace trace(&s_addressTrace);
    CSwdlConfiguration *configuration = swdlConfiguration();
    CSwdlModule *module = configuration->modules()->find(swdlConfiguration()->hardware()->name(), 0);
    for (int i = 0; i < module->m_count; i++) {
        CSwdlImage &image = module->m_images.at(i);
        if (isEqual(image.name(), CASWDLString(m_name))) {
            if (sums)
                collect(*module, image, *sums);
            if (address) {
                CSwdlHardwareInfo *hardware = swdlConfiguration()->hardware();
                unsigned index = 0;
                sscanf(hardware->index().c_str(), s_number, &index);
                const CASWDLString &name = hardware->name();
                CASWDLString value;
                int isMissing;
                if ((isMissing = !configuration->persistence()->read(name, CASWDLString(m_name), index, 0,
                         CASWDLString(s_application), CASWDLString(s_startAddress), value)
                         || sscanf(value.c_str(), s_addressFormat, address) != 1))
                    return 0;
            }
            return 1;
        }
    }
    return 0;
}
