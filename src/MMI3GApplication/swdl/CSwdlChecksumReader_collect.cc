/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN11CStringListC1Ev=0x080642b0 sscanf=0x0804b4d8 */
#include "CASWDLString.h"

extern "C" int sscanf(const char *text, const char *format, ...);
extern const char s_skipCrc[] __asm__("s_095cc8a0");
extern const char s_checkSum[] __asm__("s_095cc8a8");
extern const char s_sumFormat[] __asm__("s_095cc8b4");

struct CIntList {
    void append(const int &item) __asm__("FUN_0806bec8");
    void resize(int size, const int &item) __asm__("FUN_0814b1e0");
};

struct CSwdlModule {
    CASWDLString name() const __asm__("FUN_08609eac");
    int device() const { return m_device; }
    int m_0[9];
    int m_device;
};

struct CSwdlImage {
    CASWDLString name() const __asm__("FUN_08609e88");
    unsigned char index() const { return m_index; }
    int m_0[4];
    unsigned char m_index;
};

struct CSwdlPersistence {
    int hasKey(const CASWDLString &key) __asm__("FUN_086e19e4");
    CASWDLString applicationKey(const CASWDLString &module, const CSwdlImage &image, int device) __asm__("FUN_086e1760");
    int read(const CASWDLString &module, const CASWDLString &image, unsigned char index, int device, const CASWDLString &key,
        const CASWDLString &name, CASWDLString &value) __asm__("FUN_086e1a94");
};

struct CSwdlConfiguration {
    CSwdlPersistence *persistence() __asm__("FUN_08677a48");
};

CSwdlConfiguration *swdlConfiguration() __asm__("FUN_08681224");
CASWDLString &assignText(CASWDLString &to, const CASWDLString &from) __asm__("FUN_08609dd0");
CASWDLString &appendNumber(CASWDLString &text, unsigned number) __asm__("FUN_086e3a00");

struct CSwdlChecksumReader {
    void collect(const CSwdlModule &module, const CSwdlImage &image, CIntList &sums) __asm__("FUN_086dc920");
};

void CSwdlChecksumReader::collect(const CSwdlModule &module, const CSwdlImage &image, CIntList &sums)
{
    CSwdlPersistence *persistence = swdlConfiguration()->persistence();
    sums.resize(0, 0);
    int isWanted;
    if ((isWanted = persistence->hasKey(CASWDLString(s_skipCrc)) ^ 1)) {
        CASWDLString value;
        CASWDLString name;
        int count = 0;
        int isFound;
        do {
            assignText(name, CASWDLString(s_checkSum));
            if (count)
                appendNumber(name, count);
            CASWDLString key = persistence->applicationKey(module.name(), image, module.device());
            isFound = persistence->read(module.name(), image.name(), image.index(), module.device(), key, name, value);
            if (isFound) {
                count++;
                int sum = 0;
                sscanf(value.c_str(), s_sumFormat, &sum);
                sums.append(sum);
            }
        } while (isFound);
    }
}
