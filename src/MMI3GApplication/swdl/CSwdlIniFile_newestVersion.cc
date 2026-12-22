/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN18CSwdlLayoutVersionC1Ei=0x086eb0e4 _ZN18CSwdlLayoutVersionD1Ev=0x086eb108 */
#include "CASWDLString.h"

extern const char s_versionKey[] __asm__("s_095cdddc");
extern const char s_numberFormat[] __asm__("s_095cdde4");
extern const char s_displayKey[] __asm__("s_095cdde8");
extern const char s_noVersion[] __asm__("s_095cddfc");
extern const char s_separator[] __asm__("d_095cdd5c");

extern "C" int sscanf(const char *text, const char *format, ...) __asm__("FUN_0804b4d8");
CASWDLString &assignText(CASWDLString &to, const CASWDLString &from) __asm__("FUN_08609dd0");
CASWDLString operator+(const CASWDLString &a, const CASWDLString &b) __asm__("FUN_08609c98");
CASWDLString &appendNumber(CASWDLString &text, int number) __asm__("FUN_086e3d10");

class CSwdlLayoutVersion {
public:
    CSwdlLayoutVersion(int version);
    ~CSwdlLayoutVersion();
    int m_0[2];
};

struct CSwdlDevice {
    CASWDLString name() const __asm__("FUN_08609e88");
    int m_0[4];
    unsigned char m_index;
};

struct CSwdlIniFile {
    CASWDLString newestVersion(const CASWDLString &module, const CSwdlDevice &device, int type,
                               const CASWDLString &variant) __asm__("FUN_086e1510");
    void findSection(CASWDLString &section, const CASWDLString &module, const CASWDLString &device,
                     unsigned char index, int type, const CASWDLString &variant) __asm__("FUN_086df554");
    CASWDLString read(const CASWDLString &section, const CASWDLString &key) __asm__("FUN_086e149c");
    int isDisplayPresent(const CASWDLString &display) __asm__("FUN_086e0168");
    int m_0[6];
    int m_version;
};

CASWDLString CSwdlIniFile::newestVersion(const CASWDLString &module, const CSwdlDevice &device, int type,
                                         const CASWDLString &variant)
{
    CSwdlLayoutVersion lock(m_version);
    CASWDLString best;
    CASWDLString section;
    unsigned char index = 1;
    CASWDLString name(variant);
    CASWDLString version;
    CASWDLString display;
    unsigned newest = 0;
    do {
        int number = device.m_index;
        do {
            findSection(section, module, device.name(), number, type, name);
        } while (0);
        assignText(version, read(section, CASWDLString(s_versionKey)));
        if (!version.isEmpty()) {
            unsigned number = 0;
            sscanf(version.c_str(), s_numberFormat, &number);
            assignText(display, read(section, CASWDLString(s_displayKey)));
            if (number > newest && isDisplayPresent(display)) {
                newest = number;
                assignText(best, name);
            }
            index++;
            assignText(name, variant + CASWDLString(s_separator));
            appendNumber(name, index);
        }
    } while (!version.isEmpty());
    return best.isEmpty() ? CASWDLString(s_noVersion) : best;
}
