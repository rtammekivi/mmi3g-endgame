/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN12CASWDLStringC1ERK9CHBString=0x08609b1c */
#define CASWDLSTRING_FROM_TEXT
#include "CASWDLString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo s_variantTrace __asm__("d_09ce5710");
extern const char s_todoModule[] __asm__("s_095cc7c0");
extern const char s_newImage[] __asm__("s_095cc7d4");
extern const char s_noVariant[] __asm__("d_095cc778");

int isEqual(const CASWDLString &a, const CASWDLString &b) __asm__("FUN_08609cf4");

struct CSwdlImageInfo {
    CASWDLString m_name;
    int m_c[2];
    int m_type;
};

struct CSwdlImageInfos {
    int count() const __asm__("FUN_086aba9c");
    const CSwdlImageInfo &at(int index) const __asm__("FUN_086abd98");
};

struct CSwdlModuleNames {
    int count() const { return m_count; }
    const CHBString &at(int index) const __asm__("FUN_0806c590");
    int m_count;
};

struct CSwdlUpdateSource {
    int m_0[12];
    CSwdlImageInfos m_images;
};

class CASWDLUpdateImages {
public:
    CHBString variant() const __asm__("FUN_086dc544");
    int m_0[11];
    CSwdlUpdateSource *m_source;
    int m_30[2];
    CSwdlModuleNames m_modules;
};

CHBString CASWDLUpdateImages::variant() const
{
    CHBTrace trace(&s_variantTrace);
    const CSwdlImageInfos &images = m_source->m_images;
    for (signed char module = 0; module < m_modules.count(); module++) {
        if (trace.isEnabled(64))
            trace.debug(s_todoModule, module, m_modules.at(module).c_str());
        for (signed char i = 0; i < images.count(); i++) {
            if (trace.isEnabled(64))
                trace.debug(s_newImage, i, images.at(i).m_name.c_str(), images.at(i).m_type);
            int isFound = 0;
            {
                CASWDLString name(m_modules.at(module));
                if (isEqual(images.at(i).m_name, name) && (images.at(i).m_type == 3 || images.at(i).m_type == 6))
                    isFound = 1;
            }
            if (isFound)
                return m_modules.at(module);
        }
    }
    return CHBString(s_noVariant);
}
