/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN12CSwdlVersionC1Ei=0x086eb0e4 _ZN12CSwdlVersionD1Ev=0x086eb108 sprintf=0x0804bf58 */
#include "CASWDLString.h"

extern "C" int sprintf(char *text, const char *format, ...);
extern const char s_number[] __asm__("s_095cde18");
const char *deviceName(int device) __asm__("FUN_086df084");

class CSwdlVersion {
public:
    CSwdlVersion(int version);
    ~CSwdlVersion();
    int m_0[2];
};

struct CSwdlModule {
    CASWDLString name() const __asm__("FUN_08609eac");
};

struct CSwdlImage {
    CASWDLString name() const __asm__("FUN_08609e88");
    int m_0[4];
    unsigned char m_index;
};

struct CSwdlPersistence {
    CASWDLString read(const CSwdlModule &module, const CSwdlImage &image, int device, int isApplication, int isRaw) __asm__("FUN_086e1860");
    CASWDLString applicationKey(const CASWDLString &module, const CSwdlImage &image, int device) __asm__("FUN_086e1760");
    CASWDLString bootloaderKey(const CASWDLString &module, const CSwdlImage &image, int device) __asm__("FUN_086e17e0");
    CASWDLString read(const CASWDLString &module, const CASWDLString &image, const CASWDLString &index, const CASWDLString &device,
        const CASWDLString &key, int isRaw) __asm__("FUN_086e0b28");
    int m_0[6];
    int m_version;
};

CASWDLString CSwdlPersistence::read(const CSwdlModule &module, const CSwdlImage &image, int device, int isApplication, int isRaw)
{
    CSwdlVersion version(m_version);
    char index[12];
    sprintf(index, s_number, image.m_index);
    return read(module.name(), image.name(), CASWDLString(index), CASWDLString(deviceName(device)),
        isApplication ? applicationKey(module.name(), image, device) : bootloaderKey(module.name(), image, device), isRaw);
}
