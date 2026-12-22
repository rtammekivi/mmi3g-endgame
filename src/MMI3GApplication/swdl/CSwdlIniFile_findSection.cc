/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN18CSwdlLayoutVersionC1Ei=0x086eb0e4 _ZN18CSwdlLayoutVersionD1Ev=0x086eb108 */
#include "CASWDLString.h"
#include "libcImports.h"

extern const char s_sectionFormat[] __asm__("s_095cdda0");

extern "C" int sscanf(const char *text, const char *format, ...) __asm__("FUN_0804b4d8");
int compare(const CASWDLString &text, const CASWDLString &pattern, int isExact) __asm__("FUN_086e36d8");

class CSwdlLayoutVersion {
public:
    CSwdlLayoutVersion(int version);
    ~CSwdlLayoutVersion();
    int m_0[2];
};

struct CSwdlIniSection {
    const CASWDLString &name() __asm__("FUN_086df69c");
};

struct CSwdlIniSections {
    int count() __asm__("FUN_086df6f4");
    CSwdlIniSection &at(int index) __asm__("FUN_086dfdb8");
    int m_0[5];
};

struct CSwdlIniFile {
    int findSection(const CASWDLString &module, const CASWDLString &device, int index,
                    const CASWDLString &image, const CASWDLString &variant) __asm__("FUN_086dfe60");
    int m_0;
    CSwdlIniSections m_sections;
    int m_version;
    int m_next;
};

int CSwdlIniFile::findSection(const CASWDLString &module, const CASWDLString &device, int index,
                              const CASWDLString &image, const CASWDLString &variant)
{
    CSwdlLayoutVersion version(m_version);
    int count = m_sections.count();
    if (m_next >= count)
        return -1;
    for (int i = m_next; i < count; i++) {
        char moduleName[52];
        char deviceName[52];
        char imageName[52];
        char variantName[52];
        char rest[100];
        m_next++;
        CSwdlIniSection &section = m_sections.at(i);
        int number = 0;
        int sections;
        do {
            sections = sscanf(section.name().c_str(), s_sectionFormat, moduleName, deviceName, &number, imageName,
                              variantName, rest);
        } while (0);
        if (sections == 6 && strlen(rest) == 1 && *rest == ']') {
            int isMatch;
            if ((isMatch = (module.isEmpty() || !compare(module, CASWDLString(moduleName), 1))
                    && (device.isEmpty() || !compare(device, CASWDLString(deviceName), 1))
                    && (index == -1 || index == number)
                    && (image.isEmpty() || !compare(image, CASWDLString(imageName), 1))
                    && (variant.isEmpty() || !compare(variant, CASWDLString(variantName), 1))))
                return i;
        }
    }
    return -1;
}
